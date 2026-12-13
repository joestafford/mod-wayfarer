#include "experience/ExperiencePolicy.h"
#include "config/StartupConfig.h"

#include <algorithm>
#include <array>
#include <limits>
#include <set>

namespace wayfarer
{
namespace
{
constexpr unsigned MaximumPercent = 100;
constexpr ExperienceItem Items[] = {
#include "HeirloomExperience.inc"
};

std::array<std::string, 5> Keys(ExperienceItem const& item, std::string_view slot)
{
    return {"DefaultBonusPercent", "Category." + std::string(item.category), "Slot." + std::string(slot),
        "Profile." + std::to_string(item.profile), "Item." + std::to_string(item.id)};
}
}

std::span<ExperienceItem const> ExperienceItems() { return Items; }

ExperienceItem const* FindExperienceItem(std::uint32_t id)
{
    auto const found = std::ranges::find(Items, id, &ExperienceItem::id);
    return found == std::end(Items) ? nullptr : found;
}

std::optional<ExperiencePolicy> ExperiencePolicy::Load(Availability::Settings const& settings, std::vector<std::string>& errors, bool replacementCapability)
{
    ExperiencePolicy policy;
    bool enabled = true;
    std::set<std::string> seen;
    std::set<std::string> accepted{"MaximumBonusPercent"};
    for (auto const& item : Items)
        for (auto const& key : Keys(item, item.slot))
            accepted.insert(key);

    for (auto const& [key, value] : settings)
    {
        if (!key.starts_with(ExperiencePrefix))
            continue;
        auto const name = key.substr(ExperiencePrefix.size());
        if (!seen.insert(name).second)
            errors.push_back(key + " is duplicated");
        else if (name == "Mode")
        {
            if (value == "Native") policy._mode = ExperienceMode::Native;
            else if (value == "Disabled") policy._mode = ExperienceMode::Disabled;
            else if (value == "Configured") policy._mode = ExperienceMode::Configured;
            else errors.push_back(key + " must be Native, Disabled or Configured");
        }
        else if (name == "Enable" || name == "DiagnosticOnly")
        {
            if (!ReadSwitch(value, name == "Enable" ? enabled : policy._diagnosticOnly))
                errors.push_back(key + " must be 0 or 1");
        }
        else if (auto const percent = ParseUnsigned(value); accepted.contains(name) && percent && *percent <= MaximumPercent)
        {
            if (name == "MaximumBonusPercent")
                policy._cap = *percent;
            else
                policy._rules.emplace(name, *percent);
        }
        else
            errors.push_back(key + " requires a supported scope and an integer percent from 0 to 100");
    }

    if (!enabled)
        policy._mode = ExperienceMode::Native;
    if (policy.Active() && !replacementCapability)
        errors.emplace_back("Equipment XP replacement is unavailable. Set Wayfarer.Heirlooms.XP.DiagnosticOnly = 1 for previews");
    if (!errors.empty())
        return std::nullopt;
    return policy;
}

ExperienceContribution ExperiencePolicy::Resolve(ExperienceItem const& item, std::string_view equippedSlot) const
{
    if (_mode == ExperienceMode::Native)
        return {item.spell == 57353 ? 10u : item.spell == 71354 ? 5u : 0u, "native item definition"};
    if (_mode == ExperienceMode::Disabled)
        return {0, "disabled policy"};

    ExperienceContribution result{0, "implicit default"};
    auto keys = Keys(item, item.slot);
    if (item.slot == "Weapon" && (equippedSlot == "MainHand" || equippedSlot == "OffHand"))
    {
        auto const actual = "Slot." + std::string(equippedSlot);
        if (_rules.contains(actual))
            keys[2] = actual;
    }
    for (auto const& key : keys)
        if (auto const rule = _rules.find(key); rule != _rules.end())
            result = {rule->second, key};
    if (result.origin == "implicit default")
    {
        if (item.slot == "Head" || item.slot == "Shoulders" || item.slot == "Chest" || item.slot == "Legs")
            return {10, "default slot"};
        if (item.slot == "Back" || item.slot == "Finger")
            return {5, "default slot"};
    }
    return result;
}

unsigned ExperiencePolicy::Bonus(std::span<EquippedExperienceItem const> equippedItems) const
{
    if (_mode != ExperienceMode::Configured)
        return 0;
    unsigned total = 0;
    for (auto const& equipped : equippedItems)
        if (auto const* item = FindExperienceItem(equipped.id))
            total = std::min(_cap, total + Resolve(*item, equipped.slot).percent);
    return total;
}

std::uint32_t ExperiencePolicy::Scale(std::uint32_t base, unsigned percent)
{
    auto const scaled = std::uint64_t(base) * (100 + std::uint64_t(std::min(percent, MaximumPercent))) / 100;
    return static_cast<std::uint32_t>(std::min<std::uint64_t>(scaled, std::numeric_limits<std::uint32_t>::max()));
}
}
