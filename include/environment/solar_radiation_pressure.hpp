// include/astro/environment/solar_radiation_pressure.hpp
#pragma once

#include <cmath>

#include "body.hpp"
#include "astro/environment/force_model.hpp"

namespace astro::environment {

/**
 * @brief Cannonball solar radiation pressure model.
 */
class SolarRadiationPressure final : public ForceModel {
public:
    SolarRadiationPressure(
        BodyPtr sun,
        double cr,
        double area,
        double mass,
        std::shared_ptr<astro::frames::FrameRegistry> registry)
        : ForceModel(std::move(registry)),
          sun_(std::move(sun)),
          cr_(cr),
          area_(area),
          mass_(mass) {}

    astro::core::Vector3 acceleration(
        double t,
        const astro::core::Vector6& state,
        int propagation_frame
    ) const override
    {
        const auto r_sc = state.position();

        const auto r_sun =
            registry_->position(
                sun_->frameId(),
                propagation_frame,
                t);

        const auto d = r_sc - r_sun;

        const double AU =
            149597870700.0;

        const double P0 =
            4.56e-6;

        const double norm_d =
            d.norm();

        const double factor =
            P0
            * (AU * AU)
            / (norm_d * norm_d)
            * cr_
            * area_
            / mass_;

        return factor * d.normalized();
    }

private:
    BodyPtr sun_;

    double cr_;
    double area_;
    double mass_;
};

} // namespace astro::environment