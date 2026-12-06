# ADR 0001: Modularity and dependency direction

Status: Proposed
Date: 2026-12-06

## Context
Astro must integrate six independent numerical libraries without making mission orchestration mandatory.

## Decision
Use one compiled Astro package initially with internal module boundaries. Times owns time scales; Frames generic kinematics; Orbit conic mathematics; Interpolation interpolation; ODE numerical integration; Optimisation generic solvers. Astro owns physical models, astronomical frame strategies, estimation and missions. Lower layers never depend on mission. Keep external adapters isolated.

## Alternatives and trade-offs
Separate packages for every module increase packaging complexity; a monolith without boundaries increases coupling.

## Consequences and validation
Check dependency graph and standalone public headers; demonstrate independent observation and propagation clients. Revisit package splitting only when justified.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
