#include "tools/scene_utils.hpp"
#include "scene/world_view.hpp"

#include <SDL3_image/SDL_image.h>
#include <stdexcept>
#include <cmath>
#include <unordered_map>


using namespace game;
using namespace utils;


utils::SceneProcessing::SceneProcessing(const std::string &file_path) {
    SDL_Surface* raw_surface = IMG_Load(file_path.c_str());
    if (!raw_surface) {
        throw std::runtime_error("Failed to load surface from file: " + file_path + " Error: " + SDL_GetError());
    }
    surface = SDL_ConvertSurface(raw_surface, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(raw_surface);
}

utils::SceneProcessing::~SceneProcessing() {
    SDL_DestroySurface(surface);
}

double
utils::compute_distance(
    sRGB a,
    sRGB b
) {
    double r_dist = static_cast<double>(a.r - b.r);
    double g_dist = static_cast<double>(a.g - b.g);
    double b_dist = static_cast<double>(a.b - b.b);
    return std::sqrt(static_cast<double>(
        r_dist * r_dist + g_dist * g_dist + b_dist * b_dist
    ));
}

void
utils::SceneProcessing::get_terrain(
    std::vector<TerrainBlock> &terrain_blocks
) {
    if (!SDL_LockSurface(surface)) {
        throw std::runtime_error("Failed to lock surface for processing.");
    }
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "HERE");
    std::vector<TerrainBlock> out;
    Uint8* pixels = static_cast<Uint8*>(surface->pixels);
    const int size_of_pixel_channel = 4;
    int width = surface->w;
    int height = surface->h;
    int pitch = surface->pitch;

    std::unordered_map<uint64_t, int> active, next_active;
    active.reserve(1024);
    next_active.reserve(1024);

    auto alpha_at = [&](int x, int y) -> uint8_t {
        const Uint8* row = pixels + y * pitch;
        const Uint8* p   = row + x * size_of_pixel_channel;
        return p[3]; // RGBA32 -> A
    };

    for (int y = 0; y  < height; ++y) {
        Uint8* row = pixels + y * pitch;
        std::vector<std::pair<int, int>> runs;
        runs.reserve(width / 2);
        int x = 0;

        // 1) Build runs for th is row
        while (x < width) {
            while (x < width && alpha_at(x, y) == 0) ++x;
            int x0 = x;
            while (x < width && alpha_at(x, y) > 0) ++x;
            int x1 = x;
            if (x0 < x1) runs.emplace_back(x0, x1);
        }

        
        // 2) For each run, extend an existing rect or start a new one
        next_active.clear();
        for (auto [x0, x1] : runs) {
            uint64_t key = run_key(x0, x1);
            auto it = active.find(key);
            if (it != active.end()) {
                // extend the existing rectangle
                TerrainBlock& block = out[it->second];
                block._height += 1;
                next_active.emplace(key, it->second);
            } else {
                // start a new rectangle
                Vector2D<float> top_left(scene::screen_to_world_scale(x0), scene::screen_to_world_scale(y));
                int block_width = x1 - x0;
                int block_height = 1;
                TerrainBlock block(
                    top_left,
                    scene::screen_to_world_scale(block_width),
                    scene::screen_to_world_scale(block_height));
                out.push_back(block);
                next_active.emplace(key, (int)out.size() - 1);
            }
        }

        // 3) Any entries in `active` not moved into `next_active` are implicitly finalized
        active.swap(next_active);
    }

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "FINI");
    terrain_blocks = std::move(out);
}

std::unique_ptr<utils::TextureProcessing>
utils::SceneProcessing::load_to_texture(SDL_Renderer *renderer) const {
    std::unique_ptr<utils::TextureProcessing> texture = 
        std::make_unique<utils::TextureProcessing>(renderer, surface);
    return texture;
}
