#include <astro/core/simulation_time.hpp>

namespace astro::core {

// Définition des membres statiques — une seule unité de traduction.
ts::TimePoint SimulationTime::epoch_{
    ts::TimePoint::from_jd_utc(0.0)   // valeur sentinelle, écrasée par set_epoch()
};
SimulationTime::EpochState SimulationTime::state_ = SimulationTime::EpochState::Unset;

} // namespace astro::core
