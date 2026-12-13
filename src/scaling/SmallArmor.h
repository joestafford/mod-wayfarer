#pragma once

#include "scaling/EquipmentScaling.h"

#include <map>
#include <span>

namespace wayfarer
{
struct SmallArmorItem
{
    unsigned item;
    unsigned source;
    unsigned display;
    unsigned material;
    unsigned slot;
    unsigned distribution;
    unsigned mask;
    const char* name;
};

std::span<SmallArmorItem const> SmallArmorItems();
SmallArmorItem const* FindSmallArmor(unsigned item);
std::map<unsigned, StatCurve> SmallArmorCurves(unsigned multiplier, std::span<SmallArmorItem const> items = SmallArmorItems());
}
