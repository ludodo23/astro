#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

#include <time_scale.hpp>

#include "frames.hpp"

#include "astro/core/body_registry.hpp"
#include "astro/core/ephemeris.hpp"
#include "astro/core/error.hpp"
#include "astro/core/types.hpp"

#include "astro/frames/ephemeris_strategies.hpp"

namespace astro::core
{

class FrameRegistry
{
public:
    inline static constexpr std::string_view ICRF = "ICRF";
    inline static constexpr std::string_view GCRF = "GCRF";

    inline static constexpr std::string_view IAU_SUN = "IAU_SUN";
    inline static constexpr std::string_view IAU_MERCURY = "IAU_MERCURY";
    inline static constexpr std::string_view IAU_VENUS = "IAU_VENUS";
    inline static constexpr std::string_view IAU_EARTH = "IAU_EARTH";
    inline static constexpr std::string_view IAU_MOON = "IAU_MOON";
    inline static constexpr std::string_view IAU_MARS = "IAU_MARS";
    inline static constexpr std::string_view IAU_JUPITER = "IAU_JUPITER";
    inline static constexpr std::string_view IAU_SATURN = "IAU_SATURN";
    inline static constexpr std::string_view IAU_URANUS = "IAU_URANUS";
    inline static constexpr std::string_view IAU_NEPTUNE = "IAU_NEPTUNE";

    FrameRegistry(
        BodyRegistry& bodies,
        Ephemeris& ephemeris,
        const Body& root_body,
        const ts::TimePoint& epoch
    );

    ~FrameRegistry();

    FrameRegistry(const FrameRegistry&) = delete;
    FrameRegistry& operator=(const FrameRegistry&) = delete;

    FrameRegistry(FrameRegistry&& other) noexcept;
    FrameRegistry& operator=(FrameRegistry&& other) noexcept;

    /**
     * Add a generic frame below an existing frame.
     *
     * The frame is not associated with a celestial body.
     */
    template<typename Rotation, typename Translation>
    void add_frame(
        std::string_view name,
        std::string_view parent,
        Rotation rotation,
        Translation translation
    );

    /**
     * Add the canonical frame associated with a body.
     *
     * The parent must itself be a body frame.
     *
     * The resulting frame uses the ephemeris position and attitude
     * of the body with respect to its parent body.
     */
    void add_body_frame(
        const Body& body,
        std::string_view parent
    );

    /**
     * Update all frame transformations at the specified absolute time.
     */
    void update(
        const ts::TimePoint& time
    );

    /**
     * Epoch used as numerical origin for FrameGraph time.
     */
    const ts::TimePoint& epoch() const noexcept;

    /**
     * Check whether a named frame exists.
     */
    bool contains(
        std::string_view name
    ) const noexcept;

    /**
     * Get the internal FrameGraph ID associated with a public name.
     */
    int id(
        std::string_view name
    ) const;

    /**
     * Get the public name associated with an internal FrameGraph ID.
     */
    std::string_view name(
        int id
    ) const;

    /**
     * ID of the root frame.
     */
    int root_id() const noexcept;

    /**
     * Public name of the root frame.
     */
    std::string_view root() const noexcept;

    /**
     * Position of `from` with respect to `to`.
     */
    Vector3 position(
        std::string_view from,
        std::string_view to
    ) const;

    /**
     * Position of `from` with respect to `to`.
     *
     * Integer overload intended for numerical loops.
     */
    Vector3 position(
        int from,
        int to
    ) const;

    /**
     * Attitude of `from` with respect to `to`.
     */
    Quaternion attitude(
        std::string_view from,
        std::string_view to
    ) const;

    /**
     * Attitude of `from` with respect to `to`.
     *
     * Integer overload intended for numerical loops.
     */
    Quaternion attitude(
        int from,
        int to
    ) const;

    /**
     * Position of a frame with respect to its parent/root graph frame,
     * according to the FrameGraph API.
     */
    Vector3 get_position(
        std::string_view frame
    ) const;

    /**
     * Position overload intended for numerical loops.
     */
    Vector3 get_position(
        int frame
    ) const;

    /**
     * Rotation of a frame with respect to its parent/root graph frame,
     * according to the FrameGraph API.
     */
    Quaternion get_rotation(
        std::string_view frame
    ) const;

    /**
     * Rotation overload intended for numerical loops.
     */
    Quaternion get_rotation(
        int frame
    ) const;

private:
    using Graph = frames::FrameGraph<frames::EigenBackend>;

    struct FrameInfo
    {
        bool is_body = false;
        int calceph_id = 0;
    };

    BodyRegistry& bodies_;
    Ephemeris& ephemeris_;

    /*
     * FrameGraph remains an implementation detail.
     *
     * FrameGraph owns the actual numerical frame IDs.
     */
    std::unique_ptr<Graph> graph_;

    /*
     * Public root name.
     *
     * The root itself is always a body frame.
     */
    std::string root_name_;

    /*
     * Absolute epoch corresponding to FrameGraph numerical time T = 0.
     */
    ts::TimePoint epoch_;

    /*
     * Public frame name -> FrameGraph ID.
     */
    std::unordered_map<std::string, int> ids_;

    /*
     * FrameGraph ID -> public frame name.
     */
    std::unordered_map<int, std::string> names_;

    /*
     * FrameGraph ID -> frame metadata.
     */
    std::unordered_map<int, FrameInfo> frames_;

    int find_id(
        std::string_view name
    ) const;

    const FrameInfo& find(
        int id
    ) const;

    FrameInfo& find(
        int id
    );

    void validate_new_name(
        std::string_view name
    ) const;
};


template<typename Rotation, typename Translation>
void FrameRegistry::add_frame(
    std::string_view name,
    std::string_view parent,
    Rotation rotation,
    Translation translation
)
{
    validate_new_name(name);

    const int parent_id = find_id(parent);

    const int graph_id =
        graph_->add_frame(
            parent_id,
            std::move(rotation),
            std::move(translation)
        );

    ids_.emplace(
        std::string{name},
        graph_id
    );

    names_.emplace(
        graph_id,
        std::string{name}
    );

    frames_.emplace(
        graph_id,
        FrameInfo{}
    );
}

} // namespace astro::core