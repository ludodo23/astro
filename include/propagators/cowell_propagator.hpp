template<typename Method>
class CowellPropagator final : public Propagator {
public:

    CowellPropagator(
        orbit::Cartesian<double> state0,
        core::SimulationTime epoch,
        int frame_id,
        std::shared_ptr<core::FrameRegistry> frames,
        std::vector<std::shared_ptr<const dynamics::ForceModel>> forces,
        Method method,
        ode::Options options
    );

    std::unique_ptr<trajectory::Trajectory>
    propagate(
        const core::SimulationTime& start,
        const core::SimulationTime& end
    ) const override;

    int frame_id() const override;

private:

    orbit::Cartesian<double> state0_;
    core::SimulationTime epoch_;

    int frame_id_;

    std::shared_ptr<core::FrameRegistry> frames_;

    std::vector<std::shared_ptr<const dynamics::ForceModel>> forces_;

    Method method_;
    ode::Options options_;
};