#include "scaling/AttributeScaling.h"

#include <algorithm>
#include <limits>
#include <set>
#include <utility>
#include <stdexcept>

namespace wayfarer
{
namespace
{
enum class Purpose { Defensive, Feral, Healing, CasterHit, Pvp };
constexpr SmallArmorItem Items[]{
#define WAYFARER_ATTRIBUTE_ITEM(id, source, display, material, slot, dist, mask, name, profile) \
    {id, source, display, material, slot, dist, mask, name},
#include "scaling/AttributePrototypes.inc"
#undef WAYFARER_ATTRIBUTE_ITEM
};
constexpr Purpose Purposes[]{
#define WAYFARER_ATTRIBUTE_ITEM(id, source, display, material, slot, dist, mask, name, profile) Purpose::profile,
#include "scaling/AttributePrototypes.inc"
#undef WAYFARER_ATTRIBUTE_ITEM
};

bool Supported(Attribute attribute)
{
    switch (attribute)
    {
        case Attribute::Agility: case Attribute::Strength: case Attribute::Intellect:
        case Attribute::Spirit: case Attribute::Stamina: case Attribute::Defense:
        case Attribute::Dodge: case Attribute::Parry: case Attribute::BlockRating:
        case Attribute::SpellHit: case Attribute::Hit: case Attribute::Crit:
        case Attribute::Resilience: case Attribute::Haste: case Attribute::Expertise:
        case Attribute::AttackPower: case Attribute::ManaRegen: case Attribute::ArmorPenetration:
        case Attribute::SpellPower: case Attribute::BlockValue:
            return true;
    }
    return false;
}

std::vector<AttributeShare> Shares(Purpose purpose)
{
    using enum Attribute;
    switch (purpose)
    {
        case Purpose::Defensive: return {{Stamina,4000,700}, {Defense,3000,1000}, {Dodge,2000,1000}, {BlockRating,1000,1000}};
        case Purpose::Feral: return {{Stamina,4500,700}, {Agility,3500,1000}, {Dodge,2000,1000}};
        case Purpose::Healing: return {{Intellect,3500,1000}, {SpellPower,4000,850}, {ManaRegen,2500,2000}};
        case Purpose::CasterHit: return {{SpellHit,3500,1000}, {SpellPower,4500,850}, {Intellect,2000,1000}};
        case Purpose::Pvp: return {{Resilience,4000,1000}, {Stamina,3500,700}, {SpellPower,2500,850}};
    }
    throw std::invalid_argument("Unsupported mechanical profile");
}

std::vector<StatAnchor> Budget(unsigned slot)
{
    switch (slot)
    {
        case 9: return {{1,1},{10,4},{20,7},{30,11},{40,16},{50,21},{60,29},{70,42},{80,62}};
        case 10: case 8:
            return {{1,1},{10,5},{20,9},{30,14},{40,20},{50,27},{60,37},{70,54},{80,78}};
        case 6: return {{1,1},{10,5},{20,10},{30,15},{40,22},{50,29},{60,40},{70,57},{80,82}};
    }
    throw std::invalid_argument("Unsupported attribute budget slot");
}
}

AttributeProfile::AttributeProfile(StatCurve budget, std::vector<AttributeShare> shares)
    : _budget(std::move(budget)), _shares(std::move(shares))
{
    if (_shares.empty() || _shares.size() > 10)
        throw std::invalid_argument("An attribute profile requires 1–10 channels");
    std::set<Attribute> seen;
    unsigned total = 0;
    for (auto const& share : _shares)
    {
        if (!Supported(share.type) || !seen.insert(share.type).second ||
            share.weight == 0 || share.weight > 10000 || share.cost < 100 || share.cost > 10000)
            throw std::invalid_argument("Invalid attribute, duplicate channel, weight or cost");
        total += share.weight;
        for (int level = 1; level <= 255; ++level)
            if (std::uint64_t(_budget.Evaluate(level)) * share.weight / (10 * share.cost) >
                std::numeric_limits<std::int32_t>::max())
                throw std::invalid_argument("Attribute exceeds signed native modifier range");
    }
    if (total != 10000)
        throw std::invalid_argument("Attribute allocations must total 10000");
}

std::vector<AttributeAmount> AttributeProfile::Evaluate(int level) const
{
    std::vector<AttributeAmount> result;
    auto const budget = _budget.Evaluate(level);
    for (auto const& share : _shares)
        result.push_back({share.type, static_cast<unsigned>(std::uint64_t(budget) * share.weight / (10 * share.cost))});
    return result;
}

std::span<SmallArmorItem const> AttributeItems() { return Items; }

SmallArmorItem const* FindAttributeItem(unsigned entry)
{
    auto const it = std::ranges::find(Items, entry, &SmallArmorItem::item);
    return it == std::end(Items) ? nullptr : it;
}

std::map<unsigned, AttributeProfile> AttributeProfiles(std::map<unsigned, unsigned> const& overrides)
{
    for (auto const& [entry, multiplier] : overrides)
        if (!FindAttributeItem(entry) || multiplier > 2000)
            throw std::invalid_argument("Unknown prototype or multiplier outside 0–2000");
    std::map<unsigned, AttributeProfile> profiles;
    for (unsigned i = 0; i < std::size(Items); ++i)
    {
        auto const& item = Items[i];
        auto const override = overrides.find(item.item);
        profiles.emplace(item.item, AttributeProfile(
            StatCurve(Budget(item.slot), 1, 80, override == overrides.end() ? 1000 : override->second),
            Shares(Purposes[i])));
    }
    return profiles;
}
}
