#pragma once

#include "merchants/Availability.h"

#include <cstdint>
#include <map>
#include <span>

namespace wayfarer
{
inline constexpr std::string_view ExperiencePrefix = "Wayfarer.Heirlooms.XP.";

struct ExperienceItem
{
    std::uint32_t id;
    std::string_view category;
    std::string_view slot;
    std::uint32_t profile;
    std::uint32_t spell;
};

std::span<ExperienceItem const> ExperienceItems();
ExperienceItem const* FindExperienceItem(std::uint32_t id);

enum class ExperienceMode { Native, Disabled, Configured };

struct ExperienceContribution
{
    unsigned percent;
    std::string origin;
};

struct EquippedExperienceItem
{
    std::uint32_t id;
    std::string_view slot;
};

class ExperiencePolicy
{
public:
    static std::optional<ExperiencePolicy> Load(Availability::Settings const& settings, std::vector<std::string>& errors,
        bool replacementCapability = false);

    ExperienceMode Mode() const { return _mode; }
    bool DiagnosticOnly() const { return _diagnosticOnly; }
    bool Active() const { return _mode != ExperienceMode::Native && !_diagnosticOnly; }
    unsigned Cap() const { return _cap; }
    ExperienceContribution Resolve(ExperienceItem const& item, std::string_view equippedSlot = {}) const;
    unsigned Bonus(std::span<EquippedExperienceItem const> equippedItems) const;
    static std::uint32_t Scale(std::uint32_t base, unsigned percent);

private:
    ExperienceMode _mode = ExperienceMode::Native;
    bool _diagnosticOnly = false;
    unsigned _cap = 55;
    std::map<std::string, unsigned> _rules;
};
}
