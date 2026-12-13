#include "scaling/AttributeScaling.h"

#include <cassert>
#include <stdexcept>

using namespace wayfarer;

int main()
{
    auto const profiles = AttributeProfiles({});
    auto const scaled = AttributeProfiles({{910830, 1500}, {910834, 0}});
    assert(profiles.size() == 5);
    assert(profiles.at(910830).Evaluate(80).front().value == 35);
    assert(scaled.at(910830).Evaluate(80).front().value == 53);
    for (auto const value : scaled.at(910834).Evaluate(80))
        assert(value.value == 0);

    for (auto const& [entry, profile] : profiles)
    {
        assert(FindAttributeItem(entry) && !FindSmallArmor(entry));
        std::map<Attribute, int> totals;
        for (int level = 1; level <= 80; ++level)
        {
            for (auto const& contribution : profile.Evaluate(level))
                totals[contribution.type] += static_cast<int>(contribution.value);
            for (auto const& contribution : profile.Evaluate(level))
                totals[contribution.type] -= static_cast<int>(contribution.value);
        }
        for (auto const& [type, value] : totals)
            assert(value == 0);
    }

    auto reject = [](auto call)
    {
        try { call(); }
        catch (std::invalid_argument const&) { return; }
        assert(false);
    };
    reject([] { AttributeProfiles({{910800, 1000}}); });
    reject([] { AttributeProfiles({{910830, 2001}}); });
    reject([] { AttributeProfile(StatCurve({{1, 1}}, 1, 1), {{Attribute::Defense, 4000, 1000}}); });
    reject([] { AttributeProfile(StatCurve({{1, 1}}, 1, 1),
        {{Attribute::Defense, 5000, 1000}, {Attribute::Defense, 5000, 1000}}); });
    reject([] { AttributeProfile(StatCurve({{1, 1}}, 1, 1), {{static_cast<Attribute>(999), 10000, 1000}}); });
    reject([] { AttributeProfile(StatCurve({{1, 1}}, 1, 1), {{Attribute::Defense, 10000, 0}}); });
}
