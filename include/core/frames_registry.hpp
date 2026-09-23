#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "astro/core/body_registry.hpp"
#include "astro/core/ephemeris.hpp"
#include "astro/core/error.hpp"
#include "astro/core/types.hpp"

#include "frames.hpp"
#include "astro/frames/ephemeris_rotation.hpp"
#include "astro/frames/ephemeris_translation.hpp"

namespace astro::core {

using FrameId = std::string_view;

class FrameRegistry {
public:
    using Graph = frames::FrameGraph<frames::EigenBackend>;

    using Vector3 = core::Vector3;
    using Quaternion = core::Quaternion;

    // ---------------------------------------------------------------------
    // Standard frame names
    // ---------------------------------------------------------------------

    inline static constexpr std::string_view ICRF =
        "ICRF";

    inline static constexpr std::string_view GCRF =
        "GCRF";

    inline static constexpr std::string_view IAU_SUN =
        "IAU_SUN";

    inline static constexpr std::string_view IAU_MERCURY =
        "IAU_MERCURY";

    inline static constexpr std::string_view IAU_VENUS =
        "IAU_VENUS";

    inline static constexpr std::string_view IAU_EARTH =
        "IAU_EARTH";

    inline static constexpr std::string_view IAU_MOON =
        "IAU_MOON";

    inline static constexpr std::string_view IAU_MARS =
        "IAU_MARS";

    inline static constexpr std::string_view IAU_JUPITER =
        "IAU_JUPITER";

    inline static constexpr std::string_view IAU_SATURN =
        "IAU_SATURN";

    inline static constexpr std::string_view IAU_URANUS =
        "IAU_URANUS";

    inline static constexpr std::string_view IAU_NEPTUNE =
        "IAU_NEPTUNE";

    // ---------------------------------------------------------------------
    // Construction
    // ---------------------------------------------------------------------

    FrameRegistry(
        BodyRegistry& bodies,
        Ephemeris& ephemeris,
        std::string root
    );

    FrameRegistry(
        BodyRegistry& bodies,
        Ephemeris& ephemeris,
        std::string root,
        const Body& root_body
    );

    ~FrameRegistry();

    FrameRegistry(const FrameRegistry&) = delete;
    FrameRegistry& operator=(const FrameRegistry&) = delete;

    FrameRegistry(FrameRegistry&&) noexcept;
    FrameRegistry& operator=(FrameRegistry&&) noexcept;

    // ---------------------------------------------------------------------
    // Frame creation
    // ---------------------------------------------------------------------

    /*
     * Add an arbitrary frame.
     *
     * Rotation and Translation are the strategies expected by FrameGraph.
     *
     * This is the generic entry point used for custom frames, e.g.
     * KeplerianTranslation, ConstantRotation, etc.
     */
    template<typename Rotation, typename Translation>
    void add_frame(
        std::string_view name,
        std::string_view parent,
        Rotation rotation,
        Translation translation
    );

    /*
     * Add the canonical body-fixed frame associated with a Body.
     *
     * The frame name comes from body.frame.
     *
     * The translation is an EphemerisTranslation.
     * The rotation is an EphemerisRotation.
     */
    void add_body_frame(
        const Body& body,
        std::string_view parent
    );

    // ---------------------------------------------------------------------
    // Evaluation
    // ---------------------------------------------------------------------

    void update(double t);

    Vector3 position(
        std::string_view frame,
        std::string_view reference
    ) const;

    Quaternion attitude(
        std::string_view frame,
        std::string_view reference
    ) const;

    // ---------------------------------------------------------------------
    // Information
    // ---------------------------------------------------------------------

    bool contains(
        std::string_view name
    ) const noexcept;

    bool is_body_frame(
        std::string_view name
    ) const noexcept;

    const Body& body(
        std::string_view frame
    ) const;

    std::string_view root() const noexcept;

    std::string_view parent(
        std::string_view frame
    ) const;

    std::vector<std::string> children(
        std::string_view frame
    ) const;

private:
    /*
     * FrameInfo deliberately contains the internal FrameGraph ID.
     *
     * This structure is private: FrameGraph IDs never leak through the
     * public FrameRegistry API.
     */
    struct FrameInfo {
        int graph_id = 0;

        /*
         * Empty when the frame is not associated with a celestial body.
         *
         * We store the body name rather than a Body* because BodyRegistry
         * is mutable and may reallocate its internal storage.
         */
        std::string body;
    };

    BodyRegistry& bodies_;
    Ephemeris& ephemeris_;

    /*
     * FrameGraph is an implementation detail of FrameRegistry.
     */
    std::unique_ptr<Graph> graph_;

    /*
     * Public name of the root frame.
     */
    std::string root_name_;

    /*
     * Public frame name -> internal FrameGraph information.
     */
    std::unordered_map<std::string, FrameInfo> frames_;

    /*
     * Internal FrameGraph ID -> public frame name.
     *
     * Required to translate FrameGraph parent/children results back into
     * public frame names.
     */
    std::unordered_map<int, std::string> names_;

    FrameInfo& find(
        std::string_view name
    );

    const FrameInfo& find(
        std::string_view name
    ) const;

    std::string_view name_from_id(
        int id
    ) const;
};


// ============================================================================
// Construction
// ============================================================================

inline FrameRegistry::FrameRegistry(
    BodyRegistry& bodies,
    Ephemeris& ephemeris,
    std::string root
)
    : bodies_(bodies),
      ephemeris_(ephemeris),
      graph_(std::make_unique<Graph>()),
      root_name_(std::move(root))
{
    if (root_name_.empty()) {
        throw DomainError(
            "Root frame name cannot be empty"
        );
    }

    FrameInfo root_info;
    root_info.graph_id = 0;

    frames_.emplace(
        root_name_,
        std::move(root_info)
    );

    names_.emplace(
        0,
        root_name_
    );
}


inline FrameRegistry::FrameRegistry(
    BodyRegistry& bodies,
    Ephemeris& ephemeris,
    std::string root,
    const Body& root_body
)
    : bodies_(bodies),
      ephemeris_(ephemeris),
      graph_(std::make_unique<Graph>()),
      root_name_(std::move(root))
{
    if (root_name_.empty()) {
        throw DomainError(
            "Root frame name cannot be empty"
        );
    }

    if (!bodies_.contains(root_body.name)) {
        throw DomainError(
            "Root body is not registered: "
            + root_body.name
        );
    }

    FrameInfo root_info;
    root_info.graph_id = 0;
    root_info.body = root_body.name;

    frames_.emplace(
        root_name_,
        std::move(root_info)
    );

    names_.emplace(
        0,
        root_name_
    );
}


inline FrameRegistry::~FrameRegistry() = default;


inline FrameRegistry::FrameRegistry(
    FrameRegistry&&
) noexcept = default;


inline FrameRegistry& FrameRegistry::operator=(
    FrameRegistry&&
) noexcept = default;


// ============================================================================
// Internal lookup
// ============================================================================

inline FrameRegistry::FrameInfo&
FrameRegistry::find(
    std::string_view name
)
{
    auto it = frames_.find(
        std::string{name}
    );

    if (it == frames_.end()) {
        throw DomainError(
            "Unknown frame: "
            + std::string{name}
        );
    }

    return it->second;
}


inline const FrameRegistry::FrameInfo&
FrameRegistry::find(
    std::string_view name
) const
{
    auto it = frames_.find(
        std::string{name}
    );

    if (it == frames_.end()) {
        throw DomainError(
            "Unknown frame: "
            + std::string{name}
        );
    }

    return it->second;
}


inline std::string_view
FrameRegistry::name_from_id(
    int id
) const
{
    auto it = names_.find(id);

    if (it == names_.end()) {
        throw DomainError(
            "Invalid internal frame ID"
        );
    }

    return it->second;
}


// ============================================================================
// Frame creation
// ============================================================================

template<typename Rotation, typename Translation>
void FrameRegistry::add_frame(
    std::string_view name,
    std::string_view parent,
    Rotation rotation,
    Translation translation
)
{
    if (name.empty()) {
        throw DomainError(
            "Frame name cannot be empty"
        );
    }

    if (frames_.contains(std::string{name})) {
        throw DomainError(
            "Frame already exists: "
            + std::string{name}
        );
    }

    /*
     * Resolve the parent before modifying the graph.
     */
    const FrameInfo& parent_info =
        find(parent);

    const int graph_id =
        graph_->add_frame(
            parent_info.graph_id,
            std::move(rotation),
            std::move(translation)
        );

    FrameInfo info;
    info.graph_id = graph_id;

    frames_.emplace(
        std::string{name},
        std::move(info)
    );

    names_.emplace(
        graph_id,
        std::string{name}
    );
}


inline void FrameRegistry::add_body_frame(
    const Body& body,
    std::string_view parent
)
{
    if (!bodies_.contains(body.name)) {
        throw DomainError(
            "Body is not registered: "
            + body.name
        );
    }

    if (body.frame.empty()) {
        throw DomainError(
            "Body has no associated frame: "
            + body.name
        );
    }

    if (frames_.contains(std::string{body.frame})) {
        throw DomainError(
            "Frame already exists: "
            + std::string{body.frame}
        );
    }

    /*
     * The parent determines the ephemeris center when it is itself
     * associated with a celestial body.
     *
     * Otherwise we use CALCEPH's default center.
     */
    const FrameInfo& parent_info =
        find(parent);

    int center = 1;

    if (!parent_info.body.empty()) {
        const Body& parent_body =
            bodies_.get(parent_info.body);

        center = parent_body.calceph_id;
    }

    /*
     * Body-fixed frame:
     *
     *   translation = body position relative to center
     *   rotation    = body orientation
     */
    add_frame(
        body.frame,
        parent,

        frames::EphemerisRotation(
            ephemeris_,
            body.calceph_id
        ),

        frames::EphemerisTranslation(
            ephemeris_,
            body.calceph_id,
            center
        )
    );

    /*
     * Associate the public frame with the body.
     */
    frames_.at(
        std::string{body.frame}
    ).body = body.name;
}


// ============================================================================
// Evaluation
// ============================================================================

inline void FrameRegistry::update(
    double t
)
{
    graph_->update(t);
}


inline FrameRegistry::Vector3
FrameRegistry::position(
    std::string_view frame,
    std::string_view reference
) const
{
    const FrameInfo& frame_info =
        find(frame);

    const FrameInfo& reference_info =
        find(reference);

    return graph_->position(
        frame_info.graph_id,
        reference_info.graph_id
    );
}


inline FrameRegistry::Quaternion
FrameRegistry::attitude(
    std::string_view frame,
    std::string_view reference
) const
{
    const FrameInfo& frame_info =
        find(frame);

    const FrameInfo& reference_info =
        find(reference);

    return graph_->attitude(
        frame_info.graph_id,
        reference_info.graph_id
    );
}


// ============================================================================
// Information
// ============================================================================

inline bool FrameRegistry::contains(
    std::string_view name
) const noexcept
{
    return frames_.find(
        std::string{name}
    ) != frames_.end();
}


inline bool FrameRegistry::is_body_frame(
    std::string_view name
) const noexcept
{
    auto it = frames_.find(
        std::string{name}
    );

    return it != frames_.end()
        && !it->second.body.empty();
}


inline const Body&
FrameRegistry::body(
    std::string_view frame
) const
{
    const FrameInfo& info =
        find(frame);

    if (info.body.empty()) {
        throw DomainError(
            "Frame is not associated with a celestial body: "
            + std::string{frame}
        );
    }

    return bodies_.get(info.body);
}


inline std::string_view
FrameRegistry::root() const noexcept
{
    return root_name_;
}


inline std::string_view
FrameRegistry::parent(
    std::string_view frame
) const
{
    const FrameInfo& info =
        find(frame);

    if (info.graph_id == 0) {
        throw DomainError(
            "Root frame has no parent"
        );
    }

    const int parent_id =
        graph_->get_parent(info.graph_id);

    return name_from_id(parent_id);
}


inline std::vector<std::string>
FrameRegistry::children(
    std::string_view frame
) const
{
    const FrameInfo& info =
        find(frame);

    const auto ids =
        graph_->get_children(info.graph_id);

    std::vector<std::string> result;
    result.reserve(ids.size());

    for (const int id : ids) {
        result.emplace_back(
            name_from_id(id)
        );
    }

    return result;
}

} // namespace astro::core