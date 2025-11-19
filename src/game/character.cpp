#include "game/character.hpp"
#include "scene/world_view.hpp"

using namespace scene;

game::Character::Character(
    const std::string &character_png, 
    const std::string &metdata_path,
    SDL_Renderer *renderer
) : _surface(std::make_unique<utils::SurfaceProcessing>(character_png)),
    _texture(_surface->load_to_texture(renderer)),
    _sprite_width(_surface->get_width()),
    _sprite_height(_surface->get_height())
{

}

void
game::Character::render() 
{
    SDL_FRect src{0, 0, static_cast<float>(_sprite_width), static_cast<float>(_sprite_height)};
    SDL_FRect dst{
        world_to_screen_scale(10.0f),
        world_to_screen_scale(10.0f),
        world_to_screen_scale(10),
        world_to_screen_scale(10)
    };
    _texture->render_texture(&src, &dst);
}