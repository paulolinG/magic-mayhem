#pragma once

#include <memory>
#include <string>

#include "tools/texture_utils.hpp"
#include "tools/surface_utils.hpp"

#include "game/physics.hpp"
#include "game/hitbox.hpp"

#include "core/key_handler.hpp"
#include "core/constants.hpp"

#include "scene/animation.hpp"
#include "scene/world_view.hpp"

namespace game {

    /* Specs for characters */
    struct CharacterSpecs {
        float game_width = constants::CHARACTER_WIDTH;
        float game_height = constants::CHARACTER_HEIGHT;
        float speed = constants::CHARACTER_SPEED;
        float jump_height = constants::CHARACTER_JUMP_HEIGHT;
    };

    /* States that characters can be in */
    enum class CharacterStates {
        MovingRight,
        MovingLeft,
        IdleRight,
        IdleLeft,
        Jumping
    };

    /**
     * @class Character 
     * @brief Class representing an in-game character
     * 
     * @tparam States The states that the character can be in
     */
    struct Character {

        /**
         * @brief Constructs an instance of the Character class
         * 
         * @param[in] position The initial position of the character
         * @param[in] hitbox The hitbox of the character
         * @param[in] state The initial state of the character
         */
        explicit Character(
            Position position,
            CharacterStates state
        ) : _position(position),
            _specs(CharacterSpecs()),
            _current_state(state),
            _vertical_velocity(0.0f)
        {}

        /**
         * @brief Updates the character's animation state based on the given key code
         * 
         * @param[in] key_code The provided key code
         */
        void update_character_state(core::KeyEvent key_code);

        /**
         * @brief Updates the character's position
         * 
         * @param[in] time_delta The passed time
         * @param[in] bounding_box The bounding box of the character
         * @param[in] hitbox The hitbox of the character
         * @param[in] obstacles Obstacles for collision detection
         */
        void update_character_position(
            float time_delta, 
            const Rectangle<float> &character_bounding_box,
            const Hitbox &map_obstacles
        );

        /**
         * @brief Gets the current state of the character
         * 
         * @return The character's current state
         */
        CharacterStates get_current_state() { return _current_state; }

        /**
         * @brief Gets the target bounding box to render to
         * 
         * The target bounding box is determined from the character's position
         * 
         * @param[in] window_width The width of window the character will be rendered to
         * @param[in] window_height The height of the window the character will be rendered to
         */
        SDL_FRect get_render_destination_box(float window_width, float window_height) {
            // Convert game coordinates to screen coordinates
            game::Position screen_position_map_relative(
                scene::world_to_screen_scale(_position._x), 
                scene::world_to_screen_scale(scene::convert_y_origin_shift(_position._y))
            );
            game::Position absolute_position = scene::map_to_absolute_coordinates(
                screen_position_map_relative, window_width, window_height
            );
            return SDL_FRect {
                .x = absolute_position._x,
                .y = absolute_position._y,
                .w = scene::world_to_screen_scale(_specs.game_width),
                .h = scene::world_to_screen_scale(_specs.game_height)
            };
        }
        
        Position _position;
        CharacterSpecs _specs;
        CharacterStates _current_state;
        float _vertical_velocity;
        float _x_direction;
    };

}