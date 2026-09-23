#pragma once

#include "astro/trajectory/trajectory.hpp"

namespace astro::trajectory {

class KeplerianTrajectory final : public Trajectory {
public:
    KeplerianTrajectory(
        FrameId frame,
        orb::COE<double> elements,
        ts::TimePoint epoch);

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
    const orb::COE<double>& initial_elements() const noexcept {
        return elements_;
    }

    [[nodiscard]]
    const ts::TimePoint& epoch() const noexcept {
        return epoch_;
    }

private:
    FrameId frame_;
    orb::COE<double> elements_;
    ts::TimePoint epoch_;
};

} // namespace astro