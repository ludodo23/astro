// include/astro/environment/exponential_atmosphere.hpp
#pragma once

#include <cmath>

#include "astro/environment/atmosphere_model.hpp"

namespace astro::environment {

/**
 * @brief Simple exponential atmosphere model.
 */
class ExponentialAtmosphere final : public AtmosphereModel {
public:
    ExponentialAtmosphere(
        double rho0,
        double h0,
        double scale_height,
        double body_radius)
        : rho0_(rho0),
          h0_(h0),
          scale_height_(scale_height),
          body_radius_(body_radius) {}

    double density(
        double,
        const astro::core::Vector3& r_bf
    ) const override
    {
        const double altitude =
            r_bf.norm() - body_radius_;

        return rho0_
             * std::exp(
                 -(altitude - h0_)
                 / scale_height_);
    }

private:
    double rho0_;
    double h0_;
    double scale_height_;
    double body_radius_;
};

} // namespace astro::environment