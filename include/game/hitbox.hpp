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
        explicit Hitbox(const std::vector<Rectangle<int>> &boxes) : _boxes(boxes) {}

        /**
         * @brief Default constructor for Hitbox.
         */
        Hitbox() = default;

        /**
         * @brief Adds a rectangle to the hitbox.
         * @param box The rectangle to add.
         */
        void addBox(const Rectangle<int> &box);

        /**
         * @brief Friend function to check collision between two hitboxes.
         * @param a The first hitbox.
         * @param b The second hitbox.
         * @return True if the hitboxes collide, false otherwise.
         */
        friend bool collides(const Hitbox &a, const Hitbox &b);

    private:
        std::vector<Rectangle<int>> _boxes{};
    };

}