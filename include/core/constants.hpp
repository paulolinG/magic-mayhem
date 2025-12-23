#pragma once

#include <SDL3/SDL.h>
#include <string_view>

namespace constants {

constexpr float MAP_WORLD_SIZE_W = 100.0f;
constexpr float MAP_WORLD_SIZE_H = 50.0f;

// Conversion factor between world unit and pixel
constexpr float PIXELS_PER_WORLD_UNIT = 16.0f;

// Game tick frequency is set to 60 Hz;
constexpr float TICK_DT = 1.0 / 60.0;

// Animations play at 15 Hz;
constexpr float ANIMATION_FRAME_DURATION = 1.0 / 15.0 * 1000;

constexpr std::string_view ANIMATIONS_RELATIVE_PATH = "animations/";
constexpr std::string_view MODELS_RELATIVE_PATH = "sprites/";

// TODO: Move these to character asset manager (Factory)
constexpr float CHARACTER_WIDTH = 5.0f;
constexpr float CHARACTER_HEIGHT = 5.0f;
constexpr float CHARACTER_SPEED = 10.0f;
constexpr float CHARACTER_JUMP_HEIGHT = 4.0f;

constexpr size_t CHARACTER_ABILITY_COUNT = 4;

constexpr float GRAVITY_ACCELERATION = -1.0f;

}