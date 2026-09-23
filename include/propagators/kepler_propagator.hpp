#pragma once

#include "astro/propagators/propagator.hpp"

namespace astro::propagation {

class KeplerPropagator final : public Propagator {
public:

    KeplerPropagator(
        orbit::Cartesian<double> state0,
        ts::TimePoint epoch,
        core::FrameId frame_id
    );

    std::unique_ptr<trajectory::Trajectory>
    propagate(
        const ts::TimePoint& start,
        const ts::TimePoint& end
    ) const override;

private:
    orbit::Cartesian<double> _state0;
    ts::TimePoint _epoch;

};
} // namespace astro::propagation