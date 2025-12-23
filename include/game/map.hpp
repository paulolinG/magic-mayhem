#pragma once

#include <SDL3/SDL.h>
#include <vector>

#include "tools/texture_utils.hpp"
#include "game/hitbox.hpp"
#include "game/type_aliases.hpp"
#include "scene/world_view.hpp"


namespace game {

    /**
     * @class Map
     * @brief A representation of a game Map
     */
    class Map {
    public:
        /**
         * @brief Constructs an instance of the Map class
         * 
         * @param[in] width The game-width of the map
         * @param[in] height The game-height of the map
         * @param[in] terrain The terrain of the map
         */
        explicit Map(float width, 
                     float height, 
                     const game::Hitbox &terrain)
            : _width(width), _height(height), _terrain(terrain) {}

        float _width;
        float _height;
        game::Hitbox _terrain;
    };

}