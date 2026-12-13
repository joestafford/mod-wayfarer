#include "Availability.h"
#include "config/StartupConfig.h"

#include <algorithm>
#include <charconv>
#include <ranges>
#include <set>

namespace wayfarer
{
namespace
{
constexpr Merchant Registry[]{
    {900001, "Legacies", "Keeper of Legacies"},
    {900002, "Quartermaster", "Wayfarer's Quartermaster"},
    {900003, "Artisan", "Wayfarer's Artisan"},
    {900004, "Stablekeeper", "Wayfarer's Stablekeeper"},
    {900005, "Provisioner", "Expedition Provisioner"}
};

constexpr Offer Baseline[]{
#include "BaselineOffers.inc"
};

constexpr std::uint32_t Keeper = Registry[0].id;

constexpr Offer ExperimentalShields[]{
#define WAYFARER_SHIELD(id, source, display, dist, name) {{Keeper, id, 0}, "Shields", true},
#include "heirlooms/ShieldDefinitions.inc"
#undef WAYFARER_SHIELD
};

constexpr std::string_view SmallArmorCategory(unsigned slot)
{
    switch (slot)
    {
        case 9: return "Wrists";
        case 10: return "Hands";
        case 6: return "Waist";
        case 8: return "Feet";
    }
    return {};
}

constexpr Offer ExperimentalArmor[]{
#define WAYFARER_SMALL_ARMOR(id, source, display, material, slot, dist, mask, name) \
    {{Keeper, id, 0}, SmallArmorCategory(slot), true},
#include "scaling/SmallArmorDefinitions.inc"
#undef WAYFARER_SMALL_ARMOR
};

std::optional<std::uint32_t> ParseId(std::string_view value)
{
    std::uint32_t id = 0;
    auto const [end, error] = std::from_chars(value.data(), value.data() + value.size(), id);
    if (error != std::errc{} || end != value.data() + value.size() ||
        (value.size() > 1 && value.front() == '0'))
        return std::nullopt;
    return id;
}
}

std::span<Merchant const> Merchants() { return Registry; }
std::span<Offer const> Offers() { return Baseline; }

Merchant const* FindMerchant(std::uint32_t id)
{
    auto const found = std::ranges::find(Registry, id, &Merchant::id);
    return found != std::end(Registry) ? found : nullptr;
}

Offer const* FindOffer(OfferKey key)
{
    auto const found = std::ranges::lower_bound(Baseline, key, {}, &Offer::key);
    if (found != std::end(Baseline) && found->key == key)
        return found;
    auto const shield = std::ranges::find(ExperimentalShields, key, &Offer::key);
    if (shield != std::end(ExperimentalShields))
        return shield;
    auto const armor = std::ranges::find(ExperimentalArmor, key, &Offer::key);
    return armor != std::end(ExperimentalArmor) ? armor : nullptr;
}

bool ValidRegistry(std::span<Offer const> offers)
{
    std::optional<OfferKey> previous;
    for (Offer const& offer : offers)
    {
        if (!FindMerchant(offer.key.merchant) || !offer.key.item || offer.category.empty() ||
            (previous && *previous >= offer.key))
            return false;
        previous = offer.key;
    }
    return true;
}

Availability Availability::Rejected()
{
    Availability policy;
    policy._valid = false;
    return policy;
}

std::optional<Availability> Availability::Load(Settings const& settings, Capability capability, std::vector<std::string>& errors)
{
    Availability policy;
    std::set<std::string_view> seen;
    std::vector<std::string_view> disabledSettings;
    for (auto const& [key, raw] : settings)
    {
        bool enabled = false;
        if (!seen.insert(key).second || !ReadSwitch(raw, enabled))
        {
            errors.push_back(key + " requires one value of 0 or 1");
            continue;
        }
        if (key == "Wayfarer.Availability.DiagnosticOnly")
        {
            policy._diagnosticOnly = enabled;
            continue;
        }
        if (capability == Capability::Standard && !enabled && key != "Wayfarer.Debug.Enable")
            disabledSettings.push_back(key);
        if (key == "Wayfarer.Enable") policy._enabled = enabled;
        else if (key == "Wayfarer.Merchants.Enable") policy._merchants = enabled;
        else if (key == "Wayfarer.Heirlooms.Enable") policy._heirlooms = enabled;
        else if (key == "Wayfarer.Heirlooms.Native.Enable") policy._native = enabled;
        else if (key == "Wayfarer.Heirlooms.Expanded.Enable") policy._expanded = enabled;
        else if (key == "Wayfarer.Debug.Enable") policy._debug = enabled;
        else
        {
            std::string_view path = key;
            if (path.starts_with("Wayfarer.") && path.ends_with(".Enable"))
            {
                path.remove_prefix(9);
                path.remove_suffix(7);
                bool recognized = false;

                for (auto const& merchant : Merchants())
                {
                    std::string const prefix = "Merchants." + std::string(merchant.key);
                    if (path == prefix)
                    {
                        policy._merchant.emplace(merchant.id, enabled);
                        recognized = true;
                        break;
                    }
                    std::string const categoryPrefix = (merchant.id == Keeper ? "Heirlooms" : prefix) +
                        std::string(".Category.");
                    if (!path.starts_with(categoryPrefix)) continue;
                    std::string_view const category = path.substr(categoryPrefix.size());
                    auto const found = std::ranges::find_if(Offers(), [&](Offer const& offer) {
                        return offer.key.merchant == merchant.id && offer.category == category;
                    });
                    auto const armor = std::ranges::find(ExperimentalArmor, category, &Offer::category);
                    if (found != Offers().end() || (merchant.id == Keeper &&
                        (category == "Shields" || armor != std::end(ExperimentalArmor))))
                    {
                        policy._category.emplace(std::pair{merchant.id,
                            found != Offers().end() ? found->category :
                            armor != std::end(ExperimentalArmor) ? armor->category : std::string_view("Shields")}, enabled);
                        recognized = true;
                    }
                    break;
                }
                if (recognized) continue;

                if (path.starts_with("Inventory.Item."))
                {
                    auto const id = ParseId(path.substr(15));
                    if (id && (std::ranges::any_of(Offers(), [&](Offer const& offer) { return offer.key.item == *id; }) ||
                        FindOffer({Keeper, *id, 0})))
                    {
                        policy._item.emplace(*id, enabled);
                        continue;
                    }
                }
                if (path.starts_with("Inventory.Offer."))
                {
                    path.remove_prefix(16);
                    auto const first = path.find('.');
                    auto const second = first == path.npos ? path.npos : path.find('.', first + 1);
                    if (second != path.npos)
                    {
                        auto const merchant = ParseId(path.substr(0, first));
                        auto const item = ParseId(path.substr(first + 1, second - first - 1));
                        auto const cost = ParseId(path.substr(second + 1));
                        if (merchant && item && cost && FindOffer({*merchant, *item, *cost}))
                        {
                            policy._offer.emplace(OfferKey{*merchant, *item, *cost}, enabled);
                            continue;
                        }
                    }
                }
            }
            errors.push_back(key + " is not a recognized Wayfarer setting or registered identifier");
        }
    }
    if (!policy._diagnosticOnly && errors.empty())
        for (auto const key : disabledSettings)
            errors.emplace_back(std::string(key) +
                " requires Enhanced vendor enforcement or Wayfarer.Availability.DiagnosticOnly = 1");
    if (!ValidRegistry(Offers()))
        errors.emplace_back("The offer registry contains invalid or duplicate keys");
    if (!errors.empty())
        return std::nullopt;
    return policy;
}

AvailabilityDecision Availability::SystemStatus() const
{
    if (!_valid) return {false, "startup configuration rejected"};
    if (!_enabled) return {false, "module disabled"};
    if (!_merchants) return {false, "merchant system disabled"};
    return {true, "merchant system enabled"};
}

AvailabilityDecision Availability::MerchantStatus(std::uint32_t merchant) const
{
    if (!FindMerchant(merchant)) return {true, "unmanaged vendor"};
    auto const system = SystemStatus();
    if (!system.allowed) return system;
    if (auto const it = _merchant.find(merchant); it != _merchant.end() && !it->second)
        return {false, "merchant disabled"};
    if (merchant == Keeper && !_heirlooms) return {false, "heirlooms disabled"};
    return {true, "merchant enabled"};
}

AvailabilityDecision Availability::Resolve(std::uint32_t physicalVendor, OfferKey key) const
{
    bool const managed = FindMerchant(key.merchant) != nullptr;
    if (FindMerchant(physicalVendor) && physicalVendor != key.merchant)
        return {false, "alternate inventory on managed vendor"};
    if (!managed) return {true, "unmanaged vendor"};

    auto const status = MerchantStatus(key.merchant);
    if (!status.allowed) return status;
    Offer const* offer = FindOffer(key);
    if (!offer) return {false, "unregistered offer"};
    if (key.merchant == Keeper && !(offer->custom ? _expanded : _native))
        return {false, offer->custom ? "expanded collection disabled" : "native collection disabled"};
    if (auto const it = _offer.find(key); it != _offer.end()) return {it->second, "offer override"};
    if (auto const it = _item.find(key.item); it != _item.end()) return {it->second, "item override"};
    if (auto const it = _category.find({key.merchant, offer->category}); it != _category.end())
        return {it->second, "category override"};
    return {true, "baseline default"};
}
}
