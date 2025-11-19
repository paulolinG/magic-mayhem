#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include <string>

#include "tools/texture_utils.hpp"
#include "tools/surface_utils.hpp"
#include "game/physics.hpp"
#include "game/motion.hpp"
#include "game/hitbox.hpp"
#include "core/key_handler.hpp"

namespace game {

    class Character {
    public:
        explicit Character(
            const std::string &character_png, 
            const std::string &metadata_path,
            SDL_Renderer* Renderer
        );

        void render();

    private:
        Position _position;
        Motion _motion;
        Hitbox _hitbox;
        std::unique_ptr<utils::SurfaceProcessing> _surface;
        std::unique_ptr<utils::TextureProcessing> _texture;

        // core::KeyEventHandler key_handler{};

        int _game_width = 1;
        int _game_height = 1;
        int _sprite_width;
        int _sprite_height;
    };

}