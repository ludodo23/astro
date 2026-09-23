#include "astro/propagators/propagator.hpp"

namespace astro::propagators {

Propagator::Propagator(core::FrameId frame_id) : _frame_id(frame_id) {
}

core::FrameId Propagator::frame_id() const {
return _frame_id;
}

}  // namespace astro::propagators