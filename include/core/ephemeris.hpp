#pragma once

#include <calceph.h>
#include <time_scales.hpp>

#include "astro/core/error.hpp"
#include "astro/core/types.hpp"

#include <string>
#include <vector>

namespace astro::core
{

class Ephemeris
{
public:

    enum class TimeScale {
        TDB,
        TCB
    };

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

    Vector3 getPosition(
        const ts::TimePoint & t,
        int target,
        int center = 1
    ) const;

    Quaternion getAttitude(
        const ts::TimePoint & t,
        int target
    ) const;

TimeScale timeScale() const noexcept {
    return m_timeScale;
}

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
ts::ModifiedJulianDate to_mjd(
    const ts::TimePoint& time
) const noexcept
{
    switch (m_timeScale) {
    case TimeScale::TDB:
        return time.mjd_tdb();

    case TimeScale::TCB:
        return time.mjd_tcb();
    }

    return time.mjd_tdb();
}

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

}} // namespace astro::core