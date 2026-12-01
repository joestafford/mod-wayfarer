#include "Economy.h"
#include "config/StartupConfig.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <set>

namespace wayfarer
{
namespace
{
constexpr std::string_view Prefix = "Wayfarer.Economy.";
constexpr std::uint32_t Scale = 1000;
constexpr std::uint32_t MaximumMultiplier = 100 * Scale;

std::optional<std::uint32_t> ParseInteger(std::string_view text)
{
    std::uint32_t value = 0;
    auto const [end, code] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (code != std::errc{} || end != text.data() + text.size())
        return std::nullopt;
    return value;
}

std::optional<std::uint32_t> ParseMultiplier(std::string_view text)
{
    auto const dot = text.find('.');
    auto whole = ParseInteger(text.substr(0, dot));
    if (!whole || *whole > 100)
        return std::nullopt;

    std::uint32_t fraction = 0;
    if (dot != text.npos)
    {
        auto digits = text.substr(dot + 1);
        if (digits.empty() || digits.size() > 3)
            return std::nullopt;
        auto parsed = ParseInteger(digits);
        if (!parsed)
            return std::nullopt;
        fraction = *parsed;
        for (auto width = digits.size(); width < 3; ++width)
            fraction *= 10;
    }
    std::uint32_t const value = *whole * Scale + fraction;
    return value > 0 && value <= MaximumMultiplier ? std::optional{value} : std::nullopt;
}

auto Selectors(Offer const& offer)
{
    auto const merchant = std::string(FindMerchant(offer.key.merchant)->key);
    auto const item = std::to_string(offer.key.item);
    return std::array{
        "Offer." + std::to_string(offer.key.merchant) + "." + item + "." + std::to_string(offer.key.extendedCost),
        "Item." + item,
        "Category." + merchant + "." + std::string(offer.category),
        "Merchant." + merchant,
        std::string("Default"),
    };
}
}

std::string_view PriceModeName(PriceMode mode)
{
    switch (mode)
    {
        case PriceMode::Preserve: return "Preserve";
        case PriceMode::Native: return "Native";
        case PriceMode::Free: return "Free";
        case PriceMode::Fixed: return "Fixed";
        case PriceMode::Multiplier: return "Multiplier";
    }
    return "Unknown";
}

std::optional<std::uint32_t> CheckedOrderTotal(std::uint32_t copper, std::uint32_t quantity)
{
    std::uint64_t const total = std::uint64_t(copper) * quantity;
    if (!quantity || quantity > 255 || total > MaxCopper)
        return std::nullopt;
    return static_cast<std::uint32_t>(total);
}

std::optional<Economy> Economy::Load(Availability::Settings const& settings, bool quoteCapability,
    std::vector<std::string>& errors)
{
    Economy policy;
    bool experimental = false;
    std::set<std::string> validSelectors;
    for (Offer const& offer : Offers())
        for (auto const& selector : Selectors(offer))
            validSelectors.insert(selector);

    struct ParsedRule
    {
        Rule rule;
        bool hasMode = false;
    };
    std::map<std::string, ParsedRule> rules;
    std::set<std::string_view> seen;
    for (auto const& [key, value] : settings)
    {
        if (!key.starts_with(Prefix)) continue;
        auto const setting = std::string_view(key).substr(Prefix.size());
        if (!seen.insert(key).second)
        {
            errors.push_back(key + " is duplicated");
            continue;
        }
        if (setting == "Enable" || setting == "DiagnosticOnly" || setting == "Experimental")
        {
            bool& flag = setting == "Enable" ? policy._enabled :
                (setting == "DiagnosticOnly" ? policy._diagnostic : experimental);
            if (!ReadSwitch(value, flag)) errors.push_back(key + " must be 0 or 1");
            continue;
        }
        auto const separator = setting.rfind('.');
        if (separator == setting.npos || !validSelectors.contains(std::string(setting.substr(0, separator))))
        {
            errors.push_back(key + " uses an unknown pricing scope");
            continue;
        }
        auto& parsed = rules[std::string(setting.substr(0, separator))];
        auto const field = setting.substr(separator + 1);
        if (field == "Mode")
        {
            for (PriceMode mode : {PriceMode::Preserve, PriceMode::Native, PriceMode::Free,
                PriceMode::Fixed, PriceMode::Multiplier})
                if (PriceModeName(mode) == value)
                {
                    parsed.rule.mode = mode;
                    parsed.hasMode = true;
                    break;
                }
            if (parsed.hasMode) continue;
        }
        else if (field == "Copper")
        {
            parsed.rule.copper = ParseInteger(value);
            if (parsed.rule.copper && *parsed.rule.copper > 0 && *parsed.rule.copper <= MaxCopper) continue;
        }
        else if (field == "Multiplier")
        {
            parsed.rule.multiplier = ParseMultiplier(value);
            if (parsed.rule.multiplier) continue;
        }
        else if (field == "ExtendedCost" && value == "Preserve")
        {
            parsed.rule.currencyPreservedExplicitly = true;
            continue;
        }
        errors.push_back(key + " has an invalid or unsupported setting");
    }

    for (auto const& [scope, parsed] : rules)
    {
        auto const& rule = parsed.rule;
        if (!parsed.hasMode ||
            (rule.mode == PriceMode::Free && !rule.currencyPreservedExplicitly) ||
            (rule.mode == PriceMode::Fixed && !rule.copper) ||
            (rule.mode == PriceMode::Multiplier && !rule.multiplier) ||
            (rule.copper && rule.mode != PriceMode::Fixed && rule.mode != PriceMode::Multiplier) ||
            (rule.multiplier && rule.mode != PriceMode::Multiplier))
            errors.push_back(std::string(Prefix) + scope + " has incomplete or incompatible price fields");

        bool const custom = rule.mode != PriceMode::Preserve && rule.mode != PriceMode::Native;
        if (custom && policy.Active() && (!quoteCapability || !experimental))
            errors.push_back(std::string(Prefix) + scope + " requires the gold quote hook and explicit Experimental = 1, or DiagnosticOnly = 1");
    }
    if (!errors.empty()) return std::nullopt;
    if (!policy._enabled) return policy;

    for (Offer const& offer : Offers())
        for (auto const& selector : Selectors(offer))
            if (auto const it = rules.find(selector); it != rules.end())
            {
                PriceMode const mode = it->second.rule.mode;
                policy._hasOverrides |= mode != PriceMode::Native && mode != PriceMode::Preserve;
                policy._resolved.emplace(offer.key, Resolved{it->second.rule, selector});
                break;
            }
    return policy;
}

PriceQuote Economy::Quote(OfferKey key, PriceInput const& input) const
{
    std::uint32_t const native = input.requiresGold && input.nativeCopper > 0 ?
        static_cast<std::uint32_t>(input.nativeCopper) : 0;
    auto const found = _resolved.find(key);
    if (found == _resolved.end())
        return {QuoteStatus::Native, native, PriceMode::Preserve, "baseline", "native transaction"};

    auto const& [rule, origin] = found->second;
    if (rule.mode == PriceMode::Preserve || rule.mode == PriceMode::Native)
        return {QuoteStatus::Native, native, rule.mode, origin, "native transaction"};

    auto reject = [&](std::string_view reason) {
        return PriceQuote{QuoteStatus::Denied, 0, rule.mode, origin, reason};
    };
    if (!input.bundleSize || input.nativeCopper < 0 || !std::isfinite(input.discount) ||
        input.discount <= 0 || input.discount > 1)
        return reject("invalid native price, bundle or discount");
    if (input.refundable)
        return reject("refundable offer requires native pricing");

    std::uint64_t base = 0;
    if (rule.mode == PriceMode::Fixed)
        base = *rule.copper;
    else if (rule.mode == PriceMode::Multiplier)
        base = (std::uint64_t(rule.copper.value_or(native)) * *rule.multiplier + Scale / 2) / Scale;
    if (base > MaxCopper)
        return reject("price exceeds copper limit");
    auto const discounted = static_cast<std::uint32_t>(std::floor(static_cast<double>(base) * input.discount));
    if (!discounted && rule.mode != PriceMode::Free && rule.copper.value_or(native) > 0)
        return reject("positive price rounded to zero; use explicit Free");
    if (std::uint64_t(input.sellCopper) * input.bundleSize > discounted)
        return reject("vendor resale would exceed gold charged");

    return {QuoteStatus::Override, discounted, rule.mode, origin, "configured copper per bundle"};
}
}
