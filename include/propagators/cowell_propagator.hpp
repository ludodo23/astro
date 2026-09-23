#include "astro/propagators/propagator.hpp"

namespace astro::propagation {

template<typename Method>
class CowellPropagator final : public Propagator {
public:

    CowellPropagator(
        orbit::Cartesian<double> state0,
        ts::TimePoint epoch,
        core::FrameId frame_id,
        std::shared_ptr<core::FrameRegistry> frames,
        std::vector<std::shared_ptr<const dynamics::ForceModel>> forces,
        Method method,
        ode::Options options
    );

    std::unique_ptr<trajectory::Trajectory>
    propagate(
        const ts::TimePoint& start,
        const ts::TimePoint& end
    ) const override;

private:

    orbit::Cartesian<double> state0_;
    ts::TimePoint epoch_;

    std::shared_ptr<core::FrameRegistry> frames_;

    std::vector<std::shared_ptr<const dynamics::ForceModel>> forces_;

    Method method_;
    ode::Options options_;
};

} // namespace astro::propagation