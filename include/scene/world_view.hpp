#pragma once

#include "game/constants.hpp"

namespace scene {

// struct Camera {
//     float x = 0.0f;
//     float y = 0.0f;
//     float width = 
//     float zoom = 1.0f;
//     float pixels_per_unit = 10.0f;
// };

constexpr float world_to_screen_scale(float world_size) {
    return world_size * PIXELS_PER_WORLD_UNIT;
}

constexpr float screen_to_world_scale(float screen_size)  {
    return screen_size / PIXELS_PER_WORLD_UNIT;    
}

// constexpr float world_to_screen_x(const Camera& cam, float world_x) {
//     return (world_x - cam.x) * cam.pixels_per_unit * cam.zoom;
// }

// constexpr float world_to_screen_y(const Camera& cam, float world_y) {
//     return (world_y - cam.y) * cam.pixels_per_unit * cam.zoom;
// }

}