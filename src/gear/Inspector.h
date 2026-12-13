#pragma once

#include <array>
#include <map>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace wayfarer
{
struct GearValues
{
    std::map<unsigned, int> attributes;
    std::optional<unsigned> armor, block, xp;
    std::optional<std::pair<float, float>> damage;
    unsigned delay = 0;
    unsigned levelCap = 0;
    bool custom = false;
    bool attributesKnown = true;
};

inline std::optional<std::map<unsigned, int>> GearAttributeChanges(GearValues const& from, GearValues const& to)
{
    if (!from.attributesKnown || !to.attributesKnown)
        return std::nullopt;
    auto changes = to.attributes;
    for (auto const& [type, value] : from.attributes)
        changes[type] -= value;
    return changes;
}

struct GearPriority
{
    std::string_view name;
    std::string_view purpose;
    std::array<unsigned, 4> attributes;
};

inline constexpr std::array GearPriorities{
    GearPriority{"survival", "Solo or exploration survivability", {7, 13, 12, 35}},
    GearPriority{"threat", "Offensive tanking and physical threat", {4, 31, 37, 38}},
    GearPriority{"feral", "Feral defense and solo durability", {7, 3, 13, 0}},
    GearPriority{"ranged", "Physical ranged damage", {3, 31, 32, 38}},
    GearPriority{"casting", "Spell damage and healing throughput", {45, 18, 32, 36}},
    GearPriority{"sustain", "Mana sustain and reduced downtime", {43, 5, 6, 45}},
    GearPriority{"hybrid", "Hybrid casting, healing and durability", {45, 5, 7, 43}},
    GearPriority{"pvp", "PvP durability", {35, 7, 0, 0}},
    GearPriority{"mitigation", "Defensive or avoidance tanking", {12, 13, 14, 15}},
    GearPriority{"leveling", "Experience progression", {0, 0, 0, 0}}
};

// Rank by the number of relevant channels; raw points of unlike stats are not interchangeable.
inline unsigned GearRelevance(GearValues const& values, unsigned priority)
{
    if (priority >= GearPriorities.size())
        return 0;
    if (priority == GearPriorities.size() - 1)
        return values.xp.value_or(0);
    unsigned matches = 0;
    if (values.attributesKnown)
        for (auto type : GearPriorities[priority].attributes)
            if (type && values.attributes.contains(type) && values.attributes.at(type) > 0)
                ++matches;
    return matches;
}
}
