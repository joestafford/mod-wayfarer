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
echo "C++ configuration, scaling, vendor availability, economy and shield policy tests passed."
python3 -m unittest discover -s tests/integration -v
