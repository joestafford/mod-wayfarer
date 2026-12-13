#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
test_dir=$(mktemp -d)
trap 'rm -rf "$test_dir"' EXIT
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/foundation.cpp src/scaling/EquipmentScaling.cpp -o "$test_dir/foundation"
"$test_dir/foundation"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/availability.cpp src/merchants/Availability.cpp -o "$test_dir/availability"
"$test_dir/availability"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/economy.cpp src/economy/Economy.cpp src/merchants/Availability.cpp -o "$test_dir/economy"
"$test_dir/economy"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/shield_policy.cpp src/heirlooms/ShieldPolicy.cpp src/scaling/EquipmentScaling.cpp \
    src/merchants/Availability.cpp -o "$test_dir/shields"
"$test_dir/shields"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/experience.cpp src/experience/ExperiencePolicy.cpp -o "$test_dir/experience"
"$test_dir/experience"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/small_armor.cpp src/scaling/SmallArmor.cpp src/scaling/EquipmentScaling.cpp -o "$test_dir/small-armor"
"$test_dir/small-armor"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/attribute_scaling.cpp src/scaling/AttributeScaling.cpp src/scaling/SmallArmor.cpp src/scaling/EquipmentScaling.cpp -o "$test_dir/attributes"
"$test_dir/attributes"
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -Isrc \
    tests/unit/gear_inspector.cpp -o "$test_dir/gear-inspector"
"$test_dir/gear-inspector"
echo "C++ gear inspector, small armor, experience, configuration, scaling, vendor availability, economy and shield policy tests passed."
python3 -m unittest discover -s tests/integration -v
