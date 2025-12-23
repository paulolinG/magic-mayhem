#pragma once

#include "game/character.hpp"
#include "core/constants.hpp"
#include "core/key_handler.hpp"
#include "scene/animation.hpp"
#include "scene/world_view.hpp"


namespace game {
    
    /**
     * @class Mage
     * @brief A class that represents the Mage
     */
    struct Mage: public Character {
        
        /**
         * @brief Constructs an instance of the Mage class
         * 
         * @param[in] position The character's initial position
         * @param[in] hitbox The character's hitbox
         * @param[in] facing_right True if the character starts facing right, otherwise facing left
         */
        explicit Mage(
            Position position,
            bool facing_right
        ) : Character(position, facing_right ? CharacterStates::IdleRight : CharacterStates::IdleLeft)
        {}

    };

}