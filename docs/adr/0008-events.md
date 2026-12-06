# ADR 0008: Events phenomena and interval algebra

Status: Proposed
Date: 2026-12-06

## Context
Physical phenomena may be instantaneous or persist over intervals.

## Decision
Event is dated occurrence; Phenomenon is a condition/interval. Physical detectors expose continuous switching functions or explicit discontinuities; numerical root localization uses ODE or standalone search for ephemerides. Support direction, terminal events, extrema, grazing and simultaneous roots. IntervalSet defines endpoint inclusion, horizon, union/intersection/complement.

## Alternatives and trade-offs
Sampling alone can miss short windows; embedding all detectors in ODE prevents ephemeris analysis.

## Consequences and validation
Test eclipse, visibility, rise/set, tangencies, interval algebra and event ordering. Document detection guarantees and sampling limits.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
