#pragma once 

#include "game/physics.hpp"

namespace game {

    // 2D Velocity and Acceleration type aliases
    using Velocity = Vector2D<float>;
    using Acceleration = Vector2D<float>;
    using Position = Vector2D<float>;

    using TerrainBlock = Rectangle<float>;
}