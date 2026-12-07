# ADR 0004: Time frames and units

Status: Proposed
Date: 2026-12-06

## Context
Astrodynamics is sensitive to time scales, rotating frames and dimensional errors.

## Decision
Use Times for absolute epochs and continuous SI durations; use relative integration time. Explicit frame IDs and transform conventions, including transport velocity and acceleration. Astro implements IAU/IERS strategies with EOP and ephemeris providers. Use mp-units at physical boundaries and documented SI Eigen vectors internally. Never silently reinterpret UTC, TDB, TEME or mean elements.

## Alternatives and trade-offs
Raw doubles everywhere are fast but ambiguous; quantity types throughout Eigen/ODE may impose interoperability costs.

## Consequences and validation
Validate leap seconds, split JD, ERFA frame transformations, geodetic round trips and dimensional conversions. Document unsupported epochs and provider coverage.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
