# ADR 0012: Scientific validation and Vallado traceability

Status: Proposed
Date: 2026-12-06

## Context
Scientific correctness requires independent evidence, not merely successful compilation.

## Decision
Record edition, verified section/equation, conventions, assumptions, units, tolerances and provenance per algorithm. Use Vallado/CelesTrak examples, ERFA/SOFA, CALCEPH/JPL and independent analytical cases. Add convergence, invariants, singularity and failure tests. Verify licenses before importing code/data. Distinguish textbook coverage from Astro extensions.

## Alternatives and trade-offs
Copying reference implementations alone risks correlated errors and license issues.

## Consequences and validation
Maintain traceability matrix, CI with Catch2 and Conan consumer tests; no accuracy claims without measured evidence.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
