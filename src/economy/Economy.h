#pragma once

#include "merchants/Availability.h"

namespace wayfarer
{
inline constexpr std::uint32_t MaxCopper = 2147483646;
enum class PriceMode { Preserve, Native, Free, Fixed, Multiplier };
enum class QuoteStatus { Native, Override, Denied };

struct PriceInput
{
    std::int32_t nativeCopper;
    std::uint32_t sellCopper;
    std::uint32_t bundleSize;
    float discount = 1;
    bool requiresGold = true;
    bool refundable = false;
};

struct PriceQuote
{
    QuoteStatus status;
    std::uint32_t copper;
    PriceMode mode;
    std::string_view origin;
    std::string_view reason;
};

std::string_view PriceModeName(PriceMode mode);
std::optional<std::uint32_t> CheckedOrderTotal(std::uint32_t bundleCopper, std::uint32_t quantity);

class Economy
{
public:
    static std::optional<Economy> Load(Availability::Settings const& settings, bool quoteCapability,
        std::vector<std::string>& errors);
    PriceQuote Quote(OfferKey key, PriceInput const& input) const;
    bool Active() const { return _enabled && !_diagnostic; }
    bool HasOverrides() const { return _hasOverrides; }
    bool Enabled() const { return _enabled; }

private:
    struct Rule
    {
        PriceMode mode = PriceMode::Preserve;
        std::optional<std::uint32_t> copper;
        std::optional<std::uint32_t> multiplier;
        bool currencyPreservedExplicitly = false;
    };

    struct Resolved
    {
        Rule rule;
        std::string origin;
    };

    bool _enabled = false;
    bool _diagnostic = false;
    bool _hasOverrides = false;
    std::map<OfferKey, Resolved> _resolved;
};
}
