# ADR 0014: Numerical and physical error handling

Status: Proposed
Date: 2026-12-06

## Context
Invalid physical inputs and numerical nonconvergence must not masquerade as success.

## Decision
Validate configuration at boundaries; use exceptions for invalid construction/configuration and explicit result status for expected numerical failures. C++20 result type or equivalent, not mandatory std::expected (C++23). Include reached epoch, diagnostics and partial results when valid. Distinguish terminal event, target reached, nonconvergence, step underflow, invalid domain and unavailable data.

## Alternatives and trade-offs
Exceptions for every numerical rejection obscure control flow; silent NaNs or booleans lose diagnostics.

## Consequences and validation
Test impossible tolerances, missing ephemeris, invalid mass, nonfinite states and incomplete missions. Define error taxonomy before freezing API.

## References
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)

This proposal requires review before public interfaces are frozen.
