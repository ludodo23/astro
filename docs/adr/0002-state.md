# ADR 0002: State composition and numerical layout

Status: Proposed
Date: 2026-12-06

## Context
Orbital, attitude, mass and auxiliary states have different dimensions and physical constraints.

## Decision
Use typed physical components with explicit epoch/frame and optional components; define a validated StateLayout mapping to Eigen numerical vectors. Keep covariance separate and tied to layout. Represent attitude with normalized quaternion and local three-dimensional error coordinates; distinguish mean/osculating elements. Layout is fixed within a propagation arc; transitions may change it explicitly.

## Alternatives and trade-offs
A universal VectorXd loses semantics; a mandatory giant state wastes storage; fully templated heterogeneous state complicates runtime mission composition.

## Consequences and validation
Test pack/unpack, units, quaternion normalization, absent components, layout changes and covariance ordering. Decide concrete ownership and ABI after prototype.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
