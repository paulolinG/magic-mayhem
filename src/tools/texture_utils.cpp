#include <SDL3/SDL_render.h>
#include <stdexcept>

#include "tools/texture_utils.hpp"


utils::TextureProcessing::TextureProcessing(
    SDL_Renderer* renderer,
    SDL_Surface* surface
) : renderer(renderer),
    texture(SDL_CreateTextureFromSurface(renderer, surface))
{
    if (!texture) {
        throw std::runtime_error("Failed to create texture from surface: " + std::string(SDL_GetError()));
    }
    SDL_SetTextureScaleMode(const_cast<SDL_Texture*>(texture), SDL_SCALEMODE_NEAREST);
}

utils::TextureProcessing::~TextureProcessing() {
    SDL_DestroyTexture(const_cast<SDL_Texture*>(texture));
}

void utils::TextureProcessing::render_texture(
    const SDL_FRect* src_rect,
    const SDL_FRect* dst_rect
) const {
    if (!SDL_RenderTexture(
        const_cast<SDL_Renderer*>(renderer), const_cast<SDL_Texture*>(texture), src_rect, dst_rect))
    {
        throw std::runtime_error("Failed to render texture: " + std::string(SDL_GetError()));
    }
}
