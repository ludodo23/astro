# ADR 0003: Simulation context and resource ownership

Status: Proposed
Date: 2026-12-06

## Context
Ephemerides, EOP and frame registries must remain valid across simulations.

## Decision
Use explicit context passed to services; share immutable provider data via owned handles where needed, keep mutable caches and runtime state per execution. Stable typed identifiers resolve bodies and frames within a context. No global mutable singleton. Define provider validity, thread safety and lifetime contracts.

## Alternatives and trade-offs
Global registries simplify calls but impair reproducibility; copying all datasets is expensive.

## Consequences and validation
Test independent contexts, move/lifetime safety, missing resources and concurrent runs. Audit CALCEPH handle concurrency before sharing.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
