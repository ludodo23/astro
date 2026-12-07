# ADR 0011: Orbit determination and estimation

Status: Proposed
Date: 2026-12-06

## Context
IOD, batch and sequential estimation share measurements but differ in algorithms.

## Decision
IOD returns candidate solutions and diagnostics (Gibbs, Herrick-Gibbs, Gauss, Laplace, double-r, Gooding). Lambert stays reusable in Orbit. EstimationProblem defines parameters, priors, observations and dynamics. Batch uses Optimisation with weighted residuals and rank diagnostics; sequential EKF/UKF/SRIF and RTS initially in Astro. Support biases, multi-arc and robust losses.

## Alternatives and trade-offs
Duplicating generic optimizers creates maintenance burden; forcing all estimation through batch API excludes filters.

## Consequences and validation
Recover synthetic truth, validate observability, residuals, covariance consistency and rank-deficient cases.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
