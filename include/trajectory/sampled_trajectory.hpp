#pragma once

#include "astro/trajectory/trajectory.hpp"

#include <vector>

namespace astro::trajectory {

class SampledTrajectory final : public Trajectory {
public:
    SampledTrajectory(
        FrameId frame,
        std::vector<ts::TimePoint> times,
        std::vector<StateVector> states);

    static SampledTrajectory from_samples(
        FrameId frame,
        std::span<const ts::TimePoint> times,
        std::span<const StateVector> states);

    [[nodiscard]]
    FrameId frame() const override;

    [[nodiscard]]
    StateVector state_at(const ts::TimePoint& t) const override;

    [[nodiscard]]
    core::Vector3 position_at(const ts::TimePoint& t) const override;

    [[nodiscard]]
    core::Vector3 velocity_at(const ts::TimePoint& t) const override;

    [[nodiscard]]
    orb::COE<double>
    orbital_elements_at(const ts::TimePoint& t) const override;

    [[nodiscard]]
    std::unique_ptr<Trajectory>
    transform_to(FrameId target) const override;

    [[nodiscard]]
    const std::vector<ts::TimePoint>& times() const noexcept {
        return times_;
    }

    [[nodiscard]]
    const std::vector<StateVector>& states() const noexcept {
        return states_;
    }

private:
    FrameId frame_;
    std::vector<ts::TimePoint> times_;
    std::vector<StateVector> states_;
};

} // namespace astro