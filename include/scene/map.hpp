#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include <string>
#include <vector>

#include "tools/scene_utils.hpp"
#include "tools/texture_utils.hpp"
#include "game/type_aliases.hpp"


namespace scene {

    struct MapMetadata {
        size_t tile_size;
    };

    /**
     * @class Map
     * @brief A representation of a game Map
     */
    class Map {
    public:

        /**
         * @brief Constructs an instance of a Map class.o
         * 
         * @param[in] map A pointer to the underlying map surface exposed via SceneProcessing class
         * @param[in] metdata_path The path to the JSON file containing this map's metadata
         */
        explicit Map(const std::string &map_png, const std::string &metadata_path, SDL_Renderer* renderer);

        /**
         * @brief Renders the map to the given renderer
         * 
         * @param[in] renderer The renderer to use
         */
        void render(int window_width, int window_height) const;

    private:
        std::unique_ptr<utils::SceneProcessing> _scene;
        std::unique_ptr<utils::TextureProcessing> _texture;
        std::vector<game::TerrainBlock> _terrain;
        MapMetadata _metadata;
        int _sprite_width; 
        int _sprite_height;
    };

}