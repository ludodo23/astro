#include "astro/core/ephemeris.hpp"

#include <sstream>
#include <utility>

namespace astro::core
{

//=============================================================================
// Constructors / Destructor
//=============================================================================

Ephemeris::Ephemeris() = default;


Ephemeris::Ephemeris(
    const std::vector<std::string>& kernels
)
{
    loadKernels(kernels);
}


Ephemeris::~Ephemeris()
{
    close();
}


Ephemeris::Ephemeris(
    Ephemeris&& other
) noexcept
{
    moveFrom(std::move(other));
}


Ephemeris&
Ephemeris::operator=(
    Ephemeris&& other
) noexcept
{
    if (this != &other)
    {
        close();
        moveFrom(std::move(other));
    }

    return *this;
}


//=============================================================================
// Public API
//=============================================================================

void Ephemeris::loadKernels(
    const std::vector<std::string>& kernels
)
{
    close();

    if (kernels.empty())
    {
        throw EphemerisException(
            "Kernel list is empty."
        );
    }

    std::vector<const char*> filenames;
    filenames.reserve(kernels.size());

    for (const auto& kernel : kernels)
    {
        filenames.push_back(kernel.c_str());
    }

    m_calceph = calceph_open_array(
        static_cast<int>(filenames.size()),
        filenames.data()
    );

    if (m_calceph == nullptr)
    {
        throw EphemerisException(
            "Failed to open CALCEPH kernels."
        );
    }

    if (calceph_prefetch(m_calceph) == 0)
    {
        close();

        throw EphemerisException(
            "CALCEPH prefetch failed."
        );
    }

    // CALCEPH returns:
    //   1 -> TDB
    //   2 -> TCB
    const int timescale =
        calceph_gettimescale(m_calceph);

    switch (timescale)
    {
        case 1:
            m_timeScale = TimeScale::TDB;
            break;

        case 2:
            m_timeScale = TimeScale::TCB;
            break;

        default:
            close();

            throw EphemerisException(
                "Unable to determine CALCEPH time scale."
            );
    }

    m_loadedKernels = kernels;

    updateUnits();
}


bool Ephemeris::isLoaded() const noexcept
{
    return m_calceph != nullptr;
}


void Ephemeris::setDistanceUnit(
    DistanceUnit unit
)
{
    m_distanceUnit = unit;
    updateUnits();
}


void Ephemeris::setTimeUnit(
    TimeUnit unit
)
{
    m_timeUnit = unit;
    updateUnits();
}


Ephemeris::DistanceUnit
Ephemeris::getDistanceUnit() const noexcept
{
    return m_distanceUnit;
}


Ephemeris::TimeUnit
Ephemeris::getTimeUnit() const noexcept
{
    return m_timeUnit;
}


Ephemeris::TimeScale
Ephemeris::getTimeScale() const noexcept
{
    return m_timeScale;
}


const std::vector<std::string>&
Ephemeris::loadedKernels() const noexcept
{
    return m_loadedKernels;
}


//=============================================================================
// Ephemeris queries
//=============================================================================

Vector3 Ephemeris::getPosition(
    const ts::TimePoint& time,
    int target,
    int center
) const
{
    ensureLoaded();

    const auto mjd = toMjd(time);

    const double jd0 = mjd.jd1;
    const double jd1 = mjd.jd2;

    double pv[6] = {0.0};

    const int res = calceph_compute_unit(
        m_calceph,
        jd0,
        jd1,
        target,
        center,
        m_positionUnitFlag,
        pv
    );

    if (res == 0)
    {
        throwComputationError(
            "Position computation failed",
            target,
            center
        );
    }

    return Vector3(
        pv[0],
        pv[1],
        pv[2]
    );
}


Quaternion Ephemeris::getAttitude(
    const ts::TimePoint& time,
    int target
) const
{
    ensureLoaded();

    const auto mjd = toMjd(time);

    const double jd0 = mjd.jd1;
    const double jd1 = mjd.jd2;

    double rotation[9] = {0.0};

    const int res = calceph_orient_unit(
        m_calceph,
        jd0,
        jd1,
        target,
        m_orientationUnitFlag,
        rotation
    );

    if (res == 0)
    {
        std::ostringstream oss;

        oss << "Attitude computation failed "
            << "(target=" << target << ")";

        throw EphemerisException(oss.str());
    }

    Matrix3 R;

    R <<
        rotation[0], rotation[1], rotation[2],
        rotation[3], rotation[4], rotation[5],
        rotation[6], rotation[7], rotation[8];

    Quaternion q(R);

    q.normalize();

    return q;
}


//=============================================================================
// Private
//=============================================================================

ts::ModifiedJulianDate
Ephemeris::toMjd(
    const ts::TimePoint& time
) const noexcept
{
    switch (m_timeScale)
    {
        case TimeScale::TDB:
            return time.mjd_tdb();

        case TimeScale::TCB:
            return time.mjd_tcb();
    }

    // m_timeScale can only contain TDB or TCB.
    return time.mjd_tdb();
}


void Ephemeris::ensureLoaded() const
{
    if (m_calceph == nullptr)
    {
        throw EphemerisException(
            "No kernels loaded."
        );
    }
}


void Ephemeris::updateUnits()
{
    m_positionUnitFlag = 0;

    switch (m_distanceUnit)
    {
        case DistanceUnit::Meter:
            m_positionUnitFlag |= CALCEPH_UNIT_M;
            break;

        case DistanceUnit::Kilometer:
            m_positionUnitFlag |= CALCEPH_UNIT_KM;
            break;

        case DistanceUnit::AU:
            m_positionUnitFlag |= CALCEPH_UNIT_AU;
            break;
    }

    switch (m_timeUnit)
    {
        case TimeUnit::Second:
            m_positionUnitFlag |= CALCEPH_UNIT_SEC;
            break;

        case TimeUnit::Day:
            m_positionUnitFlag |= CALCEPH_UNIT_DAY;
            break;
    }

    m_orientationUnitFlag = m_positionUnitFlag;
}


[[noreturn]]
void Ephemeris::throwComputationError(
    const std::string& msg,
    int target,
    int center
) const
{
    std::ostringstream oss;

    oss << msg
        << " (target=" << target
        << ", center=" << center
        << ")";

    throw EphemerisException(oss.str());
}


void Ephemeris::close()
{
    if (m_calceph != nullptr)
    {
        calceph_close(m_calceph);
        m_calceph = nullptr;
    }

    m_loadedKernels.clear();

    m_timeScale = TimeScale::TDB;
}


void Ephemeris::moveFrom(
    Ephemeris&& other
)
{
    m_calceph = other.m_calceph;
    other.m_calceph = nullptr;

    m_loadedKernels =
        std::move(other.m_loadedKernels);

    m_distanceUnit =
        other.m_distanceUnit;

    m_timeUnit =
        other.m_timeUnit;

    m_timeScale =
        other.m_timeScale;

    m_positionUnitFlag =
        other.m_positionUnitFlag;

    m_orientationUnitFlag =
        other.m_orientationUnitFlag;
}

} // namespace astro::core