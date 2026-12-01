#include "economy/Economy.h"

#include <cassert>
#include <limits>

using namespace wayfarer;

int main()
{
    OfferKey const tome{900001, 910750, 0};
    OfferKey const extraTome{900001, 910751, 0};
    OfferKey const cloak{900001, 910200, 0};
    OfferKey const potion{900002, 118, 0};
    PriceInput const native{101, 10, 2, 0.75f};
    Availability::Settings const active{{"Wayfarer.Economy.Enable", "1"},
        {"Wayfarer.Economy.Experimental", "1"}};
    auto load = [](Availability::Settings const& settings, bool supported = true)
    {
        std::vector<std::string> errors;
        auto policy = Economy::Load(settings, supported, errors);
        assert(policy && errors.empty());
        return *policy;
    };
    auto reject = [](Availability::Settings const& settings, bool supported = true)
    {
        std::vector<std::string> errors;
        assert(!Economy::Load(settings, supported, errors) && !errors.empty());
    };
    auto single = [&](std::string mode, std::string field, std::string value)
    {
        auto result = active;
        result.emplace_back("Wayfarer.Economy.Default.Mode", std::move(mode));
        result.emplace_back("Wayfarer.Economy.Default." + field, std::move(value));
        return result;
    };

    auto const defaults = load({}, false);
    for (auto const& offer : Offers())
        assert(defaults.Quote(offer.key, native).status == QuoteStatus::Native);
    assert(!defaults.Active());

    auto settings = active;
    settings.insert(settings.end(), {
        {"Wayfarer.Economy.Default.Mode", "Multiplier"},
        {"Wayfarer.Economy.Default.Multiplier", "0.50"},
        {"Wayfarer.Economy.Merchant.Legacies.Mode", "Fixed"},
        {"Wayfarer.Economy.Merchant.Legacies.Copper", "280"},
        {"Wayfarer.Economy.Category.Legacies.Offhands.Mode", "Fixed"},
        {"Wayfarer.Economy.Category.Legacies.Offhands.Copper", "240"},
        {"Wayfarer.Economy.Item.910750.Mode", "Native"},
        {"Wayfarer.Economy.Offer.900001.910750.0.Mode", "Fixed"},
        {"Wayfarer.Economy.Offer.900001.910750.0.Copper", "201"}
    });
    auto const policy = load(settings);
    auto const exact = policy.Quote(tome, native);
    assert(exact.mode == PriceMode::Fixed && exact.copper == 150 && exact.origin.starts_with("Offer."));
    assert(CheckedOrderTotal(exact.copper, 3) == 450);
    assert(policy.Quote(extraTome, native).copper == 180);
    assert(policy.Quote(cloak, native).copper == 210);
    assert(policy.Quote(potion, native).copper == 38); // 101 × 0.50 rounds to 51, then discount floors
    assert(policy.Quote({42, 910750, 0}, native).status == QuoteStatus::Native);
    assert(policy.Quote({900001, 910750, 1}, native).status == QuoteStatus::Native);
    settings.resize(settings.size() - 2);
    auto const itemQuote = load(settings).Quote(tome, native);
    assert(itemQuote.mode == PriceMode::Native && itemQuote.status == QuoteStatus::Native && itemQuote.copper == 101);

    auto freeSettings = single("Free", "ExtendedCost", "Preserve");
    auto const free = load(freeSettings);
    assert(free.Quote(tome, {102, 0, 2, 0.5f}).copper == 0);
    assert(free.Quote(tome, native).status == QuoteStatus::Denied);
    assert(free.Quote(tome, {102, 0, 2, 1, false}).status == QuoteStatus::Override);
    assert(free.Quote(tome, {102, 0, 1, 1, true, true}).status == QuoteStatus::Denied);
    reject(freeSettings, false);
    freeSettings.emplace_back("Wayfarer.Economy.DiagnosticOnly", "1");
    assert(!load(freeSettings, false).Active());

    reject(single("Free", "ExtendedCost", "Remove"));
    reject(single("Free", "ExtendedCost", "123"));
    reject(single("Fixed", "Copper", "-1"));
    reject(single("Fixed", "Copper", "0"));
    reject(single("Fixed", "Copper", "2147483647"));
    for (auto const* invalid : {"0", "NaN", "0.0001", "100.001", "1e3"})
        reject(single("Multiplier", "Multiplier", invalid));

    auto multiplied = single("Multiplier", "Multiplier", "2.125");
    multiplied.emplace_back("Wayfarer.Economy.Default.Copper", "80");
    assert(load(multiplied).Quote(tome, native).copper == 127);
    assert(load(single("Multiplier", "Multiplier", "0.001")).Quote(tome, native).status == QuoteStatus::Denied);
    auto const maximum = load(single("Multiplier", "Multiplier", "100"));
    assert(maximum.Quote(tome, {static_cast<std::int32_t>(MaxCopper), 0, 1}).status == QuoteStatus::Denied);
    assert(maximum.Quote(tome, {100, 0, 0}).status == QuoteStatus::Denied);
    assert(maximum.Quote(tome, {100, 0, 1, std::numeric_limits<float>::quiet_NaN()}).status == QuoteStatus::Denied);
    assert(!CheckedOrderTotal(MaxCopper, 2) && !CheckedOrderTotal(1, 0) && !CheckedOrderTotal(1, 256));
    assert(CheckedOrderTotal(MaxCopper, 1) == MaxCopper);
}
