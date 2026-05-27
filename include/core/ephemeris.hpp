#pragma once

#include <calceph.h>

#include <Eigen/Core>
#include <Eigen/Geometry>

#include <stdexcept>
#include <string>
#include <vector>

namespace astro::ephemeris
{

class AstroException : public std::runtime_error
{
public:
    explicit AstroException(const std::string& msg);
};

class EphemerisException : public AstroException
{
public:
    explicit EphemerisException(const std::string& msg);
};

class Ephemeris
{
public:

    enum class DistanceUnit
    {
        Meter,
        Kilometer,
        AU
    };

    enum class TimeUnit
    {
        Second,
        Day
    };

public:

    Ephemeris();

    explicit Ephemeris(
        const std::vector<std::string>& kernels
    );

    ~Ephemeris();

    Ephemeris(const Ephemeris&) = delete;
    Ephemeris& operator=(const Ephemeris&) = delete;

    Ephemeris(Ephemeris&& other) noexcept;
    Ephemeris& operator=(Ephemeris&& other) noexcept;

public:

    void loadKernels(
        const std::vector<std::string>& kernels
    );

    bool isLoaded() const;

    void setDistanceUnit(DistanceUnit unit);
    void setTimeUnit(TimeUnit unit);

    DistanceUnit getDistanceUnit() const;
    TimeUnit getTimeUnit() const;

    const std::vector<std::string>&
    loadedKernels() const;

public:

    Eigen::Vector3d getPosition(
        double jd0,
        double jd1,
        int target,
        int center = 1
    ) const;

    Eigen::Quaterniond getAttitude(
        double jd0,
        double jd1,
        int target
    ) const;

private:

    void ensureLoaded() const;

    void updateUnits();

    [[noreturn]]
    void throwComputationError(
        const std::string& msg,
        int target,
        int center
    ) const;

    void close();

    void moveFrom(Ephemeris&& other);

private:

    t_calcephbin* m_calceph = nullptr;

    std::vector<std::string> m_loadedKernels;

    DistanceUnit m_distanceUnit =
        DistanceUnit::Kilometer;

    TimeUnit m_timeUnit =
        TimeUnit::Second;

    int m_positionUnitFlag = 0;
    int m_orientationUnitFlag = 0;
};

}} // namespace astro