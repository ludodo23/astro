// include/astro/environment/nrlmsise00_atmosphere.hpp
#pragma once

#include "astro/environment/atmosphere_model.hpp"

namespace astro::environment {

/**
 * @brief Wrapper around NRLMSISE-00.
 */
class NRLMSISE00Atmosphere final
    : public AtmosphereModel
{
public:
    NRLMSISE00Atmosphere() = default;

    double density(
        double t,
        const astro::core::Vector3& r_bf
    ) const override
    {
        // TODO:
        // Interface official NRLMSISE-00 implementation.
        // Requires:
        //   - UTC/TAI time conversion
        //   - space weather data
        //   - geodetic conversion

        return 0.0;
    }
};

} // namespace astro::environment