#pragma once

#include <astro/core/units.hpp>
#include <times/times.hpp>

#include <stdexcept>

namespace astro::core {

// ── SimulationTime ────────────────────────────────────────────────────────────
/// Contrat temporel de toute la lib astrodynamics.
///
/// ## Convention
/// Le `double t_rel` [s] qui circule dans les intégrateurs, interpolateurs et
/// stratégies FrameGraph est toujours des secondes depuis l'epoch statique.
///
///   t_abs = SimulationTime::epoch() + DeltaTime::from_seconds(t_rel)
///
/// ## Cycle de vie de l'epoch
///
///  ┌─────────┐  set_epoch()  ┌───────┐  lock_epoch()  ┌────────┐
///  │  Unset  │ ────────────► │ Ready │ ─────────────► │ Locked │
///  └─────────┘               └───────┘                └────────┘
///                              ▲  │ set_epoch()          │
///                              └──┘ (remplace)           │ unlock (RAII)
///                                                        ▼
///                                                    ┌───────┐
///                                                    │ Ready │
///                                                    └───────┘
///
/// - Unset  → set_epoch() autorisé, epoch() interdit
/// - Ready  → set_epoch() autorisé (remplace l'epoch), epoch() autorisé
/// - Locked → set_epoch() interdit (lève), epoch() autorisé
///            → utilisé pendant une propagation pour détecter les bugs
///
/// Le propagateur acquiert le verrou via lock_epoch() qui retourne un
/// EpochGuard RAII ; le unlock est automatique à la destruction de la guard.

struct SimulationTime {
    double t_rel;  ///< secondes depuis l'epoch statique

    // ── États de l'epoch ──────────────────────────────────────────────────────
    enum class EpochState { Unset, Ready, Locked };

    // ── EpochGuard — RAII lock/unlock ─────────────────────────────────────────
    /// Acquis par lock_epoch(), libéré automatiquement.
    /// Usage : auto guard = SimulationTime::lock_epoch();
    struct EpochGuard {
        EpochGuard(const EpochGuard&)            = delete;
        EpochGuard& operator=(const EpochGuard&) = delete;
        EpochGuard(EpochGuard&&)                 = default;
        ~EpochGuard() { SimulationTime::unlock_epoch_(); }
    private:
        friend struct SimulationTime;
        EpochGuard() = default;
    };

    // ── API statique ──────────────────────────────────────────────────────────

    /// Définit ou remplace l'epoch.
    /// @throws std::logic_error si l'epoch est verrouillée (propagation en cours).
    static void set_epoch(ts::TimePoint ep) {
        if (state_ == EpochState::Locked)
            throw std::logic_error(
                "SimulationTime::set_epoch() called while epoch is locked "
                "(propagation in progress)");
        epoch_ = std::move(ep);
        state_ = EpochState::Ready;
    }

    /// Accès en lecture à l'epoch.
    /// @throws std::logic_error si l'epoch n'a jamais été définie.
    static const ts::TimePoint& epoch() {
        if (state_ == EpochState::Unset)
            throw std::logic_error(
                "SimulationTime::epoch() called before set_epoch()");
        return epoch_;
    }

    static EpochState state() noexcept { return state_; }

    /// Verrouille l'epoch pour la durée d'une propagation.
    /// Retourne un guard RAII qui déverrouille à sa destruction.
    /// @throws std::logic_error si l'epoch n'est pas définie (state == Unset).
    [[nodiscard]] static EpochGuard lock_epoch() {
        if (state_ == EpochState::Unset)
            throw std::logic_error(
                "SimulationTime::lock_epoch() called before set_epoch()");
        state_ = EpochState::Locked;
        return EpochGuard{};
    }

    /// Réservé aux tests unitaires : remet l'état à Unset.
    static void reset_for_testing() noexcept {
        state_ = EpochState::Unset;
    }

    // ── Construction ──────────────────────────────────────────────────────────

    [[nodiscard]] static SimulationTime from_rel(double t = 0.0) noexcept {
        return SimulationTime{t};
    }

    [[nodiscard]] static SimulationTime from_absolute(const ts::TimePoint& t) {
        return SimulationTime{(t - epoch()).seconds()};
    }

    // ── Reconstruction ────────────────────────────────────────────────────────

    [[nodiscard]] ts::TimePoint absolute() const {
        return epoch() + ts::DeltaTime::from_seconds(t_rel);
    }

    // ── Avancement ────────────────────────────────────────────────────────────

    [[nodiscard]] SimulationTime advanced_by(double dt_s) const noexcept {
        return SimulationTime{t_rel + dt_s};
    }
    [[nodiscard]] SimulationTime advanced_by(ts::DeltaTime dt) const noexcept {
        return SimulationTime{t_rel + dt.seconds()};
    }
    [[nodiscard]] SimulationTime advanced_by(astro::units::Duration dt) const noexcept {
        return SimulationTime{t_rel + dt.numerical_value_in(mp_units::si::second)};
    }

    // ── mp-units ──────────────────────────────────────────────────────────────

    [[nodiscard]] astro::units::Duration duration_since_epoch() const noexcept {
        return t_rel * mp_units::si::second;
    }

    // ── Opérateurs ────────────────────────────────────────────────────────────

    [[nodiscard]] bool   operator< (const SimulationTime& o) const noexcept { return t_rel <  o.t_rel; }
    [[nodiscard]] bool   operator> (const SimulationTime& o) const noexcept { return t_rel >  o.t_rel; }
    [[nodiscard]] bool   operator<=(const SimulationTime& o) const noexcept { return t_rel <= o.t_rel; }
    [[nodiscard]] bool   operator>=(const SimulationTime& o) const noexcept { return t_rel >= o.t_rel; }
    [[nodiscard]] bool   operator==(const SimulationTime& o) const noexcept { return t_rel == o.t_rel; }
    [[nodiscard]] double operator- (const SimulationTime& o) const noexcept { return t_rel -  o.t_rel; }

private:
    static void unlock_epoch_() noexcept { state_ = EpochState::Ready; }

    static ts::TimePoint epoch_;
    static EpochState    state_;
};

} // namespace astro::core
