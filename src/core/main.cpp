#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <string>

#include "tools/surface_utils.hpp"
#include "scene/map.hpp"
#include "game/character.hpp"
#include "scene/world_view.hpp"

static SDL_Window *window = nullptr;
static SDL_Renderer *renderer = nullptr;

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
        static std::string map_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "assets/MapLayout64x64.png";
        static std::string data_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "maps/sample_map.json";
        static std::string character_path = std::string(SDL_GetBasePath() ? SDL_GetBasePath() : "") + "assets/Mage_64x64.png";
        static scene::Map map(map_path, data_path, renderer);
        static game::Character character(character_path, data_path, renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        int alpha_threshold = 128;
        SDL_RenderClear(renderer);

        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        SDL_FRect dest_rect = { 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) };
        map.render(w, h);
        character.render();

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