// include/astro/environment/point_mass_gravity.hpp
#pragma once

#include <cmath>

#include "body.hpp"
#include "force_model.hpp"

namespace astro::environment {

/**
 * @brief Generic N-body point-mass gravity.
 *
 * Works in ANY frame.
 *
 * Formula:
 *   a = -μ (r_sc - r_body) / |r_sc - r_body|^3
 *
 * If the propagation frame is centered on the body:
 *   r_body = 0
 *
 * which naturally reduces to central gravity.
 */
class PointMassGravity final : public ForceModel {
public:
    PointMassGravity(BodyPtr body)
        : body_(std::move(body)) {}

    core::Acceleration3 acceleration(
        const ts::TimePoint& t,
        const core::Position3& r,
        const core::Velocity3& v,
        const core::FrameRegistry& frames,
        int frame_id
    ) const override {
        const auto r_sc = r;

// TODO le cas où frame id n'est pas le même entre body et position passer en paramètre 

        const auto r_body =
            frames->position(
                body_->frameId(),
                propagation_frame,
                t);

        const auto d = r_sc - r_body;

        const double norm_d = d.norm();

        return -body_->mu()
             * d
             / (norm_d * norm_d * norm_d);
    }

private:
    BodyPtr body_;
};

} // namespace astro::environment