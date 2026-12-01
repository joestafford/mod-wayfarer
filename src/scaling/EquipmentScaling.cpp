#include "EquipmentScaling.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace wayfarer
{
namespace
{
constexpr std::uint64_t MultiplierUnit = 1000;
constexpr std::uint32_t MaxMultiplier = 100 * MultiplierUnit;

std::uint64_t Scale(std::uint64_t weightedStat, std::uint32_t span, std::uint32_t multiplier)
{
    std::uint64_t const divisor = span * MultiplierUnit;
    return (weightedStat * multiplier + divisor / 2) / divisor;
}
}

StatCurve::StatCurve(std::vector<StatAnchor> anchors, int minLevel, int maxLevel, std::uint32_t multiplier)
    : _anchors(std::move(anchors)), _minLevel(minLevel), _maxLevel(maxLevel), _multiplier(multiplier)
{
    if (_anchors.empty() || minLevel < 1 || maxLevel > 255 || minLevel > maxLevel ||
        minLevel < _anchors.front().level || maxLevel > _anchors.back().level)
        throw std::invalid_argument("Scaling bounds must be ordered, within 1–255, and covered by anchors.");

    if (multiplier > MaxMultiplier)
        throw std::invalid_argument("Scaling multiplier must be between 0x and 100x.");

    int previous = 0;
    for (auto const& anchor : _anchors)
    {
        if (anchor.level <= previous || anchor.level > 255)
            throw std::invalid_argument("Scaling anchor levels must increase strictly within 1–255.");
        if (Scale(anchor.value, 1, multiplier) > std::numeric_limits<std::uint32_t>::max())
            throw std::invalid_argument("Scaled value exceeds the uint32 range.");
        previous = anchor.level;
    }
}

std::uint32_t StatCurve::Evaluate(int level) const
{
    level = std::clamp(level, _minLevel, _maxLevel);
    auto const right = std::lower_bound(_anchors.begin(), _anchors.end(), level,
        [](StatAnchor const& anchor, int value) { return anchor.level < value; });

    if (right->level == level)
        return static_cast<std::uint32_t>(Scale(right->value, 1, _multiplier));

    auto const& left = *(right - 1);
    std::uint64_t const weighted = std::uint64_t(left.value) * (right->level - level) +
        std::uint64_t(right->value) * (level - left.level);
    return static_cast<std::uint32_t>(Scale(weighted, right->level - left.level, _multiplier));
}

namespace
{
std::vector<StatAnchor> SelectChannel(std::vector<ScalingAnchor> const& anchors, std::uint32_t EquipmentStats::*member)
{
    std::vector<StatAnchor> channel;
    channel.reserve(anchors.size());
    for (auto const& anchor : anchors)
        channel.push_back({anchor.level, anchor.stats.*member});
    return channel;
}
}

ScalingProfile::ScalingProfile(std::vector<ScalingAnchor> anchors, int minLevel, int maxLevel,
    EquipmentStats multipliers)
    : _armor(SelectChannel(anchors, &EquipmentStats::armor), minLevel, maxLevel, multipliers.armor),
      _block(SelectChannel(anchors, &EquipmentStats::block), minLevel, maxLevel, multipliers.block)
{
}

EquipmentStats ScalingProfile::Evaluate(int level) const
{
    return {_armor.Evaluate(level), _block.Evaluate(level)};
}
}
