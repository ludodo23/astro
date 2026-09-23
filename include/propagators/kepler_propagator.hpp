class KeplerPropagator final : public Propagator {
public:

    KeplerPropagator(
        orbit::Cartesian<double> state0,
        int frame_id
    );

    std::unique_ptr<trajectory::Trajectory>
    propagate(
        const core::SimulationTime& start,
        const core::SimulationTime& end
    ) const override;

    int frame_id() const override;

private:

    orbit::Cartesian<double> state0_;
    int frame_id_;
};