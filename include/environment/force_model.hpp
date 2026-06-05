// include/astro/environment/force_model.hpp
#pragma once

#include <memory>

#include "astro/core/types.hpp"
#include "astro/core/units.hpp"
#include "astro/core/frame_registry.hpp"
#include <time_scales.hpp>

namespace astro::environment {

/**
 * @brief Base class for all perturbation models.
 */
class ForceModel {
public:
    virtual ~ForceModel() = default;

    /**
     * @brief Accélération spécifique (F/m)
     *
     * @param t      temps courant
     * @param r      position dans le frame de propagation
     * @param v      vitesse dans le frame de propagation
     * @param frames  accès aux transformations de repères
     * @param frame_id frame courant de propagation
     */
    virtual core::Acceleration3 acceleration(
        const ts::TimePoint& t,
        const core::Position3& r,
        const core::Velocity3& v,
        const core::FrameRegistry& frames,
        int frame_id
    ) const = 0;
};

} // namespace astro::environment