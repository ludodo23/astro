// include/astro/trajectory/ephemeris_trajectory.hpp
#pragma once

#include "trajectory.hpp"

#include "astro/core/frame_registry.hpp"
#include "astro/core/ephemeris.hpp"

namespace astro::trajectory {

class EphemerisTrajectory final : public Trajectory {
public:

    EphemerisTrajectory(
        std::shared_ptr<
            astro::core::Ephemeris
        > ephemeris,
        int object_id,
        int frame_id,
        ts::TimePoint start,
        ts::TimePoint end
    )
        : ephemeris_(std::move(ephemeris)),
          object_id_(object_id),
          frame_id_(frame_id),
          start_(start),
          end_(end)
    {
    }

    astro::core::Vector3 position(
        const ts::TimePoint& t
    ) const override
    {
        return ephemeris_->state(
            object_id_,
            frame_id_,
            t
        ).position();
    }

    astro::core::Vector3 velocity(
        const ts::TimePoint& t
    ) const override
    {
        return ephemeris_->state(
            object_id_,
            frame_id_,
            t
        ).velocity();
    }

    ts::TimePoint start() const override
    {
        return start_;
    }

    ts::TimePoint end() const override
    {
        return end_;
    }

    int frame_id() const override
    {
        return frame_id_;
    }

    std::vector<ts::TimePoint>
    sample_times() const override
    {
        return {};
    }

private:

    std::shared_ptr<
        astro::core::Ephemeris
    > ephemeris_;

    int object_id_;

    int frame_id_;

    ts::TimePoint start_;
    ts::TimePoint end_;
};

}