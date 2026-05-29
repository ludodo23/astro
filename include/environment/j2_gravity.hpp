// include/astro/environment/j2_gravity.hpp
#pragma once

#include <cmath>

#include "body.hpp"
#include "force_model.hpp"

namespace astro::environment {

/**
 * @brief J2 zonal harmonic perturbation.
 *
 * Evaluated in the body-fixed frame.
 */
class J2Gravity final : public ForceModel {
public:
    J2Gravity(
        BodyPtr body,
        std::shared_ptr<astro::frames::FrameRegistry> registry)
        : ForceModel(std::move(registry)),
          body_(std::move(body)) {}

    astro::core::Vector3 acceleration(
        double t,
        const astro::core::Vector6& state,
        int propagation_frame
    ) const override
    {
        const auto r_sc = state.position();

        // Spacecraft position wrt body in propagation frame
        const auto r_body =
            registry_->position(
                body_->frameId(),
                propagation_frame,
                t);

        const auto r_rel = r_sc - r_body;

        // Rotate into body-fixed frame
        const auto q =
            registry_->attitude(
                body_->frameId(),
                propagation_frame,
                t);

        const auto r = q.rotate(r_rel);

        const double x = r.x();
        const double y = r.y();
        const double z = r.z();

        const double r2 = x*x + y*y + z*z;
        const double r1 = std::sqrt(r2);
        const double z2 = z*z;

        const double mu = body_->mu();
        const double Re = body_->referenceRadius();
        const double J2 = body_->j2();

        const double factor =
            1.5 * J2 * mu * Re * Re
            / std::pow(r1, 5);

        const double k =
            5.0 * z2 / r2;

        astro::core::Vector3 a_bf{
            factor * x * (k - 1.0),
            factor * y * (k - 1.0),
            factor * z * (k - 3.0)
        };

        // Back to propagation frame
        return q.inverseRotate(a_bf);
    }

private:
    BodyPtr body_;
};

} // namespace astro::environment