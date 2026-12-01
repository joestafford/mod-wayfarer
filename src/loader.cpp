#include "merchants/Availability.h"
#include "economy/Economy.h"
#include "heirlooms/ShieldPolicy.h"

#include "Chat.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "Player.h"
#include "Creature.h"
#include "Log.h"
#include "ItemTemplate.h"
#include "ObjectMgr.h"
#include "ScriptMgr.h"

#include <algorithm>
#include <set>
#include <string>

namespace
{
using namespace Acore::ChatCommands;
using namespace wayfarer;

Availability Policy = Availability::Rejected();
Economy Prices;
bool EconomyValid = true;
ShieldPolicy ShieldScaling;
bool ShieldsAcquirable = false;

#if defined(ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK) && ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK == 1
constexpr bool ScalingCapability = true;
#else
constexpr bool ScalingCapability = false;
#endif

bool MatchesShield(ItemTemplate const& item, ShieldDefinition const& shield)
{
    return item.Class == ITEM_CLASS_ARMOR && item.SubClass == ITEM_SUBCLASS_ARMOR_SHIELD &&
        item.InventoryType == INVTYPE_SHIELD && item.DisplayInfoID == shield.display &&
        item.ScalingStatDistribution == shield.distribution && item.ScalingStatValue == 262144 &&
        item.Armor == 100 && item.Block == 2 && item.ArmorDamageModifier == 0;
}


#if defined(ACORE_HAS_VENDOR_GOLD_QUOTE) && ACORE_HAS_VENDOR_GOLD_QUOTE == 1
constexpr bool GoldQuoteCapability = true;
#else
constexpr bool GoldQuoteCapability = false;
#endif

PriceInput NativePrice(ItemTemplate const& item, uint32 extendedCost, float discount = 1)
{
    return {item.BuyPrice, item.SellPrice, item.BuyCount, discount,
        !extendedCost || item.HasFlag2(ITEM_FLAG2_DONT_IGNORE_BUY_PRICE),
        extendedCost && item.HasFlag(ITEM_FLAG_ITEM_PURCHASE_RECORD) && item.GetMaxStackSize() == 1};
}


#if defined(ACORE_HAS_VENDOR_OFFER_HOOK) && ACORE_HAS_VENDOR_OFFER_HOOK == 1
constexpr Capability CoreCapability = Capability::Enhanced;

class WayfarerVendorScript final : public PlayerScript
{
public:
    WayfarerVendorScript() : PlayerScript("WayfarerVendorScript", {PLAYERHOOK_CAN_ACCESS_VENDOR_OFFER}) {}

    bool OnPlayerCanAccessVendorOffer(Player const* /*player*/, Creature const* vendor, uint32 inventoryEntry,
        VendorItem const& offer) override
    {
        if (FindShield(offer.item) && (inventoryEntry == 900001 || vendor->GetEntry() == 900001) && !ShieldsAcquirable)
            return false;
        return Policy.DiagnosticOnly() || Policy.Resolve(vendor->GetEntry(), {inventoryEntry, offer.item, offer.ExtendedCost}).allowed;
    }
};
#else
constexpr Capability CoreCapability = Capability::Standard;
#endif

#if defined(ACORE_HAS_VENDOR_GOLD_QUOTE) && ACORE_HAS_VENDOR_GOLD_QUOTE == 1
class WayfarerPriceScript final : public PlayerScript
{
public:
    WayfarerPriceScript() : PlayerScript("WayfarerPriceScript", {PLAYERHOOK_GET_VENDOR_GOLD_QUOTE}) {}

    VendorGoldQuoteResult GetVendorGoldQuote(Player const* /*player*/, Creature const* vendor, uint32 inventoryEntry,
        VendorItem const& offer, ItemTemplate const& item, float discount, uint32& copper) override
    {
        OfferKey const key{inventoryEntry, offer.item, offer.ExtendedCost};
        if (!Prices.Active() || !Prices.HasOverrides() || !FindOffer(key) || Policy.DiagnosticOnly())
            return VendorGoldQuoteResult::Native;
        if (!Policy.Resolve(vendor->GetEntry(), key).allowed)
            return VendorGoldQuoteResult::Deny;
        auto const quote = Prices.Quote(key, NativePrice(item, offer.ExtendedCost, discount));
        if (quote.status == QuoteStatus::Denied)
            return VendorGoldQuoteResult::Deny;
        if (quote.status == QuoteStatus::Native)
            return VendorGoldQuoteResult::Native;
        copper = quote.copper;
        return VendorGoldQuoteResult::Override;
    }
};
#endif

#if defined(ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK) && ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK == 1
class WayfarerScalingScript final : public PlayerScript
{
public:
    WayfarerScalingScript() : PlayerScript("WayfarerScalingScript", {PLAYERHOOK_ON_ITEM_ARMOR_AND_BLOCK}) {}

    void OnPlayerItemArmorAndBlock(Player const* player, ItemTemplate const* proto, uint8 /*slot*/,
        uint32& armor, uint32& block) override
    {
        auto const* shield = FindShield(proto->ItemId);
        if (!ShieldScaling.Active() || !shield || !MatchesShield(*proto, *shield))
            return;
        auto const scaled = ShieldScaling.Evaluate(shield->item, player->GetLevel());
        armor = scaled.armor;
        block = scaled.block;
    }
};
#endif

constexpr bool Enhanced = CoreCapability == Capability::Enhanced;

bool EnforcementActive()
{
    return Enhanced && !Policy.DiagnosticOnly();
}

class WayfarerWorldScript final : public WorldScript
{
public:
    WayfarerWorldScript() : WorldScript("WayfarerWorldScript", {WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP}) {}

    void OnAfterConfigLoad(bool reload) override
    {
        if (reload)
            return;

        Availability::Settings values;
        auto keys = sConfigMgr->GetKeysByString("Wayfarer.");
        std::ranges::sort(keys);
        for (auto const& key : keys)
            values.emplace_back(key, sConfigMgr->GetOption<std::string>(key, "", false));

        std::vector<std::string> scalingErrors;
        auto scaling = ShieldPolicy::Load(values, ScalingCapability, scalingErrors);
        for (auto const& error : scalingErrors)
            LOG_ERROR("module", "Wayfarer scaling: {}. Native scaling remains in effect.", error);
        ShieldScaling = scaling.value_or(ShieldPolicy{});

        std::vector<std::string> economyErrors;
        auto economy = Economy::Load(values, GoldQuoteCapability, economyErrors);
        for (auto const& error : economyErrors)
            LOG_ERROR("module", "Wayfarer economy: {}. Correct the setting and restart.", error);
        EconomyValid = bool(economy);
        Prices = economy.value_or(Economy{});
        if (!EconomyValid)
            LOG_ERROR("module", "Wayfarer: economy configuration rejected. Native prices remain active.");

        std::erase_if(values, [](auto const& entry) { return entry.first.starts_with("Wayfarer.Economy.") ||
            entry.first.starts_with("Wayfarer.Scaling."); });
        std::vector<std::string> errors;
        auto policy = Availability::Load(values, CoreCapability, errors);
        for (auto const& error : errors)
            LOG_ERROR("module", "Wayfarer: {}. Correct the setting and restart.", error);
        if (!policy)
            LOG_ERROR("module", "Wayfarer: startup configuration rejected.");
        Policy = policy.value_or(Availability::Rejected());

        LOG_INFO("module", "Wayfarer: {} capability. Vendor enforcement {}.",
            Enhanced ? "Enhanced" : "Standard", EnforcementActive() ? "active" : "inactive");
        if (!EnforcementActive() && (!policy || Policy.DiagnosticOnly()))
            LOG_WARN("module", "Wayfarer: native vendor behavior is active.");
        if (Policy.Debug())
            LOG_INFO("module", "Wayfarer: loaded availability policy for {} registered offers.", Offers().size());
    }

    void OnStartup() override
    {
        if (!ShieldScaling.Active() || !EnforcementActive() || !Policy.MerchantStatus(900001).allowed)
            return;

        QueryResult exists = WorldDatabase.Query(
            "SELECT COUNT(*) FROM information_schema.TABLES WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME='wayfarer_shield_offer'");
        if (!exists || exists->Fetch()[0].Get<uint64>() != 1)
            return;
        QueryResult ledger = WorldDatabase.Query("SELECT item,slot,active FROM wayfarer_shield_offer ORDER BY item");
        if (!ledger || ledger->GetRowCount() != Shields().size())
            return;

        auto const* current = sObjectMgr->GetNpcVendorItemList(900001);
        if (!current || current->GetItemCount() != 71)
            return;
        std::set<OfferKey> verified;
        for (uint32 slot = 0; slot < current->GetItemCount(); ++slot)
        {
            auto const* offer = current->GetItem(slot);
            if (!offer || FindShield(offer->item) || !FindOffer({900001, offer->item, offer->ExtendedCost}) ||
                !verified.insert({900001, offer->item, offer->ExtendedCost}).second)
                return;
        }

        unsigned slot = 71;
        for (auto const& shield : Shields())
        {
            auto const* fields = ledger->Fetch();
            auto const* item = sObjectMgr->GetItemTemplate(shield.item);
            if (!item || !MatchesShield(*item, shield) ||
                !sScalingStatDistributionStore.LookupEntry(shield.distribution) ||
                fields[0].Get<uint32>() != shield.item || fields[1].Get<uint16>() != slot++ ||
                !fields[2].Get<bool>())
                return;
            ledger->NextRow();
        }

        for (auto const& shield : Shields())
            sObjectMgr->AddVendorItem(900001, shield.item, 0, 0, 0, false);
        ShieldsAcquirable = true;
        LOG_WARN("module", "Wayfarer: four experimental shield offers are registered in the vendor cache.");
    }
};

void DescribeOffer(ChatHandler* handler, Offer const& offer)
{
    auto const result = Policy.Resolve(offer.key.merchant, offer.key);
    handler->PSendSysMessage("Merchant {} item {} cost {} | {} | {} | policy {} ({})",
        offer.key.merchant, offer.key.item, offer.key.extendedCost, offer.category,
        offer.custom ? "custom / expanded" : "native", result.allowed ? "available" : "disabled", result.reason);
}

void DescribeMerchant(ChatHandler* handler, Merchant const& merchant)
{
    auto const status = Policy.MerchantStatus(merchant.id);
    unsigned total = 0;
    unsigned available = 0;
    for (auto const& offer : Offers())
    {
        if (offer.key.merchant != merchant.id) continue;
        ++total;
        available += Policy.Resolve(merchant.id, offer.key).allowed;
    }
    handler->PSendSysMessage("{} {} | {} | {} registered, {} policy available, {} policy disabled",
        merchant.id, merchant.name, status.reason, total, available, total - available);
}

bool Status(ChatHandler* handler)
{
    handler->PSendSysMessage("Wayfarer | {} | {} | {} | {} merchants | {} registered offers | restart to apply config",
        Policy.SystemStatus().reason, Enhanced ? "Enhanced" : "Standard",
        EnforcementActive() ? "enforced" : "native vendor behavior", Merchants().size(), Offers().size());
    return true;
}

bool ListMerchants(ChatHandler* handler)
{
    Status(handler);
    for (auto const& merchant : Merchants())
        DescribeMerchant(handler, merchant);
    return true;
}

bool Inventory(ChatHandler* handler, uint32 id)
{
    auto const* merchant = FindMerchant(id);
    if (!merchant)
    {
        handler->PSendSysMessage("Unknown Wayfarer merchant {}.", id);
        return true;
    }
    Status(handler);
    DescribeMerchant(handler, *merchant);
    for (auto const& offer : Offers())
        if (offer.key.merchant == id) DescribeOffer(handler, offer);
    return true;
}

bool ItemStatus(ChatHandler* handler, uint32 id)
{
    Status(handler);
    bool found = false;
    for (auto const& offer : Offers())
        if (offer.key.item == id)
        {
            DescribeOffer(handler, offer);
            found = true;
        }
    if (!found) handler->PSendSysMessage("Unknown Wayfarer item {}.", id);
    return true;
}

std::string_view EconomyState()
{
    if (!EconomyValid) return "configuration rejected; native prices";
    if (!Prices.Enabled()) return "disabled; native prices";
    if (!Prices.HasOverrides()) return "enabled; native prices";
    if (!GoldQuoteCapability || !Prices.Active() || !EnforcementActive() || !Policy.SystemStatus().allowed)
        return "diagnostic; native prices";
    return "experimental quote adapter";
}

bool EconomyStatus(ChatHandler* handler)
{
    handler->PSendSysMessage("Wayfarer economy | gold quote API {} | {} | extended costs preserved",
        GoldQuoteCapability ? "available" : "unavailable", EconomyState());
    return true;
}

bool PriceStatus(ChatHandler* handler, uint32 merchant, uint32 itemId)
{
    EconomyStatus(handler);
    auto const* item = sObjectMgr->GetItemTemplate(itemId);
    if (!item)
    {
        handler->PSendSysMessage("Item {} has no loaded template.", itemId);
        return true;
    }
    bool found = false;
    for (auto const& offer : Offers())
    {
        if (offer.key.merchant != merchant || offer.key.item != itemId) continue;
        found = true;
        auto const available = Policy.Resolve(merchant, offer.key);
        auto const quote = Prices.Quote(offer.key, NativePrice(*item, offer.key.extendedCost));
        handler->PSendSysMessage("Merchant {} item {} | {} | origin {} | native template {}c | {} per bundle | BuyCount {} | extended cost {}",
            merchant, itemId, PriceModeName(quote.mode), quote.origin, item->BuyPrice,
            quote.status == QuoteStatus::Denied ? std::string(quote.reason) : std::to_string(quote.copper) + "c",
            item->BuyCount, offer.key.extendedCost);
        handler->PSendSysMessage("Availability {} ({}) | configuration quote at 1.0 discount | native resale {}c per item",
            available.allowed ? "available" : "denied", available.reason, item->SellPrice);
    }
    if (!found) handler->PSendSysMessage("Unknown Wayfarer offer for merchant {} and item {}.", merchant, itemId);
    return true;
}

bool EconomyAudit(ChatHandler* handler)
{
    EconomyStatus(handler);
    unsigned nativeRisk = 0;
    unsigned quoteDenied = 0;
    for (auto const& offer : Offers())
    {
        auto const* item = sObjectMgr->GetItemTemplate(offer.key.item);
        if (!item) continue;
        auto const input = NativePrice(*item, offer.key.extendedCost);
        auto const native = input.requiresGold && input.nativeCopper > 0 ? uint32(input.nativeCopper) : 0;
        nativeRisk += uint64(input.sellCopper) * input.bundleSize > native;
        quoteDenied += Prices.Quote(offer.key, input).status == QuoteStatus::Denied;
    }
    handler->PSendSysMessage("At 1.0 discount | {} potential native gold resale gains | {} configured quote denials",
        nativeRisk, quoteDenied);
    return true;
}

bool HeirloomStatus(ChatHandler* handler)
{
    for (auto const& offer : Offers())
    {
        if (offer.key.merchant != 900001) continue;
        auto const* item = sObjectMgr->GetItemTemplate(offer.key.item);
        if (item)
            handler->PSendSysMessage("{} {} | {} | {} | class/subclass {}/{} | display {} | native distribution {} mask {}",
                item->ItemId, item->Name1, offer.category, offer.custom ? "legacy custom" : "native WotLK",
                item->Class, item->SubClass, item->DisplayInfoID, item->ScalingStatDistribution, item->ScalingStatValue);
    }
    return true;
}

bool ScalingStatus(ChatHandler* handler)
{
    auto const* keeper = sObjectMgr->GetNpcVendorItemList(900001);
    handler->PSendSysMessage("Wayfarer scaling | armor/block hook {} | shield profile {} | experimental offers {} | Keeper cache {}",
        ScalingCapability ? "available" : "unavailable", ShieldScaling.Active() ? "experimental" : "preview only",
        ShieldsAcquirable ? "registered" : "inactive", keeper ? keeper->GetItemCount() : 0);
    return true;
}

bool ScalingItem(ChatHandler* handler, uint32 id, uint32 level)
{
    if (!level || level > 255)
    {
        handler->PSendSysMessage("Specify a level from 1 to 255.");
        return true;
    }
    if (!FindShield(id))
    {
        auto const* item = sObjectMgr->GetItemTemplate(id);
        if (!item || !FindOffer({900001, id, 0}))
        {
            handler->PSendSysMessage("Unknown heirloom {}.", id);
            return true;
        }
        auto const* distribution = sScalingStatDistributionStore.LookupEntry(item->ScalingStatDistribution);
        uint32 const effective = distribution ? std::min(level, distribution->MaxLevel) : level;
        auto const* values = item->ScalingStatValue ? sScalingStatValuesStore.LookupEntry(effective) : nullptr;
        uint32 const armor = values ? values->getArmorMod(item->ScalingStatValue) : 0;
        handler->PSendSysMessage("Theoretical native heirloom {} | effective level {} | armor {} | block {}",
            id, effective, armor ? armor : item->Armor, item->Block);
        if (values && distribution)
        {
            for (unsigned slot = 0; slot < 10; ++slot)
                if (distribution->StatMod[slot] >= 0)
                    handler->PSendSysMessage("Stat {} value {}", distribution->StatMod[slot],
                        values->getssdMultiplier(item->ScalingStatValue) * distribution->Modifier[slot] / 10000);
            handler->PSendSysMessage("Mask spell power {} | mask DPS {}", values->getSpellBonus(item->ScalingStatValue),
                values->getDPSMod(item->ScalingStatValue));
        }
        return true;
    }
    auto const stats = ShieldScaling.Evaluate(id, static_cast<int>(level));
    handler->PSendSysMessage("Theoretical shield {} at level {} | armor {} ({}) | block {} ({}) | client tooltip can show static values",
        id, level, stats.armor, ShieldScaling.Origin(id, 0), stats.block, ShieldScaling.Origin(id, 1));
    return true;
}

class WayfarerCommands final : public CommandScript
{
public:
    WayfarerCommands() : CommandScript("WayfarerCommands") {}

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable const commands{
            {"status", Status, SEC_ADMINISTRATOR, Console::Yes},
            {"merchants", ListMerchants, SEC_ADMINISTRATOR, Console::Yes},
            {"inventory", Inventory, SEC_ADMINISTRATOR, Console::Yes},
            {"item", ItemStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"heirlooms", HeirloomStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"scaling", ScalingStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"scaling-item", ScalingItem, SEC_ADMINISTRATOR, Console::Yes},
            {"economy", EconomyStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"price", PriceStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"economy-audit", EconomyAudit, SEC_ADMINISTRATOR, Console::Yes},
        };
        static ChatCommandTable const root{{"wayfarer", commands}};
        return root;
    }
};
}

void Addmod_wayfarerScripts()
{
    new WayfarerWorldScript();
    new WayfarerCommands();
#if defined(ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK) && ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK == 1
    new WayfarerScalingScript();
#endif
#if defined(ACORE_HAS_VENDOR_GOLD_QUOTE) && ACORE_HAS_VENDOR_GOLD_QUOTE == 1
    new WayfarerPriceScript();
#endif
#if defined(ACORE_HAS_VENDOR_OFFER_HOOK) && ACORE_HAS_VENDOR_OFFER_HOOK == 1
    new WayfarerVendorScript();
#endif
}
