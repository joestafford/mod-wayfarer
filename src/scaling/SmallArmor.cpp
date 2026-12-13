#include "scaling/SmallArmor.h"

#include <algorithm>
#include <array>
#include <stdexcept>

namespace wayfarer
{
namespace
{
constexpr SmallArmorItem Items[]{
#define WAYFARER_SMALL_ARMOR(...) {__VA_ARGS__},
#include "scaling/SmallArmorDefinitions.inc"
#undef WAYFARER_SMALL_ARMOR
};
constexpr std::array Levels{1,10,20,30,40,50,60,70,80};

// Slot and material own their curve. Item identities refer to the native slot and material.
struct ArmorReference
{
    unsigned slot;
    unsigned material;
    std::array<unsigned, Levels.size()> armor;
};
constexpr ArmorReference Profiles[]{
    {9, 1, {1,8,16,23,30,35,39,61,80}},
    {10, 2, {3,28,58,69,79,103,141,164,290}},
    {6, 3, {5,48,78,100,140,190,230,330,600}},
    {8, 4, {5,45,90,135,227,397,438,760,1200}},
    {10, 1, {1,18,22,27,34,42,44,78,142}},
    {6, 1, {1,9,18,24,29,34,56,67,130}},
    {8, 1, {1,11,23,30,35,45,70,82,154}},
    {9, 2, {2,17,34,38,51,57,62,97,187}},
    {6, 2, {2,22,44,61,90,90,90,130,246}},
    {8, 2, {2,27,54,63,76,88,106,157,295}},
    {9, 3, {3,62,72,89,105,118,142,217,410}},
    {10, 3, {3,50,102,119,142,166,248,318,318}},
    {8, 3, {3,51,105,129,177,182,228,345,640}},
    {9, 4, {4,46,92,139,185,209,230,398,733}},
    {10, 4, {4,58,119,179,240,304,458,582,1083}},
    {6, 4, {4,47,94,142,189,273,404,524,974}},
};
}

std::span<SmallArmorItem const> SmallArmorItems() { return Items; }

SmallArmorItem const* FindSmallArmor(unsigned item)
{
    auto const match = std::ranges::find(Items, item, &SmallArmorItem::item);
    return match == std::end(Items) ? nullptr : match;
}

std::map<unsigned, StatCurve> SmallArmorCurves(unsigned multiplier, std::span<SmallArmorItem const> items)
{
    std::map<unsigned, StatCurve> result;
    for (auto const& item : items)
    {
        auto const profile = std::ranges::find_if(Profiles, [&item](ArmorReference const& ref)
            { return item.slot == ref.slot && item.material == ref.material; });
        if (profile == std::end(Profiles))
            throw std::invalid_argument("Missing slot and material armor curve");
        std::vector<StatAnchor> anchors;
        for (unsigned i = 0; i < Levels.size(); ++i)
            anchors.push_back({Levels[i], profile->armor[i]});
        result.emplace(item.item, StatCurve(std::move(anchors), Levels.front(), Levels.back(), multiplier));
    }
    return result;
}
}
