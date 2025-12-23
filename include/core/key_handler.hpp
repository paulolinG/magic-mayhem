#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_keycode.h>
#include <functional>
#include <unordered_map>

namespace core {

    /**
     * @enum KeyEvent
     * @brief A mapping from SDL key codes to KeyEvent members
     */
    enum class KeyEvent : int {
        s_key = SDLK_S,
        a_key = SDLK_A,
        w_key = SDLK_W,
        d_key = SDLK_D,
        none
    };

    /**
     * @class KeyEventHandler 
     * @brief Maps key events to registered callback functions
     */
    class KeyEventHandler {
    public:
        /**
         * @brief Constructs an instance of the KeyEventHandler class
         */
        explicit KeyEventHandler() {};

        /**
         * @brief Binds a callback function to the given key event
         * 
         * @param[in] event The key event
         * @param[in] callback The callback function to invoke on the key event
         */
        void register_event_handler(KeyEvent event, std::function<void()> callback);

    private:
        std::unordered_map<KeyEvent, std::function<void()>> _event_handler;
    };

}