#pragma once

#include "merchants/Availability.h"
#include "scaling/EquipmentScaling.h"

namespace wayfarer
{
struct ShieldDefinition
{
    std::uint32_t item;
    std::uint32_t source;
    std::uint32_t display;
    std::uint32_t distribution;
    std::string_view name;
};

std::span<ShieldDefinition const> Shields();
ShieldDefinition const* FindShield(std::uint32_t item);

class ShieldPolicy
{
public:
    static std::optional<ShieldPolicy> Load(Availability::Settings const& settings, bool scalingCapability,
        std::vector<std::string>& errors);
    bool Active() const { return _active; }
    EquipmentStats Evaluate(std::uint32_t item, int level) const;
    std::string_view Origin(std::uint32_t item, unsigned field) const;

private:
    bool _active = false;
    std::map<std::uint32_t, ScalingProfile> _profiles;
    std::map<std::pair<std::uint32_t, unsigned>, std::string> _origins;
};
}
