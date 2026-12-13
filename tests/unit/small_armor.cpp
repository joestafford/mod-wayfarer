#include "scaling/SmallArmor.h"

#include <array>
#include <cassert>
#include <set>

int main()
{
    using namespace wayfarer;
    auto const curves = SmallArmorCurves(1000);
    auto const half = SmallArmorCurves(500);
    std::set<unsigned> slots, materials;
    std::array<unsigned, 4> const at80{80,290,600,1200};
    unsigned index = 0;
    for (auto const& item : SmallArmorItems())
    {
        slots.insert(item.slot);
        materials.insert(item.material);
        auto const& curve = curves.at(item.item);
        if (index < at80.size())
            assert(curve.Evaluate(80) == at80[index]);
        ++index;
        assert(curve.Evaluate(99) == curve.Evaluate(80));
        assert(half.at(item.item).Evaluate(80) == (curve.Evaluate(80) + 1) / 2);
        int armor = 17;
        for (int level = 1; level < 80; ++level)
        {
            auto const oldValue = static_cast<int>(curve.Evaluate(level));
            auto const newValue = static_cast<int>(curve.Evaluate(level + 1));
            assert(newValue >= oldValue);
            armor += oldValue;
            armor -= oldValue;
            armor += newValue;
            armor -= newValue;
            assert(armor == 17);
        }
    }
    assert(index == 28);
    assert(slots.size() == 4 && materials.size() == 4);
    assert(!FindSmallArmor(910700) && !FindSmallArmor(42));
}
