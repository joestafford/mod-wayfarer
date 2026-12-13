#include "merchants/Availability.h"

#include <array>
#include <cassert>
#include <ranges>

using namespace wayfarer;

Availability Load(Availability::Settings const& values)
{
    std::vector<std::string> errors;
    auto policy = Availability::Load(values, Capability::Enhanced, errors);
    assert(policy && errors.empty());
    return *policy;
}

int main()
{
    std::vector<std::string> capabilityErrors;
    auto standard = Availability::Load({}, Capability::Standard, capabilityErrors);
    assert(standard && !standard->DiagnosticOnly());
    auto const disabledKey = "Wayfarer.Heirlooms.Expanded.Enable";
    assert(!Availability::Load({{disabledKey, "0"}}, Capability::Standard, capabilityErrors));
    assert(capabilityErrors.size() == 1);
    capabilityErrors.clear();
    auto diagnostic = Availability::Load({{disabledKey, "0"}, {"Wayfarer.Availability.DiagnosticOnly", "1"}},
        Capability::Standard, capabilityErrors);
    assert(diagnostic && diagnostic->DiagnosticOnly());
    assert(!diagnostic->Resolve(900001, {900001, 910750, 0}).allowed);
    auto defaults = Load({});
    assert(Merchants().size() == 5 && Offers().size() == 311 && ValidRegistry(Offers()));

    OfferKey const bracers{900001, 910800, 0};
    assert(defaults.Resolve(900001, bracers).allowed);
    assert(!FindOffer({900001, 910800, 1}));
    assert(!Load({{"Wayfarer.Heirlooms.Category.Wrists.Enable", "0"}}).Resolve(900001, bracers).allowed);
    assert(!Load({{"Wayfarer.Inventory.Item.910800.Enable", "0"}}).Resolve(900001, bracers).allowed);
    auto override = Load({{"Wayfarer.Heirlooms.Category.Wrists.Enable", "0"},
        {"Wayfarer.Inventory.Offer.900001.910800.0.Enable", "1"}});
    assert(override.Resolve(900001, bracers).allowed);
    auto merchantClosed = Load({{"Wayfarer.Merchants.Legacies.Enable", "0"},
        {"Wayfarer.Inventory.Offer.900001.910800.0.Enable", "1"}});
    assert(!merchantClosed.Resolve(900001, bracers).allowed);
    std::array<std::ptrdiff_t, 5> const counts{71, 37, 31, 101, 71};
    for (std::size_t i = 0; i < counts.size(); ++i)
    {
        auto const id = Merchants()[i].id;
        assert(defaults.MerchantStatus(id).allowed);
        assert(std::ranges::count_if(Offers(), [id](auto const& row) { return row.key.merchant == id; }) == counts[i]);
        std::string const key = "Wayfarer.Merchants." + std::string(Merchants()[i].key) + ".Enable";
        auto const disabled = Load({{key, "0"}});
        for (auto const& offer : Offers())
            assert(disabled.Resolve(offer.key.merchant, offer.key).allowed == (offer.key.merchant != id));
    }

    unsigned custom = 0;
    for (auto const& offer : Offers())
    {
        assert(FindOffer(offer.key) == &offer && !offer.category.empty());
        assert(defaults.Resolve(offer.key.merchant, offer.key).allowed);
        custom += offer.custom;
    }
    assert(custom == 33);

    OfferKey const tome{900001, 910750, 0};
    OfferKey const otherTome{900001, 910751, 0};
    OfferKey const native{900001, 44102, 0};
    auto allows = [](Availability const& policy, OfferKey key) { return policy.Resolve(key.merchant, key).allowed; };
    for (auto const* key : {"Wayfarer.Enable", "Wayfarer.Merchants.Enable", "Wayfarer.Merchants.Legacies.Enable",
        "Wayfarer.Heirlooms.Enable", "Wayfarer.Heirlooms.Expanded.Enable"})
    {
        auto policy = Load({{key, "0"}, {"Wayfarer.Inventory.Offer.900001.910750.0.Enable", "1"}});
        assert(!allows(policy, tome));
        assert(policy.Resolve(1, {1, 910750, 0}).allowed);
    }

    auto collection = Load({{"Wayfarer.Heirlooms.Native.Enable", "0"}});
    assert(!allows(collection, native) && allows(collection, tome));
    assert(!allows(Load({{"Wayfarer.Heirlooms.Category.Offhands.Enable", "0"}}), tome));
    assert(allows(Load({{"Wayfarer.Merchants.Quartermaster.Enable", "0"}}), tome));
    assert(!allows(Load({{"Wayfarer.Merchants.Quartermaster.Category.Potions.Enable", "0"}}), {900002, 118, 0}));

    auto policy = Load({{"Wayfarer.Heirlooms.Category.Offhands.Enable", "0"},
        {"Wayfarer.Inventory.Item.910750.Enable", "1"}, {"Wayfarer.Inventory.Offer.900001.910750.0.Enable", "0"}});
    assert(!allows(policy, tome) && !allows(policy, otherTome));
    assert(allows(Load({{"Wayfarer.Heirlooms.Category.Offhands.Enable", "0"},
        {"Wayfarer.Inventory.Item.910750.Enable", "1"}}), tome));
    assert(policy.Resolve(900001, tome).reason == "offer override");
    assert(!allows(defaults, {900001, 910750, 5}));
    assert(!defaults.Resolve(900001, {1, 123, 0}).allowed);

    // Simulate a cached listing followed by a purchase checked against the
    // newly loaded policy. The offer's original key has not changed.
    auto unavailable = Load({{"Wayfarer.Inventory.Item.910750.Enable", "0"}});
    assert(allows(defaults, tome) && !allows(unavailable, tome));
    assert(allows(unavailable, otherTome));
    assert(!unavailable.Resolve(1, tome).allowed);
    assert(!allows(Availability::Rejected(), tome));
    assert(Availability::Rejected().Resolve(1, {1, 910750, 0}).allowed);

    std::array const duplicate{*FindOffer(tome), *FindOffer(tome)};
    assert(!ValidRegistry(duplicate));
    for (auto const* key : {"Wayfarer.Merchants.Unknown.Enable", "Wayfarer.Inventory.Item.910704.Enable",
        "Wayfarer.Inventory.Offer.900001.910750.5.Enable", "Wayfarer.Heirlooms.Category.Missing.Enable"})
    {
        std::vector<std::string> errors;
        assert(!Availability::Load({{key, "1"}}, Capability::Enhanced, errors) && errors.size() == 1);
    }
    std::vector<std::string> errors;
    assert(!Availability::Load({{"Wayfarer.Enable", "2"}}, Capability::Enhanced, errors) && errors.size() == 1);
    errors.clear();
    assert(!Availability::Load({{"Wayfarer.Enable", "1"}, {"Wayfarer.Enable", "0"}}, Capability::Enhanced, errors) && errors.size() == 1);
}
