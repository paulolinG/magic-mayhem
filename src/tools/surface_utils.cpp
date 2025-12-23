#include <limits>
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_surface.h>
#include <stdexcept>
#include <memory>

#include "tools/surface_utils.hpp"

namespace utils {

SurfaceLock::SurfaceLock(SDL_Surface *s): _surf(s)
{
    if (!_surf) {
        throw std::invalid_argument("SurfaceLock: null surface");
    }
    if (SDL_MUSTLOCK(_surf) && SDL_LockSurface(_surf) != 0) {
        throw std::runtime_error(SDL_GetError());
    }
    _pixels = static_cast<Uint8*>(s->pixels);
    _pitch = s->pitch;
    _bpp   = SDL_BYTESPERPIXEL(_surf->format);
}

SurfaceLock::~SurfaceLock() {
    if (_surf) {
        SDL_UnlockSurface(_surf);
    }
}

SurfaceLock&
SurfaceLock::operator=(SurfaceLock &&lock) noexcept {
    if (this != &lock) {
        if (_surf) {
            SDL_UnlockSurface(_surf);
        }
        _surf = lock._surf;
        _pixels = lock._pixels;
        _pitch = lock._pitch;
        _bpp = lock._bpp;
        lock._surf = nullptr;
    }
    return *this;
}

SurfaceLock::SurfaceLock(SurfaceLock&& lock) noexcept {
    *this = std::move(lock);
}

SurfaceRAII::SurfaceRAII(const std::string &file_path)
{
    SDL_Surface* raw_surface = IMG_Load(file_path.c_str());
    if (!raw_surface) {
        throw std::runtime_error("Failed to load surface from file: " + file_path + " Error: " + SDL_GetError());
    }
    _surface = SDL_ConvertSurface(raw_surface, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(raw_surface);
}

SurfaceRAII::~SurfaceRAII() {
    SDL_DestroySurface(_surface);
}

};