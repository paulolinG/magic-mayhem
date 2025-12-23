#pragma once

#include "core/constants.hpp"
#include "game/type_aliases.hpp"

namespace scene {

// struct Camera {
//     float x = 0.0f;
//     float y = 0.0f;
//     float width = 
//     float zoom = 1.0f;
//     float pixels_per_unit = 10.0f;
// };

constexpr float world_to_screen_scale(float world_size) {
    return world_size * constants::PIXELS_PER_WORLD_UNIT;
}

constexpr float screen_to_world_scale(float screen_size)  {
    return screen_size / constants::PIXELS_PER_WORLD_UNIT;    
}

constexpr game::Position map_to_absolute_coordinates(
    const game::Position &position,
    float window_with, 
    float window_height
) {
    return game::Position(
       position._x + (window_with - world_to_screen_scale(constants::MAP_WORLD_SIZE_W)) / 2.0f,
       position._y + (window_height - world_to_screen_scale(constants::MAP_WORLD_SIZE_H)) / 2.0f
    );
}

constexpr float convert_y_origin_shift(float y) {
    return constants::MAP_WORLD_SIZE_H - y;
}

// constexpr float world_to_screen_x(const Camera& cam, float world_x) {
//     return (world_x - cam.x) * cam.pixels_per_unit * cam.zoom;
// }

// constexpr float world_to_screen_y(const Camera& cam, float world_y) {
//     return (world_y - cam.y) * cam.pixels_per_unit * cam.zoom;
// }

}