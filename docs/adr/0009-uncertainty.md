# ADR 0009: Uncertainty and sensitivities

Status: Proposed
Date: 2026-12-06

## Context
Uncertainty must work without observations and across mission transitions.

## Decision
Start with STM dPhi/dt=A Phi, parameter sensitivities and integrated process noise Qd; P=Phi P0 Phi^T+Qd. Covariance includes epoch, layout, frame and units. Transform via Jacobians; fixed-time reset uses GPG^T+Q under independent noise; state-triggered reset includes event-time sensitivity/saltation when applicable. Preserve cross-correlations. Add Monte Carlo and sigma points later; higher-order methods optional.

## Alternatives and trade-offs
Embedding covariance in every state penalizes deterministic propagation; Monte Carlo alone is costly.

## Consequences and validation
Compare STM with finite differences, covariance with Monte Carlo, check PSD and transition Jacobians. Document linearization limits.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
