// include/astro/environment/atmosphere_model.hpp
#pragma once

#include "astro/core/vector3.hpp"

namespace astro::environment {

/**
 * @brief Base atmosphere density model.
 *
 * Input position MUST be expressed in the body-fixed frame.
 */
class AtmosphereModel {
public:
    virtual ~AtmosphereModel() = default;

    /**
     * @brief Atmospheric density [kg/m^3]
     */
    virtual double density(
        double t,
        const astro::core::Vector3& r_bf
    ) const = 0;
};

} // namespace astro::environment