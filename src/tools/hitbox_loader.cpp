#include <unordered_map>
#include <unordered_set>
#include <cstdlib>

#include "tools/hitbox_loader.hpp"
#include "core/constants.hpp"

void 
utils::HitboxLoader::load_hitbox(
    std::shared_ptr<SurfaceRAII> hitbox_surface, 
    std::vector<game::Rectangle<float>> &boxes
) {
    SurfaceLock surface = SurfaceLock(hitbox_surface->get_surface());
    Uint8* pixels = surface.data();
    constexpr int size_of_pixel_channel = 4;
    const int width = surface.width();
    const int height = surface.height();
    const int pitch = surface.pitch();
    constexpr float alpha_threshold = 0.7;

    std::unordered_map<uint64_t, game::Rectangle<float>> active, next_active;
    std::vector<game::Rectangle<float>> finished;

    /* Helper to retrieve the alpha value of the (x, y) pixel */
    const auto get_normalized_alpha_value = [pixels, pitch, size_of_pixel_channel](int x, int y) {
        Uint8 *pixel = pixels + y * pitch + x * size_of_pixel_channel;
        // Pixel contains RGBA values
        constexpr int alpha_value_index = 3;
        return pixel[alpha_value_index] / 255.0f;
    };

    /* Helper to create a hash for a rectangle using its left and right bounds */
    const auto hash_rectangle = [](int left_bound, int right_bound) {
        return static_cast<uint64_t>(
            static_cast<uint64_t>(left_bound) | (
                static_cast<uint64_t>(right_bound) << 32
            )
        );
    };

    const auto color_pixel = [pixels, pitch, size_of_pixel_channel](int x, int y) {
        Uint8* pixel = pixels + y * pitch + x * size_of_pixel_channel;
        pixel[0] = 255;
        pixel[1] = 0;
        pixel[2] = 0;
    };

    for (size_t y{0}; y < height; ++y) {
        int x = 0;
        std::unordered_set<uint64_t> seen_this_row;

        // Unitialized x-dimension bounds of the rectangle
        int left_bound = -1, right_bound = -1;
        while (x < width) {
            while (x < width && get_normalized_alpha_value(x, y) < alpha_threshold) ++x;
            if (x >= width) break;
            left_bound = x;
            while (x < width && get_normalized_alpha_value(x, y) >= alpha_threshold) ++x;
            right_bound = x;

            uint64_t hash = hash_rectangle(left_bound, right_bound);
            seen_this_row.insert(hash);
            
            auto it = active.find(hash);
            if (it == active.end()) {
                int width  = right_bound - left_bound;
                int height = 1;
                game::Rectangle<float> new_rectangle(
                    left_bound, y, width, height
                );
                next_active.emplace(hash, new_rectangle);
            } else {
                game::Rectangle<float> rectangle = it->second;
                rectangle._height += 1;
                next_active.emplace(hash, rectangle);
            }
        }
        // Finished rectangles are rectangles that were in active but did not move to next_active
        for (auto& [hash, rect] : active) {
            if (!seen_this_row.count(hash)) {
                finished.push_back(rect);
            }
        }
        active.swap(next_active);
        next_active.clear();
    }

    for (auto& [hash, rect]: active) {
        finished.push_back(rect);
    }

    for (const auto &rectangle: finished) {
        color_pixel(rectangle._top_left_x, rectangle._top_left_y);
        color_pixel(rectangle._top_left_x + rectangle._width - 1, rectangle._top_left_y);
        color_pixel(rectangle._top_left_x + rectangle._width - 1, rectangle._top_left_y + rectangle._height - 1);
        color_pixel(rectangle._top_left_x, rectangle._top_left_y + rectangle._height - 1);
    }
    boxes = std::move(finished);

}