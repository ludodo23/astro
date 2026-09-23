// include/astro/environment/spherical_harmonics.hpp
#pragma once

#include "body.hpp"
#include "astro/environment/force_model.hpp"

namespace astro::environment {

/**
 * @brief Full spherical harmonics gravity model.
 *
 * Uses normalized coefficients from Body.
 *
 * Evaluated in body-fixed frame.
 */
class SphericalHarmonics final : public ForceModel {
public:
    SphericalHarmonics(
        BodyPtr body,
        int degree,
        int order,
        std::shared_ptr<astro::frames::FrameRegistry> registry)
        : ForceModel(std::move(registry)),
          body_(std::move(body)),
          degree_(degree),
          order_(order) {}

    astro::core::Vector3 acceleration(
        double t,
        const astro::core::Vector6& state,
        int propagation_frame
    ) const override
    {
        // TODO:
        // Holmes-Featherstone implementation
        // using body_->C(n,m) and body_->S(n,m)

        return {0.0, 0.0, 0.0};
    }

private:
    BodyPtr body_;

    int degree_;
    int order_;
};

} // namespace astro::environment