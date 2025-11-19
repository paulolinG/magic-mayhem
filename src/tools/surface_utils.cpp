#include <limits>
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_surface.h>
#include <stdexcept>
#include <memory>

#include "tools/surface_utils.hpp"

namespace utils {

SurfaceLock::SurfaceLock(SDL_Surface *s): _surf(s)
{
    if (!_surf) {
        throw std::invalid_argument("SurfaceLock: null surface");
    }
    if (SDL_MUSTLOCK(_surf) && SDL_LockSurface(_surf) != 0) {
        throw std::runtime_error(SDL_GetError());
    }
    _pixels = static_cast<Uint8*>(s->pixels);
    _pitch = s->pitch;
    _bpp   = SDL_BYTESPERPIXEL(_surf->format);
}

SurfaceLock::~SurfaceLock() {
    if (_surf) {
        SDL_UnlockSurface(_surf);
    }
}

SurfaceLock&
SurfaceLock::operator=(SurfaceLock &&lock) noexcept {
    if (this != &lock) {
        if (_surf) {
            SDL_UnlockSurface(_surf);
        }
        _surf = lock._surf;
        _pixels = lock._pixels;
        _pitch = lock._pitch;
        _bpp = lock._bpp;
        lock._surf = nullptr;
    }
    return *this;
}

SurfaceLock::SurfaceLock(SurfaceLock&& lock) noexcept {
    *this = std::move(lock);
}

SurfaceProcessing::SurfaceProcessing(const std::string &file_path)
{
    SDL_Surface* raw_surface = IMG_Load(file_path.c_str());
    if (!raw_surface) {
        throw std::runtime_error("Failed to load surface from file: " + file_path + " Error: " + SDL_GetError());
    }
    surface = SDL_ConvertSurface(raw_surface, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(raw_surface);
}

SurfaceProcessing::~SurfaceProcessing() {
    SDL_DestroySurface(surface);
}

bool SurfaceProcessing::get_bounding_rect(
    Uint8 alpha_threshold,
    SDL_Rect &out
) const {
    SurfaceLock locked_surface(surface);
    Uint8* pixels = locked_surface.data();
    int size_of_pixel_channel = locked_surface.bytes_per_pixel();
    int width = surface->w;
    int height = surface->h;
    int pitch = locked_surface.pitch();

    int min_x = std::numeric_limits<int>::max();
    int min_y = std::numeric_limits<int>::max();
    int max_x = -1, max_y = -1;

    // Scan through pixels to find bounding box (row major)
    for (int y = 0; y < height; ++y) {
        Uint8* row = pixels + y * pitch;
        for (int x = 0; x < width; ++x) {
            Uint8* pixel = row + x * size_of_pixel_channel;
            Uint8 alpha = pixel[3];

            if (alpha >= alpha_threshold) {
                min_x = std::min(min_x, x);
                min_y = std::min(min_y, y);
                max_x = std::max(max_x, x);
                max_y = std::max(max_y, y);
            }
        }
    }
    SDL_UnlockSurface(surface);
    if (max_x < 0 || max_y < 0) {
        // No opaque pixels found
        return false; 
    }
    out.x = min_x;
    out.y = min_y;
    out.w = (max_x - min_x) + 1;
    out.h = (max_y - min_y) + 1;
    return true;
}

std::unique_ptr<TextureProcessing> 
SurfaceProcessing::load_to_texture(
    SDL_Renderer* renderer
) const {
    std::unique_ptr<utils::TextureProcessing> texture =
        std::make_unique<utils::TextureProcessing>(renderer, surface);
    return texture;
}

};