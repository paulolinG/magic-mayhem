#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <string>
#include <memory>
#include <chrono>
#include <array>

#include "core/constants.hpp"
#include "tools/texture_utils.hpp"

namespace scene {

    /**
     * @brief Represents a frame in the animation
     * 
     * An animation is composed of a sprite sheet that contains
     * all of the animation's frames and a json file that contains information on
     * the region of the sprite sheet to display for a specific frame.
     */
    struct Frame {
        // The bounding rectangle of the frame
        float top_left_x;
        float top_left_y; 
        float width;
        float height;

        float duration;  // The duration of this frame
    };

    struct AnimationClip {
        std::vector<Frame> frames;  // The frames that make up this animation
        bool loop;                   // Whether this animation should play in a loop
    };

    /**
     * @class Animatior
     * @brief Manages the state of Animations
     */
    class Animator 
    {
    public:
        /**
         * @brief Constructs an instance of the Animator class
         * 
         * @param[in] animation_texture The sprite sheet texture to use for this animation
         * @param[in] animation_data The AnimationClip to use for this animation
         */
        explicit Animator(
            AnimationClip animation_data
        );

        Animator() = default;

        /**
         * @brief Resets the animation back to its initial state
         */
        void reset();

        /**
         * @brief Updates the animation state
         * 
         * @param[in] time_delta The amount of time that has passed
         */
        void update(float time_delta);

        /**
         * @brief Gets the current animation frame to use for rendering
         */
        Frame get_current_frame() const;

    private:
        AnimationClip _animation_data;
        int _current_frame_index;
        float _time_in_frame;
    };

    
    /* Concept for enumeration requirement */
    template<typename E>
    concept EnumType = std::is_enum_v<E>;
    
    /**
     * @class CharacterAnimations
     * @brief A mapping from a character's states to its aniamtions
     */
    template<EnumType State>
    struct StateAnimationMap {

        explicit StateAnimationMap() {}

        void set_animator(State e, const Animator &animator) { 
            _animators[static_cast<std::size_t>(e)] = animator;
        }
        
        void set_texture(State e, std::shared_ptr<utils::TextureRAII> texture) {
            _animation_sheets[static_cast<std::size_t>(e)] = texture;
        }

        const std::shared_ptr<utils::TextureRAII> get_texture(State e) { 
            return _animation_sheets[static_cast<std::size_t>(e)]; 
        }

        Animator &get_animator(State e) { 
            return _animators[static_cast<std::size_t>(e)]; 
        }

    private:
        std::array<Animator, constants::CHARACTER_ABILITY_COUNT> _animators;
        std::array<std::shared_ptr<utils::TextureRAII>, constants::CHARACTER_ABILITY_COUNT> _animation_sheets;
    };

        /**
     * @class CharacterAnimator
     * @brief Class responsible for animating a character
     */
    template<EnumType States> 
    struct CharacterAnimator {

        /**
         * @brief Constructs an instance of CharacterAnimator
         * 
         * @param[in] animations The character's animations
         * @param[in] initial_state The initial state of the characterj
         */
        explicit CharacterAnimator(
            scene::StateAnimationMap<States> animations, States initial_state)
            : _animations(animations), _previous_state(initial_state) {}

        /**
         * @brief Animates the character with the given state by updating the animation 
         *        frame to render
         * 
         * @param[in] dst The bounding box of the destination to render to
         * @param[in] state The state to render
         * @param[in] time_delta The time passed since the last animate call
         */
        void animate(States state, SDL_FRect dst, float time_delta) {
            if (state != _previous_state) {
                scene::Animator &animator = _animations.get_animator(_previous_state);
                animator.reset();
                _previous_state = state;
            }
            scene::Animator &animator = _animations.get_animator(state);
            const std::shared_ptr<utils::TextureRAII> animation_texture = _animations.get_texture(state);
            animator.update(time_delta);
            scene::Frame current_frame = animator.get_current_frame();
            SDL_FRect src{ 
                .x = current_frame.top_left_x,
                .y = current_frame.top_left_y,
                .w = current_frame.width,
                .h = current_frame.height
            };
            animation_texture->render_texture(&src, &dst);
        }

    private:
        States _previous_state;
        scene::StateAnimationMap<States> _animations;
    };
}
    