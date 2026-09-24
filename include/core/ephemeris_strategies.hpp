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
    BEphemerisTranslation(
        const astro::core::Ephemeris& ephemeris,
        const ts::TimePoint& epoch,
        int target,
        int center)
        : m_ephemeris(&ephemeris),
          m_epoch(epoch),
          m_target(target),
          m_center(center)
    {
    }

    Vec3 operator()(
        double t,
        const FrameGraph<Backend>&) const
    {
        const auto time =
            m_epoch + ts::DeltaTime::from_seconds(t);

        const auto position =
            m_ephemeris->getPosition(
                time,
                m_target,
                m_center);

        return Backend::vec_from_xyz(
            position.x(),
            position.y(),
            position.z());
    }

private:
    const astro::core::Ephemeris* m_ephemeris;
    ts::TimePoint m_epoch;
    int m_target;
    int m_center;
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
        const ts::TimePoint& epoch,
        int target,
        int center)
        : m_ephemeris(&ephemeris),
          m_epoch(epoch),
          m_target(target),
          m_center(center)
    {
    }

    Quaternion operator()(
        double t,
        const FrameGraph<Backend>& /* graph */
    ) const
    {
        const auto time =
            m_epoch + ts::DeltaTime::from_seconds(t);

        auto q_target_root = m_ephemeris->getAttitude(
            time,
            m_target
        );
         auto q_center_root = m_ephemeris->getAttitude(
            time,
            m_center
        );

        return q_target_root * q_center_root.conjugate();
    }

private:

    const astro::core::Ephemeris* m_ephemeris;
    ts::TimePoint m_epoch;
    int m_target;
    int m_center;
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