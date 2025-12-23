#include <string>
#include <stdexcept>
#include <numeric>
#include <cmath>
#include <SDL3/SDL.h>

#include "scene/animation.hpp"
#include "core/constants.hpp"


scene::Animator::Animator(
    AnimationClip animation_data
) : _animation_data(animation_data),
    _current_frame_index(0),
    _time_in_frame(0.0f)
{}


void scene::Animator::reset() {
    _current_frame_index = 0;
    _time_in_frame = 0.0f;
}

void scene::Animator::update(float delta_time)
{
    _time_in_frame += delta_time;
    while (_time_in_frame >= _animation_data.frames[_current_frame_index].duration)
    { 
        _time_in_frame -= _animation_data.frames[_current_frame_index].duration;
        if (_animation_data.loop) 
        {
            _current_frame_index = 
                (_current_frame_index + 1) % static_cast<int>(_animation_data.frames.size());
        }
        else if (_current_frame_index + 1 < _animation_data.frames.size())
        {
           _current_frame_index += 1;
        }
    }
}

scene::Frame scene::Animator::get_current_frame() const {
    return _animation_data.frames[_current_frame_index];
}