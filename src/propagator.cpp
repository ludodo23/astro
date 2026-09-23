#include "astro/propagators/propagator.hpp"

namespace astro::propagators {

Propagator::Propagator(core::FrameId frame_id) : _frame_id(frame_id) {
}

}  // namespace astro::propagators