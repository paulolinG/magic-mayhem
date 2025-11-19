#pragma once

constexpr size_t MAP_WORLD_SIZE_W = 100;
constexpr size_t MAP_WORLD_SIZE_H = 50;


constexpr int PIXELS_PER_WORLD_UNIT = 10;

// Game tick frequency is set to 60 Hz;
constexpr double TICK_DT = 1.0 / 60.0;

// Animations play at 15 Hz;
constexpr double ANIMATION_FRAME_DURATION = 1.0 / 15.0;