// #include <nlohmann/json.hpp>
// #include <fstream>
// #include <stdexcept>
// #include <fmt/format.h>
// #include <cmath>

// #include "scene/map.hpp"
// #include "scene/world_view.hpp"
// #include "core/constants.hpp"

// using namespace constants;

// scene::Map::Map(
//     const std::string &map_png,
//     const std::string &metadata_path, 
//     SDL_Renderer *renderer
// ) : _scene(std::make_unique<utils::SceneProcessing>(map_png)),
//     _texture(_scene->load_to_texture(renderer)),
//     _sprite_width(_scene->get_width()),
//     _sprite_height(_scene->get_height())
// {
//     _scene->get_terrain(_terrain);

//     using json = nlohmann::json;
//     std::ifstream json_file(metadata_path);
//     if (!json_file.is_open()) {
//         throw std::runtime_error(fmt::format(
//             "Failed to open JSON file at {}", metadata_path
//         ));
//     }
   
//     // Load the metadata from the JSON file
//     json json_data = json::parse(json_file);
//     _metadata.tile_size = json_data["tileSize"].get<int>();
// }


// void 
// scene::Map::render(int window_width, int window_height) const
// {
//     SDL_FRect src{0, 0, static_cast<float>(_sprite_bkwidth), static_cast<float>(_sprite_height)};
//     SDL_FRect dst{
//         0,
//         0,
//         world_to_screen_scale(MAP_WORLD_SIZE_W),
//         world_to_screen_scale(MAP_WORLD_SIZE_H)
//     };
//     dst.x = std::fabs(window_width - dst.w) / 2;
//     dst.y = std::fabs(window_height - dst.h) / 2;

//     _texture->render_texture(&src, &dst);
// }