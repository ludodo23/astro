# ADR 0007: Mission phases and transitions

Status: Proposed
Date: 2026-12-06

## Context
Missions combine different dynamics, propagators, vehicles and events.

## Decision
Separate Mission definition, Scenario inputs, MissionExecutor runtime and MissionResult. Phase declares participants, propagator, dynamics, frame, termination and uncertainty policy. Transition maps state/layout and configuration, including impulses; continuous thrust is a phase. Start sequential single-vehicle, then explicit graph with synchronization and coupled dynamics. Define deterministic simultaneous event ordering and loop limits.

## Alternatives and trade-offs
A single propagator cannot express discontinuous configurations; unrestricted graph execution initially adds complexity.

## Consequences and validation
Validate LEO-transfer-GEO scenario, failed phase, terminal event, frame change, mass change and reproducible replay.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
