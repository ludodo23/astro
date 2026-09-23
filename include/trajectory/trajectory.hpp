#pragma once

#include "astro/core/types.hpp"
#include "astro/core/error.hpp"

#include <time_scales.hpp>
#include <orbital_elements.hpp>

#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace astro::trajectory {

using StateVector = core::Vector6;

// Forward declarations
class FrameRegistry;

/// Identifiant d'un repère enregistré dans le FrameRegistry.
///
/// Le type réel peut être remplacé par celui utilisé par FrameRegistry.
using FrameId = std::string;


/**
 * @brief Base interface for all trajectories.
 *
 * A trajectory is a time-dependent state expressed in a single reference
 * frame.
 *
 * The StateVector itself deliberately carries no frame information. The
 * reference frame belongs to the trajectory.
 */
class Trajectory {
public:
    virtual ~Trajectory() = default;

    /// Reference frame in which the trajectory is expressed.
    [[nodiscard]]
    virtual FrameId frame() const = 0;

    /// State at an absolute time.
    [[nodiscard]]
    virtual StateVector state_at(const ts::TimePoint& t) const = 0;

    /// Position at an absolute time.
    [[nodiscard]]
    virtual core::Vector3 position_at(const ts::TimePoint& t) const = 0;

    /// Velocity at an absolute time.
    [[nodiscard]]
    virtual core::Vector3 velocity_at(const ts::TimePoint& t) const = 0;

    /**
     * @brief Classical orbital elements at an absolute time.
     *
     * Requires the trajectory frame to be associated with a central body
     * and therefore with a gravitational parameter μ.
     *
     * @throws core::DomainError if the frame has no central body.
     */
    [[nodiscard]]
    virtual orb::COE<double>
    orbital_elements_at(const ts::TimePoint& t) const = 0;

    /**
     * @brief Return an equivalent trajectory expressed in another frame.
     *
     * The original trajectory is not modified.
     *
     * @throws core::DomainError if the frame transformation is not defined.
     */
    [[nodiscard]]
    virtual std::unique_ptr<Trajectory>
    transform_to(FrameId target) const = 0;

    /**
     * @brief Sample the trajectory at several times.
     */
    [[nodiscard]]
    std::vector<StateVector>
    states_at(std::span<const ts::TimePoint> times) const;

    [[nodiscard]]
    std::vector<core::Vector3>
    positions_at(std::span<const ts::TimePoint> times) const;

    [[nodiscard]]
    std::vector<core::Vector3>
    velocities_at(std::span<const ts::TimePoint> times) const;
};

} // namespace astro