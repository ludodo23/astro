#pragma once

#include <astro/core/units.hpp>

namespace astro::core::constants {

using namespace astro::units;

// ── Mathématiques ─────────────────────────────────────────────────────────────
inline constexpr double pi      = 3.141592653589793238462643383279502884;
inline constexpr double two_pi  = 2.0 * pi;
inline constexpr double deg2rad = pi / 180.0;
inline constexpr double rad2deg = 180.0 / pi;

// ── Physique générale ─────────────────────────────────────────────────────────
/// Vitesse de la lumière
inline constexpr Speed c = 2.99792458e8 * mp_units::si::metre_per_second;
/// Constante gravitationnelle G
inline constexpr auto G = 6.67430e-11 * (mp_units::si::metre
    * mp_units::si::metre * mp_units::si::metre)
    / (mp_units::si::kilogram * mp_units::si::second * mp_units::si::second);

// ── Terre (WGS-84 / EGM96) ───────────────────────────────────────────────────
/// μ = GM [m³/s²]
inline constexpr GravParam earth_mu     = 3.986004418e14 * (mp_units::si::metre
    * mp_units::si::metre * mp_units::si::metre)
    / (mp_units::si::second * mp_units::si::second);
/// Rayon équatorial
inline constexpr Length earth_radius    = 6.3781363e6 * mp_units::si::metre;
/// Aplatissement
inline constexpr double earth_f         = 1.0 / 298.257223563;
/// Coefficient J2 (sans dimension)
inline constexpr double earth_j2        = 1.08262668e-3;
/// Vitesse de rotation [rad/s]
inline constexpr auto earth_omega       = 7.2921150e-5 * mp_units::si::radian
                                          / mp_units::si::second;

// ── Lune ─────────────────────────────────────────────────────────────────────
inline constexpr GravParam moon_mu      = 4.9048695e12 * (mp_units::si::metre
    * mp_units::si::metre * mp_units::si::metre)
    / (mp_units::si::second * mp_units::si::second);
inline constexpr Length moon_radius     = 1.7374e6 * mp_units::si::metre;

// ── Soleil ────────────────────────────────────────────────────────────────────
inline constexpr GravParam sun_mu       = 1.32712440018e20 * (mp_units::si::metre
    * mp_units::si::metre * mp_units::si::metre)
    / (mp_units::si::second * mp_units::si::second);
inline constexpr Length sun_radius      = 6.957e8 * mp_units::si::metre;
/// Pression de radiation solaire à 1 UA
inline constexpr Pressure solar_pressure = 4.56e-6 * mp_units::si::pascal;
/// 1 Unité Astronomique
inline constexpr Length au              = 1.495978707e11 * mp_units::si::metre;

// ── Temps ─────────────────────────────────────────────────────────────────────
inline constexpr Duration julian_day    = 86400.0   * mp_units::si::second;
inline constexpr Duration julian_year   = 31557600.0 * mp_units::si::second; // 365.25 j
/// Jour julien de l'époque J2000.0
inline constexpr double j2000_jd        = 2451545.0;

} // namespace astro::core::constants
