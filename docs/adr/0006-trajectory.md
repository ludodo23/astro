# ADR 0006: Trajectory representation

Status: Proposed
Date: 2026-12-06

## Context
Trajectories may be analytical, dense numerical, sampled or ephemeris-backed.

## Decision
Expose immutable state queries with validity interval, frame and epoch; define left/right limits at discontinuities. Sampled Cartesian trajectories use consistent Hermite position/velocity interpolation, quintic with acceleration. No silent extrapolation. Keep dense output optional and avoid interpolation across impulses.

## Alternatives and trade-offs
Independent position/velocity interpolation violates kinematics; storing every integration step can waste memory.

## Consequences and validation
Test exact knots, derivative consistency, short intervals, out-of-range queries and discontinuities.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
