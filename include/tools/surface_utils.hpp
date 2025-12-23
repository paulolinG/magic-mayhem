#pragma once

#include <SDL3/SDL.h>
#include <cstddef>

#include "tools/texture_utils.hpp"


namespace utils {

    /**
     * @class SurfaceLock
     * @brief RAII wrapper for locking SDL surfaces
     */
    class SurfaceLock {
    public:

        /**
         * @brief Constructs an instance of a SurfaceLock
         * 
         * @param[in] s The surface to lock
         */
        explicit SurfaceLock(SDL_Surface *s);

        ~SurfaceLock();

        SurfaceLock(const SurfaceLock&) = delete;

        SurfaceLock& operator=(const SurfaceLock&) = delete;

        SurfaceLock(SurfaceLock&& lock) noexcept;

        SurfaceLock& operator=(SurfaceLock&& lock) noexcept;

        Uint8* data() { return _pixels; }

        int pitch() const { return _pitch; }

        int bytes_per_pixel() const { return _bpp; }

        int width() const { return _surf->w; }

        int height() const { return _surf->h; }

    private:
        SDL_Surface *_surf = nullptr;
        Uint8       *_pixels = nullptr;
        int         _pitch = 0;
        int         _bpp = 0;
    };


    /**
     * @class SurfaceProcessing
     * @brief A class for processing SDL_Surface objects to extract bounding rectangles.
     */
    class SurfaceRAII {
    public:
        /**
         * @brief Constructor that initializes and takes owneship of a given SDL_Surface.
         * 
         * @param[in] surface A unique pointer to an SDL_Surface object.
         */
        explicit SurfaceRAII(const std::string &file_path);
        
        /**
         * @brief Destreuctor that cleans up the owned SDL_Surface.
         */
        ~SurfaceRAII();

        /**
         * @brief Extracts the bounding rectangle of the surface.
         * 
         * @param[in] alpha_threshold The alpha threshold to consider a pixel as opaque.
         * @param[out] out An SDL_Rect to store the bounding rectangle.
         * @return true if a bounding rectangle was found, false otherwise.
         */
        bool get_bounding_rect(Uint8 alpha_threshold, SDL_Rect &out) const;

        /**
        * @brief Returns the width of the surface
        * 
        * @returns The surface width
        */
       int get_width() { return _surface->w; }

       /**
        * @brief Returns the height of the surface
        * 
        * @returns The surface height
        */
       int get_height() { return _surface->h; }

       /**
        * @brief Returnes the underlying pointer to the surface
        * 
        * @returns The pointer to the SDL surface
        */
        SDL_Surface *get_surface() { return _surface; }

    private:
        /* Pointer to the SDL_Surface being processed */
        SDL_Surface* _surface;
    };

}