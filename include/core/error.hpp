#pragma once

#include <stdexcept>
#include <string>

namespace astro::core {

/// Root of the astrodynamics exception hierarchy.
class AstroError : public std::runtime_error {
public:
    explicit AstroError(const std::string& msg) : std::runtime_error(msg) {}
};

/// Numerical computation failed to converge.
class ConvergenceError : public AstroError {
public:
    explicit ConvergenceError(const std::string& msg)
        : AstroError("Convergence error: " + msg) {}
};

/// Invalid or out-of-range physical value.
class DomainError : public AstroError {
public:
    explicit DomainError(const std::string& msg)
        : AstroError("Domain error: " + msg) {}
};

/// Reference frame mismatch.
class FrameError : public AstroError {
public:
    explicit FrameError(const std::string& msg)
        : AstroError("Frame error: " + msg) {}
};

/// I/O or file format problem.
class IOError : public AstroError {
public:
    explicit IOError(const std::string& msg)
        : AstroError("IO error: " + msg) {}
};

/// Feature not yet implemented.
class NotImplementedError : public AstroError {
public:
    explicit NotImplementedError(const std::string& msg)
        : AstroError("Not implemented: " + msg) {}
};

class EphemerisException : public AstroException
{
public:
    explicit NotImplementedError(const std::string& msg)
        : AstroError("Ephemeris error: " + msg) {}
};
} // namespace astro::core
