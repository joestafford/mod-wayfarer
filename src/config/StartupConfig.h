#pragma once

#include <charconv>
#include <optional>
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

inline std::optional<unsigned> ParseUnsigned(std::string_view value)
{
    unsigned result = 0;
    auto const [end, error] = std::from_chars(value.data(), value.data() + value.size(), result);
    if (error != std::errc{} || end != value.data() + value.size())
        return std::nullopt;
    return result;
}
}
