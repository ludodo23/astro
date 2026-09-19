#include "astro/trajectory/trajectory.hpp"

namespace astro {

std::vector<StateVector>
Trajectory::states_at(
    std::span<const ts::TimePoint> times) const
{
    std::vector<StateVector> result;
    result.reserve(times.size());

    for (const auto& t : times)
        result.push_back(state_at(t));

    return result;
}

std::vector<core::Vector3>
Trajectory::positions_at(
    std::span<const ts::TimePoint> times) const
{
    std::vector<core::Vector3> result;
    result.reserve(times.size());

    for (const auto& t : times)
        result.push_back(position_at(t));

    return result;
}

std::vector<core::Vector3>
Trajectory::velocities_at(
    std::span<const ts::TimePoint> times) const
{
    std::vector<core::Vector3> result;
    result.reserve(times.size());

    for (const auto& t : times)
        result.push_back(velocity_at(t));

    return result;
}

} // namespace astro