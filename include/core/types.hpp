#pragma once

#include <Eigen/Core>
#include <Eigen/Geometry>

#include "astro/core/units.hpp"

namespace astro::core {

// ── Vecteurs ──────────────────────────────────────────────────────────────────
using Vector3 = Eigen::Vector3d;
using Vector6 = Eigen::Matrix<double, 6, 1>;

// ── Matrices ──────────────────────────────────────────────────────────────────
using Matrix3 = Eigen::Matrix3d;
using Matrix6 = Eigen::Matrix<double, 6, 6>;

// ── Rotation ──────────────────────────────────────────────────────────────────
using Quaternion = Eigen::Quaterniond;

} // namespace astro::core
