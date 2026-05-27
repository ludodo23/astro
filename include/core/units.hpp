#pragma once

// ── mp-units façade ────────────────────────────────────────────────────────────
// Centralise tous les imports mp-units utilisés dans la lib.
// Les autres modules font : #include <astro/core/units.hpp>
// et travaillent dans le namespace astro::units.

#include <mp-units/systems/si.hpp>
#include <mp-units/systems/angular.hpp>
#include <mp-units/math.hpp>
#include <mp-units/format.hpp>   // std::format support

namespace astro::units {

// ── Importation sélective des unités courantes ────────────────────────────────
using namespace mp_units::si::unit_symbols;   // m, kg, s, N, rad, …
using namespace mp_units::angular::unit_symbols; // deg

// ── Alias de quantités scalaires ──────────────────────────────────────────────
// Raccourcis pour les types les plus utilisés dans la lib.

/// Longueur [m]
using Length   = mp_units::quantity<mp_units::si::metre,         double>;
/// Vitesse [m/s]
using Speed    = mp_units::quantity<mp_units::si::metre / mp_units::si::second, double>;
/// Durée [s]
using Duration = mp_units::quantity<mp_units::si::second,        double>;
/// Masse [kg]
using Mass     = mp_units::quantity<mp_units::si::kilogram,      double>;
/// Force [N]
using Force    = mp_units::quantity<mp_units::si::newton,        double>;
/// Angle [rad]
using Angle    = mp_units::quantity<mp_units::si::radian,        double>;
/// Impulsion spécifique [s]
using Isp      = mp_units::quantity<mp_units::si::second,        double>;
/// Paramètre gravitationnel μ = GM [m³/s²]
using GravParam = mp_units::quantity<
    mp_units::si::metre * mp_units::si::metre * mp_units::si::metre
    / (mp_units::si::second * mp_units::si::second), double>;
/// Pression [Pa = N/m²]
using Pressure = mp_units::quantity<mp_units::si::pascal,        double>;
/// Surface [m²]
using Area     = mp_units::quantity<mp_units::si::square_metre,  double>;

// ── Quantités vectorielles (Eigen comme type de représentation) ───────────────
// mp-units accepte n'importe quel type arithmétique comme Rep,
// y compris Eigen::Vector3d, tant qu'il supporte les opérations requises.
// La dimension/unité est vérifiée à la compilation ; les calculs Eigen
// sont exécutés sans surcoût.

#include <Eigen/Core>

/// Vecteur position [m]
using Position3 = mp_units::quantity<mp_units::si::metre,
                                     Eigen::Vector3d>;
/// Vecteur vitesse [m/s]
using Velocity3 = mp_units::quantity<mp_units::si::metre / mp_units::si::second,
                                     Eigen::Vector3d>;
/// Vecteur accélération [m/s²]
using Accel3    = mp_units::quantity<mp_units::si::metre / (mp_units::si::second
                                     * mp_units::si::second),
                                     Eigen::Vector3d>;
/// Vecteur force [N]
using Force3    = mp_units::quantity<mp_units::si::newton,
                                     Eigen::Vector3d>;

} // namespace astro::units
