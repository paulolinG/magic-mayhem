#include "game/motion.hpp"

using namespace game;


Motion::Motion(Velocity initial_speed, Acceleration accel)
    : speed(initial_speed), acceleration(accel) {}


Motion::Motion() : speed({0, 0}), acceleration({0, 0}) {}