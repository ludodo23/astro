// include/astro/environment/atmosphere_model.hpp
#pragma once

#include "astro/core/types.hpp"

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
     * 
     * @param r_bf Position in body-fixed frame [m]
     * @return Density [kg/m^3]
     */
    virtual double density(
        const core::Vector3& r_bf
    ) const = 0;
};

} // namespace astro::environment