#pragma once

#include <memory>
#include <string>
#include <vector>

namespace astro::environment {

/**
 * @brief Generic celestial body physical model.
 *
 * A body is attached to a frame through frame_id().
 * Ephemerides are handled externally by the FrameRegistry.
 */
class Body {
public:
    virtual ~Body() = default;

    /**
     * @brief Frame attached to the body center.
     */
    virtual core::FrameId frameId() const = 0;

    /**
     * @brief Gravitational parameter [m^3/s^2]
     */
    virtual double mu() const = 0;

    /**
     * @brief Reference equatorial radius [m]
     */
    virtual double referenceRadius() const = 0;

    /**
     * @brief J2 coefficient.
     */
    virtual double j2() const = 0;

    /**
     * @brief Maximum spherical harmonics degree available.
     */
    virtual int gravityDegree() const = 0;

    /**
     * @brief Maximum spherical harmonics order available.
     */
    virtual int gravityOrder() const = 0;

    /**
     * @brief Normalized cosine coefficient Cnm.
     */
    virtual double C(int n, int m) const = 0;

    /**
     * @brief Normalized sine coefficient Snm.
     */
    virtual double S(int n, int m) const = 0;
};

using BodyPtr = std::shared_ptr<Body>;

} // namespace astro::environment