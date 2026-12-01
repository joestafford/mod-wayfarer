#include "config/StartupConfig.h"
#include "scaling/EquipmentScaling.h"

#include <cassert>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

using namespace wayfarer;

int main()
{
    bool value = false;
    assert(ReadSwitch("1", value) && value);
    assert(!ReadSwitch("true", value) && value);
    assert(ReadSwitch("0", value) && !value);
    assert(!ReadSwitch("", value) && !value);
    assert(!ReadSwitch("2", value));

    std::vector<ScalingAnchor> const shield{
        {1, {100, 2}}, {10, {471, 10}}, {20, {613, 12}}, {30, {1031, 19}},
        {40, {1690, 29}}, {50, {1973, 36}}, {60, {3235, 70}}, {70, {5126, 134}},
        {80, {6914, 194}}
    };
    ScalingProfile const profile(shield, 1, 80);
    auto check = [](ScalingProfile const& curve, int level, EquipmentStats expected)
    {
        EquipmentStats const actual = curve.Evaluate(level);
        assert(actual.armor == expected.armor);
        assert(actual.block == expected.block);
    };
    for (auto const& anchor : shield)
        check(profile, anchor.level, anchor.stats);

    check(profile, 5, {265, 6});
    check(profile, std::numeric_limits<int>::min(), {100, 2});
    check(profile, std::numeric_limits<int>::max(), {6914, 194});
    ScalingProfile const limited(shield, 5, 75, {2000, 500});
    check(limited, 1, {530, 3});
    check(limited, 80, {12040, 82});
    for (int i = 0; i != 100; ++i)
        check(limited, 15, {1084, 6});

    check(ScalingProfile({{1, {0, 5}}, {3, {1, 2}}}, 1, 3), 2, {1, 4});
    check(ScalingProfile({{1, {0, 5}}, {3, {1, 2}}}, 1, 3, {500, 0}), 2, {0, 0});
    check(ScalingProfile({{10, {5, 2}}}, 10, 10, {1500, 1000}), 255, {8, 2});

    auto reject = [](std::vector<ScalingAnchor> anchors, int min, int max, EquipmentStats multipliers)
    {
        try
        {
            ScalingProfile invalid(anchors, min, max, multipliers);
        }
        catch (std::invalid_argument const&)
        {
            return;
        }
        assert(false);
    };
    reject({}, 1, 80, {1000, 1000});
    reject(shield, 0, 80, {1000, 1000});
    reject(shield, 10, 5, {1000, 1000});
    reject(shield, 1, 81, {1000, 1000});
    reject(shield, 1, 80, {100001, 1000});
    reject({{1, {0, 0}}, {1, {1, 1}}, {3, {2, 2}}}, 1, 3, {1000, 1000});
    reject({{1, {std::numeric_limits<std::uint32_t>::max(), 0}}}, 1, 1, {2000, 1000});
}
