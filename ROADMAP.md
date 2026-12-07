# Scientific roadmap

Versions are indicative, not dates or release commitments. Existing milestones and issues are preserved until migration. Each release requires documented conventions, regression tests and independent scientific validation.

| Version | Milestone | Acceptance gate |
|---|---|---|
| v0.1.0 | Foundations and build | Compiled Conan package; public headers compile; context and state contracts |
| v0.2.0 | Geodesy and astronomical frames | ERFA/SOFA and geodetic round trips |
| v0.3.0 | Bodies spacecraft and environment | Validated gravity, drag, radiation and ephemerides |
| v0.4.0 | Propagation and trajectories | Kepler vs Cowell convergence; consistent Hermite states |
| v0.5.0 | Events and celestial phenomena | Validated roots, eclipses and interval algebra |
| v0.6.0 | Missions and phases | Reproducible multi-phase mission with transitions |
| v0.7.0 | Observations and sensors | Synthetic optical and range measurements |
| v0.8.0 | Uncertainty and sensitivities | STM vs finite differences; covariance vs Monte Carlo |
| v0.9.0 | Initial orbit determination | Gibbs/Gauss reference cases and candidate diagnostics |
| v0.10.0 | Estimation and filtering | Recover synthetic orbit and covariance |
| v0.11.0 | Maneuvers and relative motion | Transfer and rendezvous reference cases |
| v0.12.0 | Semi-analytical propagation | SGP4 official reference cases |
| v0.13.0 | Coverage and constellations | Access and revisit validation |
| v0.14.0 | Conjunctions and surveillance | Closest approach and collision probability benchmarks |
| v0.15.0 | Interplanetary missions | Lambert, flyby and CR3BP reference cases |
| v0.16.0 | Mission optimisation | Constrained multi-phase targeting benchmarks |
| v1.0.0 | Validation and API stability | Independent validation, docs, package and stable API |

Priority P0: build, interfaces, CALCEPH and foundational correctness. P1: first validated numerical mission, observations and uncertainty foundations. P2: estimation and advanced mission services. P3: long-term extensions. Dependencies may change the ordering; develop independent modules in parallel.

See ARCHITECTURE.md for scientific scope, module contracts and references.

## Beyond v1: Python interoperability
| Horizon | Objective | Acceptance gate |
|---|---|---|
| Before v1 API freeze | Optional binding feasibility prototype | State/context ownership, propagation, NumPy trajectory/covariance and callback tests |
| v1.x | Stable native C++ API | No mandatory Python dependency; documented bindable service contracts |
| v2.0.0 (indicative) | Optional Python bindings | Native/Python numerical parity, lifetime and GIL tests, installable wheels and documented API |
| v2.x | Python scientific ecosystem | Mission and estimation notebooks, batched analysis, SciPy interoperability and packaging improvements |

The existing scientific milestones remain unchanged. Python delivery is not a v1 release requirement; the feasibility prototype is an architecture validation activity. See [ADR 0015](docs/adr/0015-python-bindings.md).
