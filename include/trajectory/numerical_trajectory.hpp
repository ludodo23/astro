// include/astro/trajectory/numerical_trajectory.hpp
#pragma once

#include <memory>
#include <vector>

#include "trajectory.hpp"

#include "solve_ivp.hpp"
#include "interpolation.hpp"

#include "astro/core/frame_registry.hpp"

namespace astro::trajectory {

class NumericalTrajectory final : public Trajectory {
public:

    using PositionInterpolator =
        interpolation::CubicHermiteInterpolator<
            astro::core::Vector3>;

    NumericalTrajectory(
        ts::TimePoint epoch,
        ode::Solution<astro::core::Vector3> solution,
        std::shared_ptr<astro::core::FrameRegistry> registry,
        int frame_id
    )
        : epoch_(std::move(epoch)),
          solution_(std::move(solution)),
          registry_(std::move(registry)),
          frame_id_(frame_id)
    {
        build_interpolator();
    }

    astro::core::Vector3 position(
        const ts::TimePoint& t
    ) const override
    {
        return position_interpolator_->evaluate(
            seconds_from_epoch(t)
        );
    }

    astro::core::Vector3 velocity(
        const ts::TimePoint& t
    ) const override
    {
        return position_interpolator_->derivative(
            seconds_from_epoch(t)
        );
    }

    ts::TimePoint start() const override
    {
        return epoch_ +
            ts::DeltaTime(solution_.t.front());
    }

    ts::TimePoint end() const override
    {
        return epoch_ +
            ts::DeltaTime(solution_.t.back());
    }

    int frame_id() const override
    {
        return frame_id_;
    }

    std::vector<ts::TimePoint>
    sample_times() const override
    {
        std::vector<ts::TimePoint> out;

        out.reserve(solution_.t.size());

        for (double dt : solution_.t) {
            out.push_back(
                epoch_ + ts::DeltaTime(dt)
            );
        }

        return out;
    }

    const ode::Solution<astro::core::Vector3>&
    solution() const
    {
        return solution_;
    }

private:

    void build_interpolator()
    {
        auto t =
            std::make_shared<
                const std::vector<double>
            >(solution_.t);

        auto r =
            std::make_shared<
                const std::vector<astro::core::Vector3>
            >(solution_.y);

        auto v =
            std::make_shared<
                const std::vector<astro::core::Vector3>
            >(*solution_.yp);

        position_interpolator_ =
            std::make_unique<
                PositionInterpolator
            >(t, r, v);
    }

    double seconds_from_epoch(
        const ts::TimePoint& t
    ) const
    {
        return (t - epoch_).seconds();
    }

private:

    ts::TimePoint epoch_;

    ode::Solution<
        astro::core::Vector3
    > solution_;

    std::shared_ptr<
        astro::core::FrameRegistry
    > registry_;

    int frame_id_;

    std::unique_ptr<
        PositionInterpolator
    > position_interpolator_;
};

}