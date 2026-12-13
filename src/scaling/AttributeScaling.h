#pragma once

#include "scaling/SmallArmor.h"
#include <optional>

namespace wayfarer
{
// Native WotLK ItemModType values consumed by Player::_ApplyItemBonuses.
enum class Attribute : unsigned
{
    Agility = 3, Strength = 4, Intellect = 5, Spirit = 6, Stamina = 7,
    Defense = 12, Dodge = 13, Parry = 14, BlockRating = 15, SpellHit = 18,
    Hit = 31, Crit = 32, Resilience = 35, Haste = 36, Expertise = 37,
    AttackPower = 38, ManaRegen = 43, ArmorPenetration = 44, SpellPower = 45, BlockValue = 48
};

struct AttributeShare
{
    Attribute type;
    unsigned weight;   // basis points of the budget
    unsigned cost;     // thousandths of a budget unit per raw point
};

struct AttributeAmount
{
    Attribute type;
    unsigned value;
};

class AttributeProfile
{
public:
    AttributeProfile(StatCurve budget, std::vector<AttributeShare> shares);
    std::vector<AttributeAmount> Evaluate(int level) const;

private:
    StatCurve _budget;
    std::vector<AttributeShare> _shares;
};

std::span<SmallArmorItem const> AttributeItems();
SmallArmorItem const* FindAttributeItem(unsigned entry);
std::map<unsigned, AttributeProfile> AttributeProfiles(std::map<unsigned, unsigned> const& overrides);
}
