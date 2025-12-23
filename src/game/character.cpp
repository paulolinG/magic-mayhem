#include "game/character.hpp"

#include "scene/world_view.hpp"

void game::Character::update_character_state(core::KeyEvent key_code) {
    CharacterStates new_state;
    switch (key_code) {
        case core::KeyEvent::d_key:
            new_state = CharacterStates::MovingRight;
            _x_direction = 1.0f;
            break;
        case core::KeyEvent::a_key:
            new_state = CharacterStates::MovingLeft;
            _x_direction = -1.0f;
            break;
        default:
            if (_current_state == CharacterStates::MovingRight) {
                new_state = CharacterStates::IdleRight;
                _x_direction = 0.0f;
            }
            else if (_current_state == CharacterStates::MovingLeft) {
                new_state = CharacterStates::IdleLeft;
                _x_direction = 0.0f;
            }
            else {
                new_state = _current_state;
            }
    }
    _current_state = new_state;
}

void game::Character::update_character_position(
    float time_delta, 
    const Rectangle<float> &character_bounding_box,
    const Hitbox &map_obstacles
) {
    float x_distance = _specs.speed * time_delta;
    float updated_x = _position._x + _x_direction * x_distance;

    float y_distance = _vertical_velocity * time_delta;
    float updated_y = _position._y + y_distance;
    float updated_y_velocity = _vertical_velocity + constants::GRAVITY_ACCELERATION * time_delta;
   
    Rectangle<float> moved_character_bounding_box(
        updated_x,
        updated_y,
        character_bounding_box._width,
        character_bounding_box._height
    );

    for (const Rectangle<float> rectangle: map_obstacles._boxes) {
        if (!collides(character_bounding_box, rectangle)) {
            continue;
        }

        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Rectangle: %f %f %f %f", rectangle._top_left_x, rectangle._top_left_y, rectangle._width, rectangle._height);
        if (collides(moved_character_bounding_box, rectangle)) {
            SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Collided, %f, %f", rectangle._top_left_x, rectangle._top_left_y);
            if (_x_direction > 0) {
                updated_x = std::max(updated_x, _position._x - moved_character_bounding_box._width);
            } else if (_x_direction < 0) {
                updated_x = std::min(updated_x, _position._x);
            }
            if (_vertical_velocity > 0) {
                updated_y = std::min(updated_y, _position._y);
            }
            else {
                updated_y = std::max(updated_y, _position._y + moved_character_bounding_box._height);
                /* Character has hit the floor */
                updated_y_velocity = 0.0f;
            }
        }
    }

    _position._x = updated_x;
    _position._y = updated_y;
    _vertical_velocity = updated_y_velocity;
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Position: %f %f", updated_x, updated_y);
}

