#pragma once

#include <SDL3/SDL.h>
#include <memory>

#include "game/physics.hpp"
#include "game/motion.hpp"
#include "game/hitbox.hpp"
#include "game/type_aliases.hpp"
#include "tools/texture_utils.hpp"


namespace game {
   

    class Object {
    public:
        void render(SDL_Renderer* renderer);

    private:
        Position position;
        Motion motion;
        Hitbox hitbox;
        std::unique_ptr<utils::TextureProcessing> texture;
    };

}