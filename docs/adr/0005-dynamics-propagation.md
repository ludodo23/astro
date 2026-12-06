# ADR 0005: Dynamics force models and propagation

Status: Proposed
Date: 2026-12-06

## Context
Analytical and numerical methods need a shared physical contract without requiring identical internals.

## Decision
Dynamics evaluates state derivatives and optional Jacobians; ForceModel evaluates acceleration and optional partials in declared coordinates. Compose forces without double counting. Numerical Propagator adapts dynamics to ODE; analytical propagators bypass ODE. PropagationRequest specifies initial state, horizon and events; result contains status, reached epoch, trajectory and diagnostics.

## Alternatives and trade-offs
Putting forces inside integrators couples algorithms; requiring all propagators to expose RHS excludes SGP4.

## Consequences and validation
Validate two-body Kepler vs Cowell, differential third-body gravity, drag relative velocity, backward propagation and failure status.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
