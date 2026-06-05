// include/astro/trajectory/trajectory.hpp

#pragma once

#include <vector>

#include "astro/core/vector3.hpp"
#include "astro/core/vector6.hpp"

#include "time_scales.hpp"

#include "orbital_elements.hpp"

#include "orbital_trajectory.hpp"

namespace astro::trajectory {

class Trajectory {
public:

    virtual ~Trajectory() = default;

    virtual astro::core::Vector3 position(
        const ts::TimePoint& t
    ) const = 0;

    virtual astro::core::Vector3 velocity(
        const ts::TimePoint& t
    ) const = 0;

    virtual ts::TimePoint start() const = 0;

    virtual ts::TimePoint end() const = 0;

    virtual int frame_id() const = 0;

    virtual std::vector<ts::TimePoint> sample_times() const = 0;

    astro::core::Vector6 state(
        const ts::TimePoint& t
    ) const
    {
        return {
            position(t),
            velocity(t)
        };
    }

    template<typename Elements>
    Elements elements(
        const ts::TimePoint& t,
        double mu
    ) const
    {
        return convert<Elements>(
            state(t),
            mu
        );
    }

    template<typename Elements>
    OrbitalTrajectory<Elements>
    to_orbital(double mu) const
    {
        return to_orbital<Elements>(
            sample_times(),
            mu
        );
    }

    template<typename Elements>
    OrbitalTrajectory<Elements>
    to_orbital(
        const std::vector<ts::TimePoint>& times,
        double mu
    ) const
    {
        std::vector<Elements> elems;

        elems.reserve(times.size());

        for (const auto& t : times) {
            elems.push_back(
                elements<Elements>(
                    t,
                    mu
                )
            );
        }

        return OrbitalTrajectory<Elements>(
            times,
            std::move(elems)
        );
    }

private:

    template<typename Elements>
    static Elements convert(
        const astro::core::Vector6& state,
        double mu
    )
    {
        if constexpr (
            std::is_same_v<
                Elements,
                orbit::COE<double>>
        ) {
            return orbit::cart_to_coe(
                state,
                mu
            );
        }

        else if constexpr (
            std::is_same_v<
                Elements,
                orbit::MEE<double>>
        ) {
            return orbit::cart_to_mee(
                state,
                mu
            );
        }

        else if constexpr (
            std::is_same_v<
                Elements,
                orbit::Equinoctial<double>>
        ) {
            return orbit::cart_to_equinoctial(
                state,
                mu
            );
        }

        else if constexpr (
            std::is_same_v<
                Elements,
                orbit::NSK<double>>
        ) {
            return orbit::cart_to_nsk(
                state,
                mu
            );
        }

        else if constexpr (
            std::is_same_v<
                Elements,
                orbit::Delaunay<double>>
        ) {
            return orbit::cart_to_delaunay(
                state,
                mu
            );
        }

        else if constexpr (
            std::is_same_v<
                Elements,
                orbit::Poincare<double>>
        ) {
            return orbit::cart_to_poincare(
                state,
                mu
            );
        }

        else {
            static_assert(
                sizeof(Elements) == 0,
                "Unsupported orbital element type."
            );
        }
    }
};

} // namespace astro::trajectory