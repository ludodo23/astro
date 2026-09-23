// include/astro/environment/atmospheric_drag.hpp
#pragma once

#include <cmath>
#include <memory>

#include "astro/environment/atmosphere_model.hpp"
#include "body.hpp"
#include "astro/environment/force_model.hpp"

namespace astro::environment {

/**
 * @brief Atmospheric drag acceleration.
 *
 * Works in ANY propagation frame.
 *
 * Internally:
 *   1. spacecraft state -> body-fixed frame
 *   2. atmosphere density evaluation
 *   3. relative velocity wrt rotating atmosphere
 *   4. acceleration back to propagation frame
 */
class AtmosphericDrag final : public ForceModel {
public:
    AtmosphericDrag(
        BodyPtr body,
        std::shared_ptr<AtmosphereModel> atmosphere,
        double cd,
        double area,
        double mass,
        std::shared_ptr<astro::frames::FrameRegistry> registry)
        : ForceModel(std::move(registry)),
          body_(std::move(body)),
          atmosphere_(std::move(atmosphere)),
          cd_(cd),
          area_(area),
          mass_(mass) {}

    astro::core::Vector3 acceleration(
        double t,
        const astro::core::Vector6& state,
        int propagation_frame
    ) const override
    {
        //
        // Spacecraft wrt body
        //
        const auto r_sc =
            state.position();

        const auto v_sc =
            state.velocity();

        const auto r_body =
            registry_->position(
                body_->frameId(),
                propagation_frame,
                t);

        const auto r_rel =
            r_sc - r_body;

        //
        // Transform into body-fixed frame
        //
        const auto q =
            registry_->attitude(
                body_->frameId(),
                propagation_frame,
                t);

        const auto r_bf =
            q.rotate(r_rel);

        //
        // Relative velocity wrt atmosphere
        //
        // Requires frame angular velocity:
        //
        // v_rel = v - ω × r
        //
        const auto omega =
            registry_->angularVelocity(
                body_->frameId(),
                propagation_frame,
                t);

        const auto v_rel =
            v_sc - omega.cross(r_rel);

        const auto v_rel_bf =
            q.rotate(v_rel);

        //
        // Density
        //
        const double rho =
            atmosphere_->density(
                t,
                r_bf);

        const double v =
            v_rel_bf.norm();

        if (v <= 0.0) {
            return {0.0, 0.0, 0.0};
        }

        //
        // Drag acceleration in body-fixed frame
        //
        const double factor =
            -0.5
            * rho
            * cd_
            * area_
            / mass_
            * v;

        const auto a_bf =
            factor * v_rel_bf;

        //
        // Back to propagation frame
        //
        return q.inverseRotate(a_bf);
    }

private:
    BodyPtr body_;

    std::shared_ptr<AtmosphereModel>
        atmosphere_;

    double cd_;
    double area_;
    double mass_;
};

} // namespace astro::environment