cmake_minimum_required(VERSION 3.11)

project(FirstGame)

include(FetchContent)


# Fetch the fmt library
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        e69e5f977d458f2650bb346dadf2ad30c5320281) # 10.2.1
FetchContent_MakeAvailable(fmt)

# Fetch the nlohmann_json library
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

# Option to choose between vendored SDL or system-installed SDL
option(VENDORED_SDL "Use vendored libraries" ON)
if (VENDORED_SDL)
    add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
    add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
else()
    find_package(SDL3 REQUIRED CONFIG REQUESTED COMPONENTS SDL3-shared)
    find_package(SDL3_image REQUIRED CONFIG REQUESTED COMPONENTS SDL3_image-shared)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(GAME_ASSETS_DIR ${CMAKE_SOURCE_DIR}/src/assets)
set(GAME_MAPS_DIR ${CMAKE_SOURCE_DIR}/src/maps)

# Create your game executable target as usual
add_executable(mygame
    src/core/main.cpp
    src/core/key_handler.cpp

    src/tools/surface_utils.cpp
    src/tools/texture_utils.cpp
    src/tools/hitbox_loader.cpp

    src/game/object.cpp
    src/game/character.cpp
    src/game/sample_mage.cpp
    src/game/hitbox.cpp

    src/scene/map.cpp
    src/scene/animation.cpp
)

# Copy assets to the output directory after building
add_custom_command(TARGET mygame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${GAME_ASSETS_DIR}
    $<TARGET_FILE_DIR:mygame>/assets
)

add_custom_command(TARGET mygame POST_BUILD
   COMMAND ${CMAKE_COMMAND} -E copy_directory
   ${GAME_MAPS_DIR}
   $<TARGET_FILE_DIR:mygame>/maps
)


# Link to the actual SDL3 library.
target_link_libraries(mygame PRIVATE
  SDL3::SDL3
  SDL3_image::SDL3_image
  nlohmann_json::nlohmann_json
  fmt::fmt 
)

target_include_directories(mygame PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_compile_features(mygame PRIVATE cxx_std_20)