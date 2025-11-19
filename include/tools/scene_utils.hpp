#pragma once

#include <SDL3/SDL.h>
#include <string>
#include <vector>
#include <cstdint>

#include "game/type_aliases.hpp"
#include "tools/texture_utils.hpp"

namespace utils {

    /**
     * @brief RGB representation
     */
    struct sRGB {
        Uint8 r;
        Uint8 g; 
        Uint8 b;
    };

    /**
     * @brief Creates a 64-bit key of two integers
     */
    static inline uint64_t run_key(int x0, int x1) {
        return static_cast<uint64_t>(
            static_cast<uint32_t>(x0 << 32) | static_cast<uint32_t>(x1)
        );
    }

    /**
     * @brief Computes the euclidean difference between colours a and b
     * 
     * @param[in] a The first RGB colour
     * @param[in] b The second RGB colour
     */
    double compute_distance(sRGB a, sRGB b);

    class SceneProcessing {
    public:
        /**
         * @brief Constructor for SceneProcessing class.
         * 
         * @param[in] file_path The path to the PNG image used for this scene.
         * @param[in] metadata_path The path to 
         */
        explicit SceneProcessing(const std::string &file_path);

        /**
         * @brief Destructor for SceneProcessing class.
         */
        ~SceneProcessing();

        /**
         * @brief Gets the terrain of the map in the form of rectangles.
         * 
         * @param[out] target_coordinates The coordinates of the pixels that fall under the tolerance 
         */
        void get_terrain(std::vector<game::TerrainBlock> &terrain_blocks);

        /**
         * @brief Loads the scene to a SDL_Texture.
         * 
         * @param[in] renderer The SDL Renderer to create the texture with.
         * @return A pointer to the created SDL_Texture.
         */
        std::unique_ptr<utils::TextureProcessing> load_to_texture(SDL_Renderer *renderer) const;

        int get_width() { return surface->w; }

        int get_height() { return surface->h; }

    private:
        /* Pointer to the SDL_Surface being processed */
        SDL_Surface* surface;
    };

}