#include "experience/ExperiencePolicy.h"

#include <array>
#include <cassert>
#include <limits>

using namespace wayfarer;

int main()
{
    std::vector<std::string> errors;
    auto native = ExperiencePolicy::Load({}, errors);
    assert(native && native->Mode() == ExperienceMode::Native && errors.empty());
    assert(ExperienceItems().size() == 75);
    assert(native->Resolve(*FindExperienceItem(910000)).percent == 10);
    assert(native->Resolve(*FindExperienceItem(910400)).percent == 5);
    assert(native->Resolve(*FindExperienceItem(910700)).percent == 0);

    Availability::Settings settings{
        {"Wayfarer.Heirlooms.XP.Mode", "Configured"},
        {"Wayfarer.Heirlooms.XP.DiagnosticOnly", "1"},
        {"Wayfarer.Heirlooms.XP.DefaultBonusPercent", "2"},
        {"Wayfarer.Heirlooms.XP.Category.Expanded", "3"},
        {"Wayfarer.Heirlooms.XP.Slot.Finger", "5"},
        {"Wayfarer.Heirlooms.XP.Slot.Weapon", "4"},
        {"Wayfarer.Heirlooms.XP.Slot.OffHand", "7"},
        {"Wayfarer.Heirlooms.XP.Profile.7", "6"},
        {"Wayfarer.Heirlooms.XP.Item.910700", "0"},
        {"Wayfarer.Heirlooms.XP.MaximumBonusPercent", "15"},
    };
    auto configured = ExperiencePolicy::Load(settings, errors);
    assert(configured && configured->DiagnosticOnly());
    assert(configured->Resolve(*FindExperienceItem(910700)).origin == "Item.910700");
    assert(configured->Resolve(*FindExperienceItem(910300)).percent == 3);
    assert(configured->Resolve(*FindExperienceItem(910400)).origin == "Slot.Finger");
    assert(configured->Resolve(*FindExperienceItem(910701)).percent == 7);
    assert(configured->Resolve(*FindExperienceItem(910201)).origin == "Profile.7");
    std::array<EquippedExperienceItem, 5> equipment{{{910400, {}}, {910400, {}}, {910701, {}}, {910700, {}}, {42, {}}}};
    assert(configured->Bonus(std::span(equipment).first(2)) == 10);
    assert(configured->Bonus(equipment) == 15);
    assert(ExperiencePolicy::Scale(0, 55) == 0);
    assert(ExperiencePolicy::Scale(99, 55) == 153);
    assert(ExperiencePolicy::Scale(100, 55) == 155);
    auto const max = std::numeric_limits<std::uint32_t>::max();
    assert(ExperiencePolicy::Scale(max, 100) == max);

    Availability::Settings runtimeSettings{{"Wayfarer.Heirlooms.XP.Mode", "Configured"}};
    auto runtime = ExperiencePolicy::Load(runtimeSettings, errors, true);
    assert(runtime && runtime->Active());
    std::array<EquippedExperienceItem, 8> full{{{910000, {}}, {42949, {}}, {48685, {}}, {910100, {}},
        {910200, {}}, {910400, {}}, {910401, {}}, {910700, {}}}};
    assert(runtime->Bonus(full) == 55);
    assert(runtime->Bonus(std::span(full).subspan(5, 2)) == 10);
    assert(runtime->Resolve(*FindExperienceItem(910700)).percent == 0);
    runtimeSettings.emplace_back("Wayfarer.Heirlooms.XP.MaximumBonusPercent", "15");
    runtimeSettings.emplace_back("Wayfarer.Heirlooms.XP.Item.910000", "8");
    auto capped = ExperiencePolicy::Load(runtimeSettings, errors, true);
    assert(capped && capped->Bonus(full) == 15);
    assert(capped->Bonus(std::span(full).first(1)) == 8);
    runtimeSettings[0].second = "Disabled";
    auto runtimeDisabled = ExperiencePolicy::Load(runtimeSettings, errors, true);
    assert(runtimeDisabled && runtimeDisabled->Active() && runtimeDisabled->Bonus(full) == 0);
    assert(!configured->Active());

    settings[0].second = "Disabled";
    auto disabled = ExperiencePolicy::Load(settings, errors);
    assert(disabled && disabled->Resolve(*FindExperienceItem(910000)).percent == 0 && disabled->Bonus(equipment) == 0);
    settings[1].second = "0";
    assert(!ExperiencePolicy::Load(settings, errors));
    errors.clear();
    settings.emplace_back("Wayfarer.Heirlooms.XP.Slot.Head", "-1");
    settings.emplace_back("Wayfarer.Heirlooms.XP.Item.42", "10");
    settings.emplace_back("Wayfarer.Heirlooms.XP.MaximumBonusPercent", "101");
    assert(!ExperiencePolicy::Load(settings, errors) && errors.size() == 4);
}
