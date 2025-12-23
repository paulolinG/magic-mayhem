#pragma once

#include <SDL3/SDL.h>
#include <memory>

namespace utils {

    class TextureRAII {
    public:
        /**
         * @brief Constructor that initializes and takes ownership of a given SDL_Texture.
         * 
         * @param[in] renderer The SDL_Renderer to create the texture with.
         * @param[in] surface A pointer to an SDL_Surface object to create the texture from
         */
        explicit TextureRAII(SDL_Renderer *renderer, SDL_Surface *surface);  

        /**
         * @brief Default constructor for TextureRAII class
         */
        TextureRAII() : _renderer(nullptr), _texture(nullptr) {}

        /**
         * @brief Destructor that cleans up the owned SDL_Texture.
         */
        ~TextureRAII();

        /**
         * @brief Renders the texture to the given renderer.
         * 
         * @param[in] renderer The SDL_Renderer to render the texture to.
         * @param[in] src_rect The source rectangle to render from the texture.
         * @param[in] dst_rect The destination rectangle to render to the renderer.
         * 
         * // TODO: Change to using a smart pointer
         */
        void render_texture(const SDL_FRect* src_rect, const SDL_FRect* dst_rect) const;

    private:
        /* Pointer to the SDL_Texture being processed */
        const SDL_Renderer *_renderer;
        const SDL_Texture *_texture;
    };
    
}
