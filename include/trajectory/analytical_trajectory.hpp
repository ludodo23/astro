// include/astro/trajectory/analytical_trajectory.hpp
#pragma once

#include <functional>

#include "trajectory.hpp"

namespace astro::trajectory {

class AnalyticalTrajectory final : public Trajectory {
public:

    using PositionFunction =
        std::function<
            astro::core::Vector3(
                const ts::TimePoint&)
        >;

    using VelocityFunction =
        std::function<
            astro::core::Vector3(
                const ts::TimePoint&)
        >;

    AnalyticalTrajectory(
        PositionFunction position,
        VelocityFunction velocity,
        ts::TimePoint start,
        ts::TimePoint end,
        int frame_id
    )
        : position_(std::move(position)),
          velocity_(std::move(velocity)),
          start_(start),
          end_(end),
          frame_id_(frame_id)
    {
    }

    astro::core::Vector3 position(
        const ts::TimePoint& t
    ) const override
    {
        return position_(t);
    }

    astro::core::Vector3 velocity(
        const ts::TimePoint& t
    ) const override
    {
        return velocity_(t);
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

    PositionFunction position_;
    VelocityFunction velocity_;

    ts::TimePoint start_;
    ts::TimePoint end_;

    int frame_id_;
};

}