# ADR 0013: Polymorphism performance and extensibility

Status: Proposed
Date: 2026-12-06

## Context
Runtime mission composition must coexist with efficient numerical kernels.

## Decision
Use value types and templates/concepts for hot numerical kernels; runtime interfaces or type erasure at configurable service boundaries. Prefer explicit ownership, immutable definitions and reusable per-run workspaces. Avoid virtual dispatch per scalar operation; benchmark before optimizing. Do not promise stable ABI before v1.

## Alternatives and trade-offs
All templates increase compile times and hinder runtime selection; all virtual interfaces can impede optimization.

## Consequences and validation
Benchmark RHS, allocations, interpolation and batch evaluation; test custom force/propagator integration and ownership.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
