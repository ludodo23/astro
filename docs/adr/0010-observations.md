# ADR 0010: Observers sensors and measurement models

Status: Proposed
Date: 2026-12-06

## Context
Real and simulated observations must use the same physical measurement definitions.

## Decision
Separate Observer, Sensor, MeasurementModel and Observation. Records contain participants, time-tag convention, value, units, covariance and metadata. Models predict measurements and optional Jacobians; corrections include light time, clocks, atmosphere and relativity. Support optical, range, Doppler, laser, GNSS and inter-satellite links incrementally.

## Alternatives and trade-offs
A single observation class combining instrument, geometry and data makes estimation difficult.

## Consequences and validation
Validate synthetic angles/range, light-time iteration, angular wrapping, covariance dimensions and Jacobians.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
