#pragma once

#include <cstdint>
#include <vector>

namespace wayfarer
{
struct EquipmentStats
{
    std::uint32_t armor;
    std::uint32_t block;
};

struct ScalingAnchor
{
    int level;
    EquipmentStats stats;
};

struct StatAnchor
{
    int level;
    std::uint32_t value;
};

// A single unsigned modifier channel. Core adapters choose which channel
// consumes its output. Multipliers use thousandths.
class StatCurve
{
public:
    StatCurve(std::vector<StatAnchor> anchors, int minLevel, int maxLevel,
        std::uint32_t multiplier = 1000);
    [[nodiscard]] std::uint32_t Evaluate(int level) const;

private:
    std::vector<StatAnchor> _anchors;
    int _minLevel;
    int _maxLevel;
    std::uint32_t _multiplier;
};

class ScalingProfile
{
public:
    ScalingProfile(std::vector<ScalingAnchor> anchors, int minLevel, int maxLevel,
        EquipmentStats multipliers = {1000, 1000});
    [[nodiscard]] EquipmentStats Evaluate(int level) const;

private:
    StatCurve _armor;
    StatCurve _block;
};
}
