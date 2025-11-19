#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_keycode.h>
#include <functional>

namespace core {

    class KeyEventHandler {
    public:

        /**
         * @brief Default constructor for the KeyEventHandler class.
         */
        explicit KeyEventHandler() = default;

        /**
         * @brief Sets the callback function for moving down.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_move_down(std::function<void()> callback, SDL_Keycode code = SDLK_S);

        /**
         * @brief Sets the callback function for jumping.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_jump(std::function<void()> callback, SDL_Keycode code = SDLK_W);

        /**
         * @brief Sets the callback function for moving left.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_move_left(std::function<void()> callback, SDL_Keycode code = SDLK_A);

        /**
         * @brief Sets the callback function for moving right.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_move_right(std::function<void()> callback, SDL_Keycode code = SDLK_D);

        /**
         * @brief Sets the callback function for using ability 1.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_key_ability_1(std::function<void()> callback, SDL_Keycode code = SDLK_H);

        /**
         * @brief Sets the callback function for using ability 2.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_key_ability_2(std::function<void()> callback, SDL_Keycode code = SDLK_J);

        /**
         * @brief Sets the callback function for using ability 3.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_key_ability_3(std::function<void()> callback, SDL_Keycode = SDLK_K);

        /**
         * @brief Sets the callback function for using ability 4.
         * 
         * @param[in] callback The callback function to set.
         * @param[in] code The SDL key code used to trigger the callback.
         */
        void set_on_key_ability_4(std::function<void()> callback, SDL_Keycode = SDLK_L);

        /**
         * @brief Starts polling for key inputs
         */
        void start_key_polling();

    private:
        
        /**
         * @brief Invokes the callback corresponding to key
         */
        void dispatch(SDL_Keycode key); 

        std::function<void()> on_key_move_down;
        std::function<void()> on_key_move_left;
        std::function<void()> on_key_move_right;
        std::function<void()> on_key_jump;

        std::function<void()> on_key_ability_1;
        std::function<void()> on_key_ability_2;
        std::function<void()> on_key_ability_3;
        std::function<void()> on_key_ability_4;

        std::function<void()> callback_list[8];
    };

}