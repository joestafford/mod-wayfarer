#pragma once

#include <algorithm>
#include <optional>
#include <utility>
#include <string>
#include <string_view>
#include <vector>

namespace wayfarer
{
// Presentation only. Inventory, scaling and eligibility are resolved upstream.
struct Dialogue
{
    std::string heading;
    std::string introduction;
    std::vector<std::string> information;

    bool separateSections = false;

    std::optional<std::string> NativeBody() const
    {
        std::string body;
        auto append = [&body](std::string_view line)
        {
            if (line.empty())
                return true;
            auto const separator = body.empty() ? 0u : 1u;
            if (line.find('\0') != std::string_view::npos || body.size() + separator + line.size() > 1024)
                return false;
            if (separator)
                body += '\n';
            body += line;
            return true;
        };
        if (!append(heading) || !append(introduction))
            return std::nullopt;
        if (separateSections && !body.empty() && !information.empty())
            body += '\n';
        for (auto const& line : information)
            if (!append(line))
                return std::nullopt;
        return body.empty() ? std::nullopt : std::optional{std::move(body)};
    }
};

struct DialogueSection
{
    std::string title;
    std::vector<std::string> lines;
};

inline void AddDialogueSection(std::vector<DialogueSection>& pages, std::string_view title,
    std::vector<std::string> const& lines)
{
    constexpr std::size_t linesPerPage = 6;
    for (std::size_t offset = 0; offset < lines.size(); offset += linesPerPage)
    {
        auto const end = std::min(offset + linesPerPage, lines.size());
        pages.push_back({std::string(title), {lines.begin() + offset, lines.begin() + end}});
    }
}
}
