#include "heirlooms/ShieldPolicy.h"

#include <cassert>
#include <cstdint>

using namespace wayfarer;

int main()
{
    StatCurve const attackPower({{1, 0}, {10, 9}, {80, 149}}, 1, 80, 1500);
    assert(attackPower.Evaluate(5) == 6 && attackPower.Evaluate(80) == 224);
    assert(Shields().size() == 4 && Offers().size() == 311);
    std::vector<std::string> errors;
    auto defaults = ShieldPolicy::Load({}, false, errors);
    assert(defaults && !defaults->Active() && errors.empty());
    assert(defaults->Evaluate(910700, 80).armor == 6914);
    assert(defaults->Evaluate(910700, 80).block == 194);
    assert(FindOffer({900001, 910700, 0}) && !FindOffer({900002, 910700, 0}));

    Availability::Settings const enabled{{"Wayfarer.Scaling.Enable", "1"},
        {"Wayfarer.Scaling.Experimental", "1"},
        {"Wayfarer.Scaling.ArmorMultiplier", "2000"},
        {"Wayfarer.Scaling.Category.Shields.ArmorMultiplier", "1700"},
        {"Wayfarer.Scaling.Profile.Shield.ArmorMultiplier", "1500"},
        {"Wayfarer.Scaling.Item.910700.ArmorMultiplier", "500"},
        {"Wayfarer.Scaling.Item.910700.MaxLevel", "70"}};
    assert(!ShieldPolicy::Load(enabled, false, errors) && !errors.empty());
    errors.clear();
    auto policy = ShieldPolicy::Load(enabled, true, errors);
    assert(policy && errors.empty() && policy->Active());
    assert(policy->Evaluate(910700, 255).armor == 2563);
    assert(policy->Evaluate(910701, 80).armor == 10371);
    assert(policy->Evaluate(910700, 70).block == 134);
    assert(policy->Origin(910700, 0) == "Item.910700.ArmorMultiplier");
    assert(policy->Origin(910701, 0) == "Profile.Shield.ArmorMultiplier");
    auto preview = enabled;
    preview.emplace_back("Wayfarer.Scaling.DiagnosticOnly", "1");
    auto diagnostic = ShieldPolicy::Load(preview, false, errors);
    assert(diagnostic && !diagnostic->Active());
    assert(diagnostic->Evaluate(910700, 70).armor == 2563);

    for (auto const& [key, value] : {
        std::pair{"Wayfarer.Scaling.ArmorMultiplier", "-1"},
        {"Wayfarer.Scaling.ArmorMultiplier", "100001"},
        {"Wayfarer.Scaling.MinLevel", "81"},
        {"Wayfarer.Scaling.Item.910704.BlockMultiplier", "1000"},
        {"Wayfarer.Scaling.Item.910700.SpellPowerMultiplier", "1000"}})
    {
        errors.clear();
        assert(!ShieldPolicy::Load({{key, value}}, true, errors) && !errors.empty());
    }

    // A simulated native modifier ledger removes the exact value it applied
    // before changing level, then applies the new value and removes it again.
    std::int64_t armor = 500, block = 10;
    for (int repetition = 0; repetition < 500; ++repetition)
    {
        for (int level : {1, 10, 20, 30, 40, 50, 60, 70, 80, 70, 60, 50, 40, 30, 20, 10, 1})
        {
            auto const add = policy->Evaluate(910700, level);
            armor += add.armor;
            block += add.block;
            auto const remove = policy->Evaluate(910700, level);
            armor -= remove.armor;
            block -= remove.block;
        }
    }
    assert(armor == 500 && block == 10);
}
