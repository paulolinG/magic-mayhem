#include <SDL3/SDL.h>

#include "tools/bounding_box_loader.hpp"
#include "scene/world_view.hpp"

game::Rectangle<float> 
utils::BoundingBoxLoader::load_bounding_box(
    std::shared_ptr<SurfaceRAII> box_surface
) {
    SurfaceLock surface{ box_surface->get_surface() };
    constexpr int size_of_pixel_channel{4};
    Uint8 *pixels = surface.data();
    const int width = surface.width();
    const int height = surface.height();
    const int pitch = surface.pitch();
    constexpr float alpha_threshold{0.7f};

    /* The unintialized coordinates of the bounding rectangle */
    int top_left_x{-1}, top_left_y{-1}, bottom_right_x{-1}, bottom_right_y{-1};

    for (size_t y{0}; y < height; ++y) {
        for (size_t x{0}; x < width; ++y) {
            Uint8 *pixel = pixels + y * pitch + x * size_of_pixel_channel; 
            constexpr int alpha_value_index{3};
            const float alpha_value = pixel[alpha_value_index] / 255.0f;

            if (alpha_value >= alpha_threshold) {
                top_left_x = std::min(top_left_x, static_cast<int>(x));
                top_left_y = std::max(top_left_y, static_cast<int>(y));
                bottom_right_x = std::max(bottom_right_x, static_cast<int>(x));
                bottom_right_y = std::max(bottom_right_y, static_cast<int>(y));
            }
        }
    }

    const float box_width = std::fabs(top_left_x - bottom_right_x);
    const float box_height = std::fabs(top_left_y - bottom_right_y);
    return game::Rectangle<float>(
        top_left_x,
        top_left_y, 
        box_width, 
        box_height
    );
}