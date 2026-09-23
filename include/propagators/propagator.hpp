#pragma once

#include <memory>
#include <times.hpp>

#include "astro/core/simulation_time.hpp"
#include "astro/trajectory/trajectory.hpp"
#include "astro/core/frame_registry.hpp"

namespace astro::propagation {

class Propagator {
public:
    Propagator(core::FrameId frame_id);
    virtual ~Propagator() = default;

    virtual std::unique_ptr<trajectory::Trajectory>
    propagate(
        const ts::TimePoint& start,
        const ts::TimePoint& end
    ) const = 0;

    core::FrameId frame_id() const;
private:
    core::FrameId _frame_id;
};

} // namespace astro::propagation