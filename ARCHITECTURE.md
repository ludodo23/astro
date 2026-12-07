# Astro architecture

## Vision and scope
Astro is a general-purpose C++20 astrodynamics, mission design and navigation framework inspired by Vallado's Fundamentals of Astrodynamics and Applications (5th edition). The current code is partial; this is the agreed target direction, not a claim of implemented functionality. Earth, lunar and interplanetary missions are in scope.

## Principles
Separate scientific services from mission orchestration; make epochs, frames, units and conventions explicit. Separate immutable definitions from runtime state. Avoid mutable global singletons. Report failures explicitly. Support reproducible simulations and independent concurrent contexts.

Astro is a compiled CeCILL-C library with include/astro public headers, Conan 2, CMake >=3.20, Eigen, mp-units where appropriate and Catch2 3.4.0. Times owns time scales, Frames generic transformations, Orbit orbital mathematics, Interpolation numerical interpolation, ODE integration and Optimisation generic solvers. Astro integrates these libraries without duplicating them. ODE and Optimisation remain independent.

## Scientific reference map
The following thematic mapping is inspired by Vallado, not a verified chapter-by-chapter transcription:
| Domain | Scope |
|---|---|
| Equations of motion | Two-body, N-body, CR3BP, invariants, barycentric dynamics |
| Kepler | Anomalies, universal variables, Stumpff, f/g, conics |
| Time and coordinates | IAU/IERS, EOP, GCRS/ITRS, TEME, ENU/SEZ, RTN/TNW, geodesy |
| Observations | Optical angles, range, range rate, Doppler, laser, GNSS, inter-satellite links |
| Celestial phenomena | Rise/set, twilight, phases, eclipses, occultations, conjunctions, opposition, elongation |
| Maneuvers | Hohmann, bi-elliptic, plane change, rendezvous, continuous thrust |
| Initial orbit determination | Gibbs, Herrick-Gibbs, Gauss, Laplace, double-r, Gooding; reusable Lambert solver |
| Perturbations | Gravity, harmonics, third body, drag, radiation, tides, relativity, thrust |
| Propagation | Kepler, Cowell, Encke, Gauss/Lagrange, SGP4 including deep-space, semi-analytical |
| Estimation | Differential correction, batch least squares, EKF, UKF, SRIF, smoothing |
| Mission analysis | Station keeping, coverage, revisit, constellations, collision probability |
| Interplanetary | Patched conics, B-plane, flybys, launch windows, libration orbits |

Advanced uncertainty methods and mission orchestration extend the textbook scope.

## Module boundaries
Foundations: core, time, frames, bodies, ephemeris, geodesy.
Physical objects: spacecraft, state, environment, attitude, propulsion.
Services: dynamics, propagation, trajectory, maneuver, events, sensitivity.
Analysis: phenomena, observation, measurement, uncertainty, iod, estimation, coverage, constellation, conjunction.
Orchestration: mission, targeting, mission design.
Lower layers never depend on Mission. Namespace names remain provisional.

## Core contracts
Spacecraft describes vehicle properties (geometry, inertia, propulsion, sensors); State describes instantaneous values. State carries epoch, frame and orbital representation, with optional attitude, angular velocity, mass and additional variables. Separate physical state from ODE vectors via a StateLayout adapter. Distinguish mean and osculating elements. Covariance has explicit coordinates, ordering, units and epoch; attitude errors use local tangent coordinates.
SimulationContext provides ephemeris, body/frame registries, time/EOP providers and environment with explicit lifetimes.

Dynamics defines derivatives and optional Jacobians. ForceModel provides physically consistent acceleration; Environment supplies physical resources. Propagator evolves an initial state with termination conditions; analytical propagators need no ODE. PropagationResult contains status, reached epoch, trajectory, events and diagnostics. Trajectory provides state queries with validity intervals and discontinuity semantics. Use Hermite position/velocity interpolation, quintic with acceleration, relative time and strict domain handling. Support backward propagation and dense output.

## Mission and phases
Mission is a reusable definition; Scenario supplies initial states and parameters; MissionExecutor owns runtime state and produces MissionResult.
MissionPhase specifies participants, dynamics, propagator, frame, vehicle configuration, termination condition, uncertainty policy and constraints. MissionTransition maps the final state to the next phase, including impulsive maneuvers, frame/central-body changes, mass and configuration. Continuous thrust is a phase.
Start with sequential single-vehicle phases; extend to multi-vehicle phase graphs, synchronization, branching and coupled dynamics. Define simultaneous-event ordering and failure policies. MissionResult contains phase results, trajectories, events, observations and diagnostics. Reuse definitions for Monte Carlo and targeting.
Example: LEO parking phase -> injection impulse -> transfer phase -> circularization impulse -> GEO operations phase.

## Events and phenomena
Event is a dated occurrence; Phenomenon is a condition or interval. Detectors locate roots, extrema and boundaries on trajectories or ephemerides. Support direction, terminal events, simultaneous roots, grazing and clipping. IntervalSet supports union, intersection and complement within a horizon. Example: satellite visible AND sunlit AND station dark. Generic numerical detection belongs to ODE; physical predicates belong to Astro.

## Observation and estimation
Observer is a station, spacecraft or other entity; Sensor describes instrument properties. MeasurementModel predicts observables; corrections cover light time, aberration, media, clocks and relativity. Observation stores epoch, participants, type, value, covariance and metadata. Support simulated and real observations, consistent time tags and Jacobians.
IOD returns candidate solutions and diagnostics. EstimationProblem combines observations, dynamics, parameters, priors and weights. Batch estimation uses Optimisation; sequential filters and smoothers belong to Astro initially. Support multi-arc estimation, biases, physical parameters, rank/observability diagnostics and robust residuals.

## Uncertainty
Independent of observations. First implement variational equations dPhi/dt=A Phi, covariance P=Phi P0 Phi^T+Qd, parameter sensitivities and covariance frame/element transforms. Qd is integrated process noise. Extend to Monte Carlo, sigma points, higher-order tensors, polynomial chaos and Gaussian mixtures. At fixed-time transitions x+=g(x-,u,t), propagate covariance G P G^T+Q under independent noise assumptions; state-triggered transitions require event-time sensitivity (saltation where applicable). Preserve cross-correlations for coupled vehicles. Validate symmetry, positive semidefiniteness and agreement with finite differences/Monte Carlo.

## Current static audit
Reproduce and fix before expanding: CMake INTERFACE target with cpp sources; public header layout and namespace/type mismatches; inconsistent ForceModel signatures; CALCEPH JD versus MJD input and orientation angles versus rotation matrix; registry lifetimes/move semantics; sampled trajectory kinematic inconsistency; atmospheric relative velocity missing body translation in general frames; direct versus differential third-body gravity. Define inertial/non-inertial conventions and avoid double counting fictitious accelerations. These findings are pending compilation and reference tests.

## Validation
Record edition, section, equations, assumptions, units and tolerances for every algorithm. Use analytical cases, convergence studies, invariants, round trips, finite differences and independent references. Compare time/frames against ERFA/SOFA, SGP4 against CelesTrak, ephemerides against CALCEPH/JPL, propagation and estimation against independent tools and synthetic truth. Test failure and singular cases. Verify licenses before importing external code/data.
References: Vallado (5th ed.); Montenbruck & Gill, Satellite Orbits; Tapley, Schutz & Born, Statistical Orbit Determination; Curtis, Orbital Mechanics for Engineering Students.
- https://github.com/CelesTrak/fundamentals-of-astrodynamics
- https://celestrak.org/software/vallado-sw.php
- https://microcosmpress.com/vallado/
Orekit, Tudat, GMAT, SPICE and STK provide functional comparisons.

## Open decisions
State composition/type erasure, context ownership, phase graph execution, units boundary, covariance representation, event discontinuities and ABI require detailed architecture decision records. See ROADMAP.md for indicative milestones.

## Future Python interoperability (v2)
Python is a planned optional interface, not a dependency of the native C++ core. A separate bindings/python adapter will expose concrete public service contracts using pybind11 as the provisional choice, with NumPy arrays and scikit-build-core packaging. Python will orchestrate missions and scientific analysis while C++ retains numerical kernels. Preserve explicit epochs, frames, units, state layouts, covariance metadata and resource ownership across the boundary. Support batched queries, safe array views, explicit error translation and carefully controlled Python callbacks/GIL handling. Keep native builds and Conan packaging independent of Python. Prototype representative bindings before v1 API freeze; production bindings, wheels and notebooks are v2 goals. See [ADR 0015](docs/adr/0015-python-bindings.md).
