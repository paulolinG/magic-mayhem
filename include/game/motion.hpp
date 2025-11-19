#pragma once

#include "game/physics.hpp"
#include "game/type_aliases.hpp"

namespace game {

    class Motion {
    public:
        /**
         * @brief Constructor to initialize motion parameters.
         * 
         * @param[in] initial_speed The initial velocity of the object.
         * @param[in] maximum_speed The maximum velocity the object can reach.
         * @param[in] accel The acceleration of the object.
         */
        Motion(Velocity initial_speed, Acceleration accel);

        /**
         * @brief Default constructor initializing motion parameters to zero.
         */
        Motion();

        /**
         * @brief Set a new speed for the object.
         * 
         * @param[in] new_speed The new velocity to set.
         */
        inline void set_speed(Velocity new_speed) { speed = new_speed; }

        /**
         * @brief Set a new acceleration for the object.
         * 
         * @param[in] new_acceleration The new acceleration to set.
         */
        inline void set_acceleration(Acceleration new_acceleration) { acceleration = new_acceleration; }

    private:
        Velocity speed;
        Acceleration acceleration;
    };

}
