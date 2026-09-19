#pragma once

#include "astro/trajectory/trajectory.hpp"

namespace astro {

class Ephemeris;

class EphemerisTrajectory final : public Trajectory {
public:
    EphemerisTrajectory(
        const Ephemeris& ephemeris,
        BodyId body,
        FrameId frame);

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

private:
    const Ephemeris* ephemeris_;
    BodyId body_;
    FrameId frame_;
};

} // namespace astro