#include "astro/core/ephemeris.hpp"

#include <sstream>
#include <utility>

namespace astro
{

//=============================================================================
// AstroException
//=============================================================================

AstroException::AstroException(
    const std::string& msg
)
    : std::runtime_error(msg)
{
}

//=============================================================================
// EphemerisException
//=============================================================================

EphemerisException::EphemerisException(
    const std::string& msg
)
    : AstroException(msg)
{
}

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

    for (const auto& k : kernels)
    {
        filenames.push_back(k.c_str());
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

    m_loadedKernels = kernels;

    updateUnits();
}

bool Ephemeris::isLoaded() const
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
Ephemeris::getDistanceUnit() const
{
    return m_distanceUnit;
}

Ephemeris::TimeUnit
Ephemeris::getTimeUnit() const
{
    return m_timeUnit;
}

const std::vector<std::string>&
Ephemeris::loadedKernels() const
{
    return m_loadedKernels;
}

Eigen::Vector3d Ephemeris::getPosition(
    double jd0,
    double jd1,
    int target,
    int center
) const
{
    ensureLoaded();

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

    return Eigen::Vector3d(
        pv[0],
        pv[1],
        pv[2]
    );
}

Eigen::Quaterniond Ephemeris::getAttitude(
    double jd0,
    double jd1,
    int target
) const
{
    ensureLoaded();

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

    Eigen::Matrix3d R;

    R <<
        rotation[0], rotation[1], rotation[2],
        rotation[3], rotation[4], rotation[5],
        rotation[6], rotation[7], rotation[8];

    Eigen::Quaterniond q(R);

    q.normalize();

    return q;
}

//=============================================================================
// Private
//=============================================================================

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

    m_positionUnitFlag =
        other.m_positionUnitFlag;

    m_orientationUnitFlag =
        other.m_orientationUnitFlag;
}

} // namespace astro