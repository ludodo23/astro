namespace astro::core {

inline BodyRegistry::BodyRegistry()
{
    add({
        std::string{SUN},
        "IAU_SUN",
        NAIFID_SUN,
        1.32712440018e20
    });

    add({
        std::string{MERCURY},
        "IAU_MERCURY",
        NAIFID_MERCURY,
        2.2031868551e13
    });

    add({
        std::string{VENUS},
        "IAU_VENUS",
        NAIFID_VENUS,
        3.24858592079e14
    });

    add({
        std::string{EARTH},
        "IAU_EARTH",
        NAIFID_EARTH,
        3.986004418e14
    });

    add({
        std::string{MOON},
        "IAU_MOON",
        NAIFID_MOON,
        4.9048695e12
    });

    add({
        std::string{MARS},
        "IAU_MARS",
        NAIFID_MARS,
        4.282837e13
    });

    add({
        std::string{JUPITER},
        "IAU_JUPITER",
        NAIFID_JUPITER,
        1.26686534e17
    });

    add({
        std::string{SATURN},
        "IAU_SATURN",
        NAIFID_SATURN,
        3.7931187e16
    });

    add({
        std::string{URANUS},
        "IAU_URANUS",
        NAIFID_URANUS,
        5.793939e15
    });

    add({
        std::string{NEPTUNE},
        "IAU_NEPTUNE",
        NAIFID_NEPTUNE,
        6.836529e15
    });
}

inline bool BodyRegistry::contains(
    std::string_view name
) const noexcept
{
    return bodies_.find(std::string{name}) != bodies_.end();
}

inline Body& BodyRegistry::get(std::string_view name)
{
    auto it = bodies_.find(std::string{name});

    if (it == bodies_.end()) {
        throw DomainError(
            "Unknown celestial body: " + std::string{name}
        );
    }

    return it->second;
}

inline const Body& BodyRegistry::get(
    std::string_view name
) const
{
    auto it = bodies_.find(std::string{name});

    if (it == bodies_.end()) {
        throw DomainError(
            "Unknown celestial body: " + std::string{name}
        );
    }

    return it->second;
}

inline void BodyRegistry::add(Body body)
{
    if (body.name.empty()) {
        throw DomainError("Body name cannot be empty");
    }

    if (bodies_.contains(body.name)) {
        throw DomainError(
            "Body already exists: " + body.name
        );
    }

    bodies_.emplace(
        body.name,
        std::move(body)
    );
}

inline void BodyRegistry::remove(std::string_view name)
{
    if (bodies_.erase(std::string{name}) == 0) {
        throw DomainError(
            "Unknown celestial body: " + std::string{name}
        );
    }
}

} // namespace astro::core