#pragma once

#include <cmath>

#include "astro/core/ephemeris.hpp"
#include <frames.hpp>

namespace astro::core
{

// ============================================================================
// Ephemeris Translation
// ============================================================================

template <typename Backend>
class BEphemerisTranslation
{
public:

    using Vec3 = typename Backend::Vector3;

public:

    BEphemerisTranslation() = delete;

    BEphemerisTranslation(
        const astro::core::Ephemeris& ephemeris,
        int target,
        int center,
        double jd0,
        double jd1
    )
        : m_ephemeris(&ephemeris),
          m_target(target),
          m_center(center),
          m_jd0(jd0),
          m_jd1(jd1)
    {
    }

    Vec3 operator()(
        double t,
        const FrameGraph<Backend>& /* graph */
    ) const
    {
        /*
         * FrameGraph time is expressed in seconds from the
         * reference epoch.
         *
         * CALCEPH expects a Julian Date split into two parts.
         */
        const double jd = t / 86400.0;

        const double jd0 = m_jd0 + jd;
        const double jd1 = m_jd1;

        const auto position =
            m_ephemeris->getPosition(
                jd0,
                jd1,
                m_target,
                m_center
            );

        return Backend::vec_from_xyz(
            position.x(),
            position.y(),
            position.z()
        );
    }

private:

    const astro::core::Ephemeris* m_ephemeris;

    int m_target;
    int m_center;

    double m_jd0;
    double m_jd1;
};


// ============================================================================
// Ephemeris Rotation
// ============================================================================

template <typename Backend>
class BEphemerisRotation
{
public:

    using Quaternion = typename Backend::Quaternion;

public:

    BEphemerisRotation() = delete;

    BEphemerisRotation(
        const astro::core::Ephemeris& ephemeris,
        int target,
        double jd0,
        double jd1
    )
        : m_ephemeris(&ephemeris),
          m_target(target),
          m_jd0(jd0),
          m_jd1(jd1)
    {
    }

    Quaternion operator()(
        double t,
        const FrameGraph<Backend>& /* graph */
    ) const
    {
        const double jd = t / 86400.0;

        const double jd0 = m_jd0 + jd;
        const double jd1 = m_jd1;

        return m_ephemeris->getAttitude(
            jd0,
            jd1,
            m_target
        );
    }

private:

    const astro::core::Ephemeris* m_ephemeris;

    int m_target;

    double m_jd0;
    double m_jd1;
};


// ============================================================================
// Eigen aliases
// ============================================================================

#ifdef FRAMES_WITH_EIGEN

using EphemerisTranslation =
    BEphemerisTranslation<EigenBackend>;

using EphemerisRotation =
    BEphemerisRotation<EigenBackend>;

#endif

} // namespace astro::core