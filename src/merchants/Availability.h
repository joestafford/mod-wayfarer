#pragma once

#include <compare>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace wayfarer
{
struct Merchant
{
    std::uint32_t id;
    std::string_view key;
    std::string_view name;
};

struct OfferKey
{
    std::uint32_t merchant;
    std::uint32_t item;
    std::uint32_t extendedCost;
    auto operator<=>(OfferKey const&) const = default;
};

struct Offer
{
    OfferKey key;
    std::string_view category;
    bool custom;
};

struct AvailabilityDecision
{
    bool allowed;
    std::string_view reason;
};

std::span<Merchant const> Merchants();
std::span<Offer const> Offers();
Merchant const* FindMerchant(std::uint32_t id);
Offer const* FindOffer(OfferKey key);
bool ValidRegistry(std::span<Offer const> offers);

enum class Capability { Standard, Enhanced };

class Availability
{
public:
    using Settings = std::vector<std::pair<std::string, std::string>>;
    static std::optional<Availability> Load(Settings const& settings, Capability capability, std::vector<std::string>& errors);
    static Availability Rejected();

    AvailabilityDecision SystemStatus() const;
    AvailabilityDecision MerchantStatus(std::uint32_t merchant) const;
    AvailabilityDecision Resolve(std::uint32_t physicalVendor, OfferKey key) const;
    bool DiagnosticOnly() const { return _diagnosticOnly; }
    bool Debug() const { return _debug; }

private:
    bool _valid = true;
    bool _enabled = true;
    bool _merchants = true;
    bool _heirlooms = true;
    bool _native = true;
    bool _expanded = true;
    bool _debug = false;
    bool _diagnosticOnly = false;
    std::map<std::uint32_t, bool> _merchant;
    std::map<std::pair<std::uint32_t, std::string_view>, bool> _category;
    std::map<std::uint32_t, bool> _item;
    std::map<OfferKey, bool> _offer;
};
}
