#pragma once

#include <calceph.h>
#include <time_scale.hpp>

#include <string>
#include <vector>

#include "astro/core/error.hpp"
#include "astro/core/types.hpp"

namespace astro::core
{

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

    enum class TimeScale
    {
        TDB,
        TCB
    };

    Ephemeris();

    explicit Ephemeris(
        const std::vector<std::string>& kernels
    );

    ~Ephemeris();

    Ephemeris(const Ephemeris&) = delete;
    Ephemeris& operator=(const Ephemeris&) = delete;

    Ephemeris(Ephemeris&& other) noexcept;
    Ephemeris& operator=(Ephemeris&& other) noexcept;

    void loadKernels(
        const std::vector<std::string>& kernels
    );

    bool isLoaded() const noexcept;

    void setDistanceUnit(
        DistanceUnit unit
    );

    void setTimeUnit(
        TimeUnit unit
    );

    DistanceUnit getDistanceUnit() const noexcept;

    TimeUnit getTimeUnit() const noexcept;

    TimeScale getTimeScale() const noexcept;

    const std::vector<std::string>&
    loadedKernels() const noexcept;

    Vector3 getPosition(
        const ts::TimePoint& time,
        int target,
        int center = 1
    ) const;

    Quaternion getAttitude(
        const ts::TimePoint& time,
        int target
    ) const;

private:
    ts::ModifiedJulianDate toMjd(
        const ts::TimePoint& time
    ) const noexcept;

    void ensureLoaded() const;

    void updateUnits();

    [[noreturn]]
    void throwComputationError(
        const std::string& msg,
        int target,
        int center
    ) const;

    void close();

    void moveFrom(
        Ephemeris&& other
    );

private:
    t_calcephbin* m_calceph = nullptr;

    std::vector<std::string> m_loadedKernels;

    DistanceUnit m_distanceUnit =
        DistanceUnit::Kilometer;

    TimeUnit m_timeUnit =
        TimeUnit::Second;

    TimeScale m_timeScale =
        TimeScale::TDB;

    int m_positionUnitFlag = 0;

    int m_orientationUnitFlag = 0;
};

} // namespace astro::core