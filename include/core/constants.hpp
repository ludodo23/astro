#pragma once

namespace astro::core {

// ── Mathématiques ─────────────────────────────────────────────────────────────
inline constexpr double pi      = 3.141592653589793238462643383279502884;
inline constexpr double two_pi  = 2.0 * pi;
inline constexpr double deg2rad = pi / 180.0;
inline constexpr double rad2deg = 180.0 / pi;

// ── Physique générale ─────────────────────────────────────────────────────────
/// Vitesse de la lumière
inline constexpr double c = 2.99792458e8; // m/s
/// Constante gravitationnelle G
inline constexpr double G = 6.67430e-11; // m³/(kg·s²)

// ── Terre (WGS-84 / EGM96) ───────────────────────────────────────────────────
/// μ = GM [m³/s²]
inline constexpr double earth_mu     = 3.986004418e14; // m³/s²
/// Rayon équatorial
inline constexpr double earth_radius    = 6.3781363e6; // m
/// Aplatissement
inline constexpr double earth_f         = 1.0 / 298.257223563; // sans dimension
/// Coefficient J2 (sans dimension)
inline constexpr double earth_j2        = 1.08262668e-3; // sans dimension
/// Vitesse de rotation [rad/s]
inline constexpr double earth_omega       = 7.2921150e-5; // rad/s

// ── Lune ─────────────────────────────────────────────────────────────────────
inline constexpr double moon_mu      = 4.9048695e12; // m³/s²
inline constexpr double moon_radius     = 1.7374e6; // m

// ── Soleil ────────────────────────────────────────────────────────────────────
inline constexpr double sun_mu       = 1.32712440018e20; // m³/s²
inline constexpr double sun_radius      = 6.957e8; // m
/// Pression de radiation solaire à 1 UA
inline constexpr double solar_pressure = 4.56e-6; // Pa
/// 1 Unité Astronomique
inline constexpr double au              = 1.495978707e11; // m

// ── Temps ─────────────────────────────────────────────────────────────────────
inline constexpr double julian_day    = 86400.0; // secondes
inline constexpr double julian_year   = 31557600.0; // secondes 365.25 j
/// Jour julien de l'époque J2000.0
inline constexpr double j2000_jd        = 2451545.0;

} // namespace astro::core
