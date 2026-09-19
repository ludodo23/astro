#include "astro/trajectory/sampled_trajectory.hpp"

#include "astro/core/error.hpp"
#include "astro/core/frame_registry.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace astro {

namespace {

void validate_samples(
    std::span<const ts::TimePoint> times,
    std::span<const StateVector> states)
{
    if (times.empty())
        throw core::DomainError(
            "SampledTrajectory requires at least one sample");

    if (times.size() != states.size())
        throw core::DomainError(
            "SampledTrajectory times/states size mismatch");

    for (std::size_t i = 1; i < times.size(); ++i) {
        if (!(times[i - 1] < times[i])) {
            throw core::DomainError(
                "SampledTrajectory times must be strictly increasing");
        }
    }
}

} // namespace


SampledTrajectory::SampledTrajectory(
    FrameId frame,
    std::vector<ts::TimePoint> times,
    std::vector<StateVector> states)
    : frame_(std::move(frame)),
      times_(std::move(times)),
      states_(std::move(states))
{
    validate_samples(times_, states_);
}


SampledTrajectory SampledTrajectory::from_samples(
    FrameId frame,
    std::span<const ts::TimePoint> times,
    std::span<const StateVector> states)
{
    return SampledTrajectory(
        std::move(frame),
        std::vector<ts::TimePoint>(times.begin(), times.end()),
        std::vector<StateVector>(states.begin(), states.end()));
}


FrameId SampledTrajectory::frame() const
{
    return frame_;
}


StateVector SampledTrajectory::state_at(
    const ts::TimePoint& t) const
{
    if (t < times_.front() || times_.back() < t)
        throw core::DomainError(
            "Requested time is outside SampledTrajectory validity interval");

    auto it = std::lower_bound(times_.begin(), times_.end(), t);

    if (it == times_.begin())
        return states_.front();

    if (it == times_.end())
        return states_.back();

    const std::size_t i =
        static_cast<std::size_t>(std::distance(times_.begin(), it));

    if (times_[i] == t)
        return states_[i];

    const double dt =
        (times_[i] - times_[i - 1]).seconds();

    const double alpha =
        (t - times_[i - 1]).seconds() / dt;

    return states_[i - 1] +
           alpha * (states_[i] - states_[i - 1]);
}


core::Vector3 SampledTrajectory::position_at(
    const ts::TimePoint& t) const
{
    return state_at(t).template head<3>();
}


core::Vector3 SampledTrajectory::velocity_at(
    const ts::TimePoint& t) const
{
    return state_at(t).template tail<3>();
}


orb::COE<double>
SampledTrajectory::orbital_elements_at(
    const ts::TimePoint& t) const
{
    const auto state = state_at(t);

    // À adapter à l'API exacte de FrameRegistry.
    const double mu = FrameRegistry::instance().mu(frame_);

    if (!(mu > 0.0))
        throw core::DomainError(
            "Cannot compute orbital elements: frame has no valid "
            "central-body gravitational parameter");

    const orb::Cart<double> cart{
        state(0), state(1), state(2),
        state(3), state(4), state(5)
    };

    return orb::cart_to_coe(cart, mu);
}


std::unique_ptr<Trajectory>
SampledTrajectory::transform_to(FrameId target) const
{
    if (target == frame_)
        return std::make_unique<SampledTrajectory>(*this);

    // À remplacer par l'API exacte de FrameRegistry / FrameGraph.
    const auto& registry = FrameRegistry::instance();

    std::vector<StateVector> transformed;
    transformed.reserve(states_.size());

    for (std::size_t i = 0; i < states_.size(); ++i) {
        transformed.push_back(
            registry.transform_state(
                states_[i],
                frame_,
                target,
                times_[i]));
    }

    return std::make_unique<SampledTrajectory>(
        target,
        times_,
        std::move(transformed));
}

} // namespace astro