// include/astro/trajectory/orbital_trajectory.hpp
#pragma once

#include <vector>

#include "time_scales.hpp"

namespace astro::trajectory {

template<typename Elements>
class OrbitalTrajectory {
public:

    OrbitalTrajectory(
        std::vector<ts::TimePoint> times,
        std::vector<Elements> elements
    )
        : times_(std::move(times)),
          elements_(std::move(elements))
    {
    }

    const std::vector<ts::TimePoint>& times() const
    {
        return times_;
    }

    const std::vector<Elements>& elements() const
    {
        return elements_;
    }

    std::size_t size() const
    {
        return elements_.size();
    }

    bool empty() const
    {
        return elements_.empty();
    }

    const Elements& operator[](std::size_t i) const
    {
        return elements_[i];
    }

private:
    std::vector<ts::TimePoint> times_;
    std::vector<Elements> elements_;
};

} // namespace astro::trajectory