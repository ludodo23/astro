#include "astro/core/frames_registry.hpp"

#include <utility>

namespace astro::core
{

FrameRegistry::FrameRegistry(
    BodyRegistry& bodies,
    Ephemeris& ephemeris,
    const Body& root_body,
    const ts::TimePoint& epoch
)
    : bodies_(bodies)
    , ephemeris_(ephemeris)
    , graph_(std::make_unique<Graph>())
    , root_name_(root_body.frame)
    , epoch_(epoch)
{
    if (root_body.name.empty())
    {
        throw DomainError(
            "Root body name cannot be empty."
        );
    }

    if (root_body.frame.empty())
    {
        throw DomainError(
            "Root body frame cannot be empty."
        );
    }

    if (!bodies_.contains(root_body.name))
    {
        throw DomainError(
            "Root body '" +
            root_body.name +
            "' is not registered."
        );
    }

    if (root_body.calceph_id == 0)
    {
        throw DomainError(
            "Root body '" +
            root_body.name +
            "' has an invalid CALCEPH ID."
        );
    }

    /*
     * FrameGraph guarantees that its root has ID 0.
     *
     * We do not allocate this ID ourselves; we only mirror the
     * ID assigned by FrameGraph for the root.
     */
    constexpr int root_id = 0;

    ids_.emplace(
        root_name_,
        root_id
    );

    names_.emplace(
        root_id,
        root_name_
    );

    frames_.emplace(
        root_id,
        FrameInfo{
            true,
            root_body.calceph_id
        }
    );
}

FrameRegistry::~FrameRegistry() = default;


FrameRegistry::FrameRegistry(
    FrameRegistry&& other
) noexcept
    : bodies_(other.bodies_)
    , ephemeris_(other.ephemeris_)
    , graph_(std::move(other.graph_))
    , root_name_(std::move(other.root_name_))
    , epoch_(other.epoch_)
    , ids_(std::move(other.ids_))
    , names_(std::move(other.names_))
    , frames_(std::move(other.frames_))
{
}


FrameRegistry&
FrameRegistry::operator=(
    FrameRegistry&& other
) noexcept
{
    if (this != &other)
    {
        graph_ = std::move(other.graph_);

        root_name_ = std::move(other.root_name_);
        epoch_ = other.epoch_;

        ids_ = std::move(other.ids_);
        names_ = std::move(other.names_);
        frames_ = std::move(other.frames_);
    }

    return *this;
}


void FrameRegistry::add_body_frame(
    const Body& body,
    std::string_view parent
)
{
    if (!bodies_.contains(body.name))
    {
        throw DomainError(
            "Body '" +
            body.name +
            "' is not registered."
        );
    }

    if (body.frame.empty())
    {
        throw DomainError(
            "Body '" +
            body.name +
            "' has no associated frame."
        );
    }

    if (body.calceph_id == 0)
    {
        throw DomainError(
            "Body '" +
            body.name +
            "' has an invalid CALCEPH ID."
        );
    }

    validate_new_name(body.frame);

    const int parent_id =
        find_id(parent);

    const FrameInfo& parent_info =
        find(parent_id);

    /*
     * A body frame can only be attached to another body frame.
     *
     * This means that the parent body is directly available from
     * the parent FrameInfo; no ancestor traversal is required.
     */
    if (!parent_info.is_body)
    {
        throw DomainError(
            "A body frame cannot be added below "
            "a non-body frame."
        );
    }

    const int center =
        parent_info.calceph_id;

    /*
     * The ephemeris strategies receive the absolute epoch and
     * internally reconstruct the ts::TimePoint from FrameGraph's
     * relative numerical time.
     */
    frames::EphemerisRotation rotation(
        ephemeris_,
        epoch_,
        body.calceph_id,
        center
    );

    frames::EphemerisTranslation translation(
        ephemeris_,
        epoch_,
        body.calceph_id,
        center
    );

    const int graph_id =
        graph_->add_frame(
            parent_id,
            std::move(rotation),
            std::move(translation)
        );

    ids_.emplace(
        body.frame,
        graph_id
    );

    names_.emplace(
        graph_id,
        std::string{body.frame}
    );

    frames_.emplace(
        graph_id,
        FrameInfo{
            true,
            body.calceph_id
        }
    );
}


void FrameRegistry::update(
    const ts::TimePoint& time
)
{
    /*
     * FrameGraph works in numerical relative seconds.
     *
     * T = 0 corresponds exactly to epoch_.
     */
    const double T =
        (time - epoch_).seconds();

    graph_->update(T);
}


const ts::TimePoint&
FrameRegistry::epoch() const noexcept
{
    return epoch_;
}


bool FrameRegistry::contains(
    std::string_view name
) const noexcept
{
    return ids_.find(name) != ids_.end();
}


int FrameRegistry::id(
    std::string_view name
) const
{
    return find_id(name);
}


std::string_view FrameRegistry::name(
    int id
) const
{
    const auto it =
        names_.find(id);

    if (it == names_.end())
    {
        throw DomainError(
            "Unknown frame ID."
        );
    }

    return it->second;
}


int FrameRegistry::root_id() const noexcept
{
    return 0;
}


std::string_view FrameRegistry::root() const noexcept
{
    return root_name_;
}


Vector3 FrameRegistry::position(
    std::string_view from,
    std::string_view to
) const
{
    return position(
        find_id(from),
        find_id(to)
    );
}


Vector3 FrameRegistry::position(
    int from,
    int to
) const
{
    /*
     * IDs are deliberately forwarded directly to FrameGraph.
     *
     * No public FrameGraph object is exposed.
     */
    return graph_->position(
        from,
        to
    );
}


Quaternion FrameRegistry::attitude(
    std::string_view from,
    std::string_view to
) const
{
    return attitude(
        find_id(from),
        find_id(to)
    );
}


Quaternion FrameRegistry::attitude(
    int from,
    int to
) const
{
    return graph_->attitude(
        from,
        to
    );
}


Vector3 FrameRegistry::get_position(
    std::string_view frame
) const
{
    return get_position(
        find_id(frame)
    );
}


Vector3 FrameRegistry::get_position(
    int frame
) const
{
    return graph_->get_position(
        frame
    );
}


Quaternion FrameRegistry::get_rotation(
    std::string_view frame
) const
{
    return get_rotation(
        find_id(frame)
    );
}


Quaternion FrameRegistry::get_rotation(
    int frame
) const
{
    return graph_->get_rotation(
        frame
    );
}


int FrameRegistry::find_id(
    std::string_view name
) const
{
    const auto it =
        ids_.find(name);

    if (it == ids_.end())
    {
        throw DomainError(
            "Unknown frame '" +
            std::string{name} +
            "'."
        );
    }

    return it->second;
}


const FrameRegistry::FrameInfo&
FrameRegistry::find(
    int id
) const
{
    const auto it =
        frames_.find(id);

    if (it == frames_.end())
    {
        throw DomainError(
            "Unknown frame ID."
        );
    }

    return it->second;
}


FrameRegistry::FrameInfo&
FrameRegistry::find(
    int id
)
{
    const auto it =
        frames_.find(id);

    if (it == frames_.end())
    {
        throw DomainError(
            "Unknown frame ID."
        );
    }

    return it->second;
}


void FrameRegistry::validate_new_name(
    std::string_view name
) const
{
    if (name.empty())
    {
        throw DomainError(
            "Frame name cannot be empty."
        );
    }

    if (ids_.find(name) != ids_.end())
    {
        throw DomainError(
            "Frame '" +
            std::string{name} +
            "' already exists."
        );
    }
}

} // namespace astro::core