#pragma once

#include <cmath>
#include <vector>

#include "game/physics.hpp"

namespace game {

    class Hitbox {
    public:
        /**
         * @brief Constructor to initialize hitbox with a set of boxes.
         * @param boxes The rectangles defining the hitbox.
         */
        explicit Hitbox(const std::vector<Rectangle<float>> &boxes) : _boxes(boxes) {}

        /**
         * @brief Default constructor for Hitbox.
         */
        Hitbox() = default;

        /**
         * @brief Adds a rectangle to the hitbox.
         * @param box The rectangle to add.
         */
        void add_box(const Rectangle<float> &box);


        std::vector<Rectangle<float>> _boxes{};
    };

    /**
     * @class BoundedHitbox
     * @brief A hitbox and a bounding box to make collicion checking more efficient
     */
    struct BoundedHitbox {
        Rectangle<float> _bounding_box;
        Hitbox _hitbox;
    };
}