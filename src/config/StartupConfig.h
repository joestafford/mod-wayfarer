#pragma once

#include <string_view>

namespace wayfarer
{
inline bool ReadSwitch(std::string_view value, bool& result)
{
    if (value == "0" || value == "1")
    {
        result = value == "1";
        return true;
    }
    return false;
}
}
