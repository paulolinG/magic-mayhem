#include "game/hitbox.hpp"

void game::Hitbox::add_box(const Rectangle<float> &box) {
    _boxes.push_back(box);
}

