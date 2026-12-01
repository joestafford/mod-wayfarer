#include "ShieldPolicy.h"
#include "config/StartupConfig.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <set>
#include <stdexcept>

namespace wayfarer
{
namespace
{
constexpr ShieldDefinition Definitions[]{
#define WAYFARER_SHIELD(id, source, display, dist, name) {id, source, display, dist, name},
#include "ShieldDefinitions.inc"
#undef WAYFARER_SHIELD
};
constexpr std::array Fields{"ArmorMultiplier", "BlockMultiplier", "MinLevel", "MaxLevel"};
constexpr std::string_view Prefix = "Wayfarer.Scaling.";

std::optional<unsigned> ParseUnsigned(std::string_view value)
{
    unsigned result = 0;
    auto const [end, error] = std::from_chars(value.data(), value.data() + value.size(), result);
    if (error != std::errc{} || end != value.data() + value.size())
        return std::nullopt;
    return result;
}

auto Scopes(ShieldDefinition const& shield)
{
    return std::array{
        std::string{},
        std::string("Category.Shields."),
        std::string("Profile.Shield."),
        "Item." + std::to_string(shield.item) + "."
    };
}
}

std::span<ShieldDefinition const> Shields() { return Definitions; }

ShieldDefinition const* FindShield(std::uint32_t item)
{
    auto const found = std::ranges::find(Definitions, item, &ShieldDefinition::item);
    return found == std::end(Definitions) ? nullptr : found;
}

std::optional<ShieldPolicy> ShieldPolicy::Load(Availability::Settings const& settings, bool scalingCapability,
    std::vector<std::string>& errors)
{
    ShieldPolicy policy;
    bool enabled = false, diagnostic = false, experimental = false;
    std::set<std::string> recognized;
    std::map<std::string, unsigned> values;
    std::set<std::string> seen;
    for (auto const& shield : Shields())
        for (auto const& scope : Scopes(shield))
            for (auto const* field : Fields)
                recognized.insert(scope + field);

    for (auto const& [key, value] : settings)
    {
        if (!key.starts_with(Prefix)) continue;
        if (!seen.insert(key).second)
        {
            errors.push_back(key + " is duplicated");
            continue;
        }
        auto const name = key.substr(Prefix.size());
        if (name == "Enable" || name == "DiagnosticOnly" || name == "Experimental")
        {
            bool& flag = name == "Enable" ? enabled : (name == "Experimental" ? experimental : diagnostic);
            if (!ReadSwitch(value, flag))
                errors.push_back(key + " must be 0 or 1");
        }
        else if (auto parsed = ParseUnsigned(value); recognized.contains(name) && parsed)
        {
            values.emplace(name, *parsed);
        }
        else
            errors.push_back(key + " requires a supported shield field and a nonnegative integer");
    }
    if (enabled && !diagnostic && (!scalingCapability || !experimental))
        errors.emplace_back("Wayfarer.Scaling.Enable requires the armor/block hook and Experimental = 1, or DiagnosticOnly = 1");

    for (auto const& shield : Shields())
    {
        std::array<unsigned, 4> selected{1000, 1000, 1, 80};
        for (auto const& scope : Scopes(shield))
            for (unsigned index = 0; index < Fields.size(); ++index)
            {
                auto const name = scope + Fields[index];
                if (auto const found = values.find(name); found != values.end())
                {
                    selected[index] = found->second;
                    policy._origins[{shield.item, index}] = name;
                }
            }

        if (selected[2] > 80 || selected[3] > 80)
        {
            errors.emplace_back("Shield scaling level bounds must lie between 1 and 80");
            continue;
        }
        try
        {
            policy._profiles.emplace(shield.item, ScalingProfile(
                {{1,{100,2}}, {10,{471,10}}, {20,{613,12}}, {30,{1031,19}}, {40,{1690,29}},
                 {50,{1973,36}}, {60,{3235,70}}, {70,{5126,134}}, {80,{6914,194}}},
                static_cast<int>(selected[2]), static_cast<int>(selected[3]), {selected[0], selected[1]}));
        }
        catch (std::invalid_argument const& error)
        {
            errors.push_back("Shield " + std::to_string(shield.item) + " " + error.what());
        }
    }
    if (!errors.empty()) return std::nullopt;
    policy._active = enabled && !diagnostic;
    return policy;
}

EquipmentStats ShieldPolicy::Evaluate(std::uint32_t item, int level) const
{
    auto const found = _profiles.find(item);
    return found == _profiles.end() ? EquipmentStats{100, 2} : found->second.Evaluate(level);
}

std::string_view ShieldPolicy::Origin(std::uint32_t item, unsigned field) const
{
    auto const found = _origins.find({item, field});
    return found == _origins.end() ? std::string_view("profile default") : std::string_view(found->second);
}
}
