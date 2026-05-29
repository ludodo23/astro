// include/astro/environment/force_model.hpp
#pragma once

#include <memory>

#include "astro/core/vector3.hpp"
#include "astro/core/vector6.hpp"
#include "astro/frames/frame_registry.hpp"

namespace astro::environment {

/**
 * @brief Base class for all perturbation models.
 */
class ForceModel {
public:
    explicit ForceModel(
        std::shared_ptr<astro::frames::FrameRegistry> registry)
        : registry_(std::move(registry)) {}

    virtual ~ForceModel() = default;

    /**
     * @brief Compute acceleration contribution.
     *
     * @param t Current epoch [s]
     * @param state Cartesian state
     * @param frame Propagation frame
     */
    virtual astro::core::Vector3 acceleration(
        double t,
        const astro::core::Vector6& state,
        int frame
    ) const = 0;

protected:
    std::shared_ptr<astro::frames::FrameRegistry> registry_;
};

} // namespace astro::environment