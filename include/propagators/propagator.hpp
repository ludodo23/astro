// include/astro/propagation/propagator.hpp
#pragma once

#include <memory>
#include <times.hpp>

#include "astro/core/simulation_time.hpp"
#include "astro/trajectory/trajectory.hpp"

namespace astro::propagation {

class Propagator {
public:
    virtual ~Propagator() = default;

    virtual std::unique_ptr<trajectory::Trajectory>
    propagate(
        const core::SimulationTime& start,
        const core::SimulationTime& end
    ) const = 0;

    virtual int frame_id() const = 0;
};

} // namespace astro::propagation