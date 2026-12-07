# ADR 0015: Language interoperability and Python bindings

Status: Proposed
Date: 2026-12-07

## Context
Astro will remain a native C++20 scientific framework. Python bindings are a future v2 objective, not a prerequisite for v1. Python should support mission configuration, propagation, observations, estimation, uncertainty analysis and notebook workflows without duplicating scientific algorithms.

## Decision
Keep the C++ core independent of Python. Add an optional bindings target in a separate bindings/python directory, disabled by default. Prefer pybind11 initially; evaluate nanobind if measured performance or packaging needs justify it. Use scikit-build-core and CMake for Python packaging, NumPy for arrays, pytest for tests, and SciPy interoperability where useful. PyPI wheels are a future distribution goal; package name and platform matrix remain open.

Design public service boundaries with bindable concrete types or runtime interfaces while retaining templates in numerical kernels. Bind only supported scalar/layout combinations initially. Keep dependency adapters explicit; do not require separate Python packages for all six underlying C++ libraries. Preserve type identity across bindings if those packages are later introduced.

## Ownership and numerical data
Define object lifetimes, context ownership and trajectory buffer validity explicitly. Use copies by default when ownership is uncertain; permit zero-copy NumPy views only with compatible dtype, layout, strides, alignment, mutability and guaranteed owner lifetime. Expose batched trajectory queries, covariance arrays and Monte Carlo results. Preserve epochs, frames, units and state layout metadata. Define Python unit conventions explicitly; do not silently discard physical units or time scales.

## Execution and extensibility
Release the GIL during long native computations when safe. Reacquire it for Python callbacks; define exception propagation, callback lifetime and thread-safety contracts. Do not invoke Python callbacks from arbitrary native worker threads without an explicit policy. Native models remain the performance default. Translate configuration exceptions and numerical result statuses consistently; retain partial results and diagnostics.

## Alternatives and trade-offs
A Python-first core would compromise native independence. A C ABI or ctypes layer would require substantial manual wrapping of rich C++ objects. SWIG and nanobind remain alternatives; pybind11 is a provisional preference, not a frozen dependency. Zero-copy and callbacks introduce lifetime and concurrency risks.

## Consequences and validation
Before v1 API freeze, build a small optional proof of concept covering State, SimulationContext, propagation, trajectory arrays, covariance and one custom callback. Check ownership after garbage collection, array layout and mutability, exceptions, GIL behavior and native/Python numerical parity. No production bindings or Python dependency are required for v1. For v2, add wheel builds, clean-environment installation tests, Python API documentation, notebooks and supported-version policy. Verify redistribution licenses for bundled native dependencies.

## Related decisions
ADR 0001–0014, especially State, Context, Units, Propagation, Trajectory, Mission, Uncertainty, Polymorphism and Errors.
[Architecture](../../ARCHITECTURE.md) · [Roadmap](../../ROADMAP.md)
