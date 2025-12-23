#include <memory>

#include "tools/surface_utils.hpp"
#include "game/physics.hpp"

namespace utils {

    /**
     * @class BoundingBoxLoader
     * @brief A helper class that can extract the bounding box from a surface using alpha values
     */
    class BoundingBoxLoader {
    public:

        /**
         * @brief Extracts the bounding box from the given surface
         * 
         * @param[in] surface The surface used to extract the bounding box
         * @param[in] target_width The target width of the surface used for scaling the bounding box width
         * @param[in] target_height The target height of the surface used for scaling the bounding box height
         * @return The bounding box
         */
        static game::Rectangle<float> load_bounding_box(
            std::shared_ptr<SurfaceRAII> box_surface
        );
    };

}