#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <memory>
#include <chrono>
#include <string>

#include "tools/surface_utils.hpp"
#include "tools/texture_utils.hpp"
#include "tools/hitbox_loader.hpp"

#include "game/map.hpp"
#include "game/sample_mage.hpp"
#include "game/type_aliases.hpp"

#include "core/constants.hpp"

#include "scene/animation.hpp"
#include "scene/world_view.hpp"
#include "scene/animation.hpp"

static SDL_Window *window = nullptr;
static SDL_Renderer *renderer = nullptr;
auto start = std::chrono::high_resolution_clock::now();
auto flipped = false;
using namespace constants;

/**
 * @brief Main entry point for the application. Called once by SDL to initialize
 *        the application.
 * 
 * @param[in] appstate Pointer to a pointer that can be used to store application state.
 * @param[in] argc Number of command line arguments.
 * @param[in] argv Array of command line argument strings.
 * @return SDL_AppResult indicating whether to continue, succeed, or fail.
 */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    constexpr char app_name[] = "My SDL Application";
    constexpr char app_version[]  = "1.0alpha5";
    constexpr char app_identifier[] = "com.example.mysdlapp";

    if (!SDL_SetAppMetadata(app_name, app_version, app_identifier)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to set app metadata: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_InitFlags init_flags = SDL_INIT_VIDEO;
    if (!SDL_InitSubSystem(init_flags))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to initialize SDL subsystems: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    SDL_Rect usable = {0};
    if (!SDL_GetDisplayUsableBounds(display, &usable)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to get usable bounds: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    constexpr char window_title[] = "My SDL Window";
    int window_width = (usable.w * 3) / 4;
    int window_height = (usable.h * 3) / 4;
    if (!SDL_CreateWindowAndRenderer(window_title, window_width, window_height, 0, &window, &renderer))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create window and renderer: %s", SDL_GetError());
        SDL_QuitSubSystem(init_flags);
        return SDL_APP_FAILURE;
    }
    
    SDL_SetRenderLogicalPresentation(renderer, window_width, window_height, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE;  /* everything is okay, continue running the app! */
}

/**
 * @brief Called by SDL to update and render the application.
 * 
 * @param[in] appstate Pointer to application state.
 * @return SDL_AppResult indicating whether to continue, succeed, or fail.
 */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    try 
    {
        static std::string map_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "assets/sprites/MapLayout64x64.png";
        static std::string data_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "maps/sample_map.json";
        static std::string character_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "assets/sprites/Mage_64x64.png";
        static std::string anim_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "assets/animations/mage_walking_frames.png";

        // Surfaces for animations
        static SDL_Surface *anim_surface_right = IMG_Load(anim_path.c_str());
        static SDL_Surface *anim_surface_left = IMG_Load(anim_path.c_str());
        static SDL_Surface *anim_idle_left = IMG_Load(character_path.c_str());
        static std::shared_ptr<utils::SurfaceRAII> char_surface = std::make_shared<utils::SurfaceRAII>(
            character_path
        );

        static SDL_Surface *anim_idle_right = char_surface->get_surface(); // IMG_Load(character_path.c_str());

        static game::Hitbox char_hitbox;
        utils::HitboxLoader::load_hitbox(char_surface, char_hitbox, 1.0f, 1.0f);

        // Surface and texture for map
        static std::shared_ptr<utils::SurfaceRAII> map_surface = std::make_shared<utils::SurfaceRAII>(
            map_path
        );
        static game::Hitbox hitbox;
        utils::HitboxLoader::load_hitbox(map_surface, hitbox._boxes, constants::MAP_WORLD_SIZE_W, constants::MAP_WORLD_SIZE_H);
        static std::vector<game::Hitbox> hitboxes;
        if (hitboxes.size() == 0) {
            hitboxes.push_back(hitbox);
        }
        static std::shared_ptr<utils::TextureRAII> map_texture = std::make_shared<utils::TextureRAII>(
           renderer, map_surface->get_surface()
        );

        if (!flipped) {
            bool result = SDL_FlipSurface(anim_surface_left, SDL_FlipMode::SDL_FLIP_HORIZONTAL);
            if (!result) {
                SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Failed to flip surface");
                return SDL_APP_FAILURE;
            }
            result = SDL_FlipSurface(anim_idle_left, SDL_FlipMode::SDL_FLIP_HORIZONTAL);
            if (!result) {
                SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Failed to flip surface");
                return SDL_APP_FAILURE;
            }
            flipped = true;
        }

        static std::shared_ptr<utils::TextureRAII> animation_walking_right_texture =
            std::make_shared<utils::TextureRAII>(renderer, anim_surface_right);

        static std::shared_ptr<utils::TextureRAII> animation_walking_left_texture =
            std::make_shared<utils::TextureRAII>(renderer, anim_surface_left);

        static std::shared_ptr<utils::TextureRAII> animation_idle_right_texture =
            std::make_shared<utils::TextureRAII>(renderer, anim_idle_right);

        static std::shared_ptr<utils::TextureRAII> animation_idle_left_texture =
            std::make_shared<utils::TextureRAII>(renderer, anim_idle_left);

        static std::vector<scene::Frame> idle_frame {
            {   0.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
        };
        static std::vector<scene::Frame> frames = {
            {   0.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            {  64.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 128.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 192.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 256.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 320.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 384.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 448.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 512.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 576.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 640.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 704.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 768.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 832.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION },
            { 896.f,   0.f, 64.f, 64.f, ANIMATION_FRAME_DURATION }
        };
        static scene::AnimationClip animation_walking{
            .frames = frames,
            .loop = true
        };
        static scene::AnimationClip animation_idle{
            .frames = idle_frame,
            .loop = true
        };

        // We have to initalize the animation map
        static scene::StateAnimationMap<game::CharacterStates> animation_map;
        static scene::Animator animation_walking_animator(animation_walking);
        static scene::Animator animation_idle_aniamtor(animation_idle);

        // Setup the animation map
        animation_map.set_animator(game::CharacterStates::MovingRight, animation_walking_animator);
        animation_map.set_animator(game::CharacterStates::MovingLeft, animation_walking_animator);
        animation_map.set_animator(game::CharacterStates::IdleRight, animation_idle_aniamtor);
        animation_map.set_animator(game::CharacterStates::IdleLeft, animation_idle_aniamtor);

        animation_map.set_texture(game::CharacterStates::MovingRight, animation_walking_right_texture);
        animation_map.set_texture(game::CharacterStates::MovingLeft, animation_walking_left_texture);
        animation_map.set_texture(game::CharacterStates::IdleRight, animation_idle_right_texture);
        animation_map.set_texture(game::CharacterStates::IdleLeft, animation_idle_left_texture);

        static scene::CharacterAnimator mage_animator{animation_map, game::CharacterStates::IdleRight};

        static game::CharacterSpecs specs{
            .game_width = 5.0f,
            .game_height = 5.0f,
            .speed = 1.0f,
            .jump_height = 1.0f
        };
                static game::Mage mage(game::Position(0, constants::MAP_WORLD_SIZE_H), char_hitbox, true);
        const bool * keyboard_state = SDL_GetKeyboardState(NULL);
        if (keyboard_state[SDL_SCANCODE_D]) {
            mage.update_character_state(core::KeyEvent::d_key);
        }
        else if (keyboard_state[SDL_SCANCODE_A]) {
            mage.update_character_state(core::KeyEvent::a_key);
        }
        else {
            mage.update_character_state(core::KeyEvent::none);
        }

        auto time_now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> duration = time_now - start;
        
        // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, 
        //     "x: %f, y: %f, w: %f, h: %f",
        //     src.x, src.y, src.w, src.h
        // );
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        int alpha_threshold = 128;
        SDL_RenderClear(renderer);

        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        SDL_FRect dest_rect = { 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) };
        game::CharacterStates state = mage.get_current_state();
        SDL_FRect dst = mage.get_render_destination_box(w, h);

        game::Map map = game::Map(constants::MAP_WORLD_SIZE_W, constants::MAP_WORLD_SIZE_H, game::Hitbox());
        SDL_FRect map_dst{
            .x = (w - scene::world_to_screen_scale(map._width)) / 2.0f,
            .y = (h - scene::world_to_screen_scale(map._height)) / 2.0f,
            .w = scene::world_to_screen_scale(map._width),
            .h = scene::world_to_screen_scale(map._height)
        };
        map_texture->render_texture(NULL, &map_dst);

        // Character rendering
        mage.update_character_position(duration.count(), hitboxes);
        mage_animator.animate(state, dst, duration.count());

        start = time_now;

        SDL_RenderPresent(renderer);

        return SDL_APP_CONTINUE;  /* carry on with the program! */
    } 
    catch (const std::exception &e) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load wand surface: %s", e.what());
        return SDL_APP_FAILURE;
    }
}

/**
 * @brief Called by SDL to handle an SDL event
 * 
 * @param[in] appstate Pointer to application state.
 * @param[in] event Pointer to the SDL_Event to handle.
 * @return SDL_AppResult indicating whether to continue, succeed, or fail.
 */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

/**
 * @brief Called by SDL to clean up and quit the application.
 * 
 * @param[in] appstate Pointer to application state.
 * @param[in] result The result code from the application.
 */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{

}