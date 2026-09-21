#pragma once

#include <calceph.h>

#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>

namespace astro::core {

struct Body {
    std::string name;
    std::string frame;
    int calceph_id;
    double mu;
};

class BodyRegistry {
public:
    inline static constexpr std::string_view SUN     = "SUN";
    inline static constexpr std::string_view MERCURY = "MERCURY";
    inline static constexpr std::string_view VENUS   = "VENUS";
    inline static constexpr std::string_view EARTH   = "EARTH";
    inline static constexpr std::string_view MOON    = "MOON";
    inline static constexpr std::string_view MARS    = "MARS";
    inline static constexpr std::string_view JUPITER = "JUPITER";
    inline static constexpr std::string_view SATURN  = "SATURN";
    inline static constexpr std::string_view URANUS  = "URANUS";
    inline static constexpr std::string_view NEPTUNE = "NEPTUNE";

    BodyRegistry();

    bool contains(std::string_view name) const noexcept;

    Body& get(std::string_view name);

    const Body& get(std::string_view name) const;

    void add(Body body);

    void remove(std::string_view name);

private:
    std::unordered_map<std::string, Body> bodies_;
};

} // namespace astro::core