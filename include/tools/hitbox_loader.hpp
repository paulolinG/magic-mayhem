#include <memory>
#include <vector>

#include "tools/surface_utils.hpp"
#include "game/physics.hpp"

namespace utils {

    /**
     * @class HitboxLoader 
     * @brief A helper class that can extract hitboxes from surfaces using alpha values
     */
    class HitboxLoader {
    public:
        /**
         * @brief Extracts the hitbox from the given surface
         * 
         * @param[in] hitbox_surface The surface used to extract the hitbox
         * @param[out] boxes The outputted boxes that make up the hitbox
         */
        static void load_hitbox(
            std::shared_ptr<SurfaceRAII> hitbox_surface,
            std::vector<game::Rectangle<float>> &boxes
        );
    };

}