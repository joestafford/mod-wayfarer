#pragma once

#include <cstdint>

namespace wayfarer
{
// Payloads stay in the player's native gossip menu. The client sends only
// the selected row ID; the core resolves these fields from the current page.
struct GossipSelection
{
    static constexpr std::uint32_t EntryMask = (1u << 20) - 1;
    std::uint32_t action;
    std::uint32_t entry;
    std::uint32_t level;

    constexpr std::uint32_t Encode() const { return (action << 27) | (level << 20) | entry; }

    static constexpr GossipSelection Decode(std::uint32_t packed)
    {
        return {packed >> 27, packed & EntryMask, (packed >> 20) & 0x7f};
    }

    static constexpr std::uint32_t NextPageId(std::uint32_t previous)
    {
        return ((previous & 0x00ffffffu) + 1u) & 0x00ffffffu;
    }

    static constexpr std::uint32_t RowId(std::uint32_t page, std::uint32_t row)
    {
        return page * 32 + row;
    }
};
}
