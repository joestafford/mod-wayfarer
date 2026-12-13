#include "merchants/Availability.h"
#include "economy/Economy.h"
#include "heirlooms/ShieldPolicy.h"
#include "scaling/SmallArmor.h"
#include "scaling/AttributeScaling.h"
#include "config/StartupConfig.h"
#include "experience/ExperiencePolicy.h"
#include "gear/Inspector.h"
#include "gear/Dialogue.h"
#include "gear/GossipSelection.h"
#include "ScriptedGossip.h"
#include "SpellMgr.h"

#include "AccountMgr.h"
#include "Chat.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "Player.h"
#include "Creature.h"
#include "Log.h"
#include "ItemTemplate.h"
#include "Item.h"
#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "World.h"
#include "WorldSession.h"

#include <algorithm>
#include <set>
#include <stdexcept>
#include <string>

#if __has_include("EquipmentExperience.h")
#include "EquipmentExperience.h"
#include "SpellAuraEffects.h"
#endif

#if __has_include("EquipmentAttributes.h")
#include "EquipmentAttributes.h"
#endif

#if __has_include("EquipmentPreview.h")
#include "EquipmentPreview.h"
#endif

namespace
{
using namespace Acore::ChatCommands;
using namespace wayfarer;

Availability Policy = Availability::Rejected();
Economy Prices;
bool EconomyValid = true;
ShieldPolicy ShieldScaling;
ExperiencePolicy EquipmentExperience;
bool ExperienceValid = true;
#if defined(ACORE_HAS_EQUIPMENT_EXPERIENCE_HOOK) && ACORE_HAS_EQUIPMENT_EXPERIENCE_HOOK == 1
constexpr bool ExperienceCapability = true;
#else
constexpr bool ExperienceCapability = false;
#endif
bool ShieldsAcquirable = false;
std::map<unsigned, StatCurve> PrototypeArmor;
bool PrototypeGrantActive = false;
bool AttributeGrantActive = false;
std::map<unsigned, AttributeProfile> PrototypeAttributes;
std::map<unsigned, StatCurve> AttributeArmor;
constexpr std::string_view AttributePrefix = "Wayfarer.Attributes.";
#if defined(ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK) && ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK == 1
constexpr bool AttributeCapability = true;
#else
constexpr bool AttributeCapability = false;
#endif
bool SmallArmorVendorEnabled = false;
bool SmallArmorAcquirable = false;

bool MatchesSmallArmor(ItemTemplate const& item, SmallArmorItem const& definition)
{
    return item.Class == ITEM_CLASS_ARMOR && item.SubClass == definition.material &&
        item.InventoryType == definition.slot && item.DisplayInfoID == definition.display &&
        item.ScalingStatDistribution == definition.distribution && item.ScalingStatValue == definition.mask &&
        item.Armor == 1 && item.Block == 0 && item.ArmorDamageModifier == 0;
}
AttributeProfile const* ActiveAttributeProfile(ItemTemplate const& proto)
{
    auto const profile = PrototypeAttributes.find(proto.ItemId);
    auto const* definition = FindAttributeItem(proto.ItemId);
    return profile != PrototypeAttributes.end() && definition && MatchesSmallArmor(proto, *definition) ?
        &profile->second : nullptr;
}

#if defined(ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK) && ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK == 1
std::optional<Acore::EquipmentAttributes::Stats> ResolvePrototypeAttributes(
    Player const& player, ItemTemplate const& proto, uint8)
{
    auto const* profile = ActiveAttributeProfile(proto);
    if (!profile)
        return std::nullopt;

    Acore::EquipmentAttributes::Stats result{};
    unsigned index = 0;
    for (auto const& value : profile->Evaluate(player.GetLevel()))
        result[index++] = {static_cast<uint32>(value.type), static_cast<int32>(value.value)};
    return result;
}
#endif

void LoadPrototypeAttributes(Availability::Settings const& settings, unsigned armorMultiplier)
{
    bool enabled = false;
    std::map<unsigned, unsigned> overrides;
    for (auto const& [key, value] : settings)
    {
        if (!key.starts_with(AttributePrefix))
            continue;
        auto const setting = std::string_view(key).substr(AttributePrefix.size());
        if (setting == "Experimental" && ReadSwitch(value, enabled))
            continue;
        constexpr std::string_view itemPrefix = "Item.", suffix = ".Multiplier";
        if (setting.starts_with(itemPrefix) && setting.ends_with(suffix) &&
            setting.size() > itemPrefix.size() + suffix.size())
        {
            auto const id = ParseUnsigned(setting.substr(itemPrefix.size(),
                setting.size() - itemPrefix.size() - suffix.size()));
            auto const multiplier = ParseUnsigned(value);
            if (id && multiplier && overrides.emplace(*id, *multiplier).second)
                continue;
        }
        LOG_ERROR("module", "Wayfarer attributes: invalid setting {}.", key);
        return;
    }
    if (!enabled)
        return;
    if (!AttributeCapability)
    {
        LOG_ERROR("module", "Wayfarer attributes: experimental profiles require the attribute hook.");
        return;
    }
    try
    {
        auto profiles = AttributeProfiles(overrides);
        auto armor = SmallArmorCurves(armorMultiplier, AttributeItems());
        PrototypeAttributes = std::move(profiles);
        AttributeArmor = std::move(armor);
    }
    catch (std::invalid_argument const& error)
    {
        LOG_ERROR("module", "Wayfarer attributes: {}.", error.what());
    }
}

constexpr uint32 GearSageEntry = 900006;
bool InspectorEnabled = true;
bool InspectorCommands = true;
bool GearSageEnabled = false;
bool DynamicGearDialogue = false;
bool RecommendationsEnabled = true;
bool CompareEquipped = true;
bool IncludeFuture = true;
unsigned MaximumRecommendations = 5;

constexpr auto SelfSetupKey = "Wayfarer.Playtest.SelfSetupAccount";
std::string SelfSetupAccount;
uint32 SelfSetupAccountId = 0;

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
        if (FindSmallArmor(offer.item) && (inventoryEntry == 900001 || vendor->GetEntry() == 900001) && !SmallArmorAcquirable)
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

std::optional<EquipmentStats> CustomArmorAndBlock(ItemTemplate const& proto, unsigned level, uint32 block)
{
    if (auto const curve = PrototypeArmor.find(proto.ItemId); curve != PrototypeArmor.end())
        if (auto const* definition = FindSmallArmor(proto.ItemId); definition && MatchesSmallArmor(proto, *definition))
            return EquipmentStats{curve->second.Evaluate(level), block};
    if (auto const curve = AttributeArmor.find(proto.ItemId); curve != AttributeArmor.end())
        if (auto const* definition = FindAttributeItem(proto.ItemId); definition && MatchesSmallArmor(proto, *definition))
            return EquipmentStats{curve->second.Evaluate(level), block};

    if (auto const* shield = FindShield(proto.ItemId); ShieldScaling.Active() && shield && MatchesShield(proto, *shield))
        return ShieldScaling.Evaluate(shield->item, level);
    return std::nullopt;
}

#if defined(ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK) && ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK == 1
class WayfarerScalingScript final : public PlayerScript
{
public:
    WayfarerScalingScript() : PlayerScript("WayfarerScalingScript", {PLAYERHOOK_ON_ITEM_ARMOR_AND_BLOCK}) {}

    void OnPlayerItemArmorAndBlock(Player const* player, ItemTemplate const* proto, uint8,
        uint32& armor, uint32& block) override
    {
        if (auto const scaled = CustomArmorAndBlock(*proto, player->GetLevel(), block))
        {
            armor = scaled->armor;
            block = scaled->block;
        }
    }
};
#endif

constexpr bool Enhanced = CoreCapability == Capability::Enhanced;

bool EnforcementActive()
{
    return Enhanced && !Policy.DiagnosticOnly();
}

std::string_view ExperienceHand(uint8 slot)
{
    if (slot == EQUIPMENT_SLOT_MAINHAND)
        return "MainHand";
    if (slot == EQUIPMENT_SLOT_OFFHAND)
        return "OffHand";
    return {};
}

#if defined(ACORE_HAS_EQUIPMENT_EXPERIENCE_HOOK) && ACORE_HAS_EQUIPMENT_EXPERIENCE_HOOK == 1
std::optional<Acore::EquipmentExperience::Plan> ResolveEquipmentExperience(
    Player const& player, Acore::EquipmentExperience::Source)
{
    if (!EquipmentExperience.Active())
        return std::nullopt;

    std::vector<EquippedExperienceItem> equipped;
    std::vector<std::pair<ObjectGuid, uint32>> replaced;
    for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
    {
        auto const* item = player.GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        if (!item)
            continue;
        auto const* entry = FindExperienceItem(item->GetEntry());
        if (!entry)
            continue;
        if (!item->IsBroken() && player.CanUseAttackType(Player::GetAttackBySlot(slot)))
            equipped.push_back({entry->id, ExperienceHand(slot)});
        if (entry->spell && std::ranges::any_of(item->GetTemplate()->Spells, [entry](auto const& spell)
            { return spell.SpellId == static_cast<int32>(entry->spell) && spell.SpellTrigger == ITEM_SPELLTRIGGER_ON_EQUIP; }))
            replaced.emplace_back(item->GetGUID(), entry->spell);
    }
    auto const bonus = EquipmentExperience.Bonus(equipped);
    if (!bonus && replaced.empty())
        return std::nullopt;

    return Acore::EquipmentExperience::Plan{
        [caster = player.GetGUID(), replaced = std::move(replaced)](AuraEffect const* effect)
        {
            auto const* aura = effect->GetBase();
            return aura->GetCasterGUID() != caster ||
                std::ranges::find(replaced, std::pair{aura->GetCastItemGUID(), aura->GetId()}) == replaced.end();
        }, bonus
    };
}
#endif

class WayfarerWorldScript final : public WorldScript
{
public:
    WayfarerWorldScript() : WorldScript("WayfarerWorldScript", {WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP}) {}

    void OnAfterConfigLoad(bool reload) override
    {
        if (reload)
            return;

        auto readGearSwitch = [](char const* key, bool fallback)
        {
            bool enabled = false;
            if (ReadSwitch(sConfigMgr->GetOption<std::string>(key, fallback ? "1" : "0", false), enabled))
                return enabled;
            LOG_ERROR("module", "Wayfarer gear: invalid boolean {}.", key);
            return false;
        };
        InspectorEnabled = readGearSwitch("Wayfarer.GearInspector.Enable", true);
        InspectorCommands = readGearSwitch("Wayfarer.GearInspector.Commands.Enable", true);
        GearSageEnabled = readGearSwitch("Wayfarer.GearSage.Enable", false);
        DynamicGearDialogue = readGearSwitch("Wayfarer.GearSage.Dialogue.Experimental", false);
        RecommendationsEnabled = readGearSwitch("Wayfarer.GearSage.Recommendations.Enable", true);
        CompareEquipped = readGearSwitch("Wayfarer.GearSage.Recommendations.CompareEquipped", true);
        IncludeFuture = readGearSwitch("Wayfarer.GearSage.Recommendations.IncludeFutureEquipment", true);
        auto const maximum = ParseUnsigned(sConfigMgr->GetOption<std::string>(
            "Wayfarer.GearSage.Recommendations.MaximumResults", "5", false));
        MaximumRecommendations = maximum && *maximum >= 1 && *maximum <= 5 ? *maximum : 5;

        SelfSetupAccount = sConfigMgr->GetOption<std::string>(SelfSetupKey, "", false);

        bool const offersValid = ReadSwitch(
            sConfigMgr->GetOption<std::string>("Wayfarer.SmallArmor.VendorOffers", "0", false), SmallArmorVendorEnabled);
        if (!offersValid)
            LOG_ERROR("module", "Wayfarer small armor vendor configuration rejected: expected 0 or 1.");
        bool armorEnable = false;
        bool const armorSwitchValid = ReadSwitch(
            sConfigMgr->GetOption<std::string>("Wayfarer.SmallArmor.Experimental", "0", false), armorEnable);
        auto const multiplier = ParseUnsigned(
            sConfigMgr->GetOption<std::string>("Wayfarer.SmallArmor.ArmorMultiplier", "1000", false));
        if (!armorSwitchValid || !multiplier)
            LOG_ERROR("module", "Wayfarer small armor configuration rejected: expected 0/1 and an integer armor multiplier.");
        else if (armorEnable && ScalingCapability)
        {
            try
            {
                PrototypeArmor = SmallArmorCurves(*multiplier);
            }
            catch (std::invalid_argument const& error)
            {
                LOG_ERROR("module", "Wayfarer small armor: {}", error.what());
            }
        }
        else if (armorEnable)
            LOG_ERROR("module", "Wayfarer small armor requires the armor/block hook.");

        Availability::Settings values;
        auto keys = sConfigMgr->GetKeysByString("Wayfarer.");
        std::ranges::sort(keys);
        for (auto const& key : keys)
            values.emplace_back(key, sConfigMgr->GetOption<std::string>(key, "", false));

        if (multiplier && ScalingCapability)
            LoadPrototypeAttributes(values, *multiplier);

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

        std::vector<std::string> experienceErrors;
        auto experience = ExperiencePolicy::Load(values, experienceErrors, ExperienceCapability);
        ExperienceValid = experience.has_value();
        EquipmentExperience = experience.value_or(ExperiencePolicy{});
        for (auto const& error : experienceErrors)
            LOG_ERROR("module", "Wayfarer XP: {}. Native experience remains active.", error);

        std::erase_if(values, [](auto const& entry) { return entry.first.starts_with("Wayfarer.Economy.") ||
            entry.first.starts_with("Wayfarer.Scaling.") || entry.first.starts_with(ExperiencePrefix) || entry.first.starts_with("Wayfarer.SmallArmor.") || entry.first.starts_with(AttributePrefix) || entry.first.starts_with("Wayfarer.GearInspector.") ||
            entry.first.starts_with("Wayfarer.GearSage.") || entry.first == SelfSetupKey; });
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
#if defined(ACORE_HAS_EQUIPMENT_EXPERIENCE_HOOK) && ACORE_HAS_EQUIPMENT_EXPERIENCE_HOOK == 1
        if (EquipmentExperience.Active() && !Acore::EquipmentExperience::RegisterProvider(ResolveEquipmentExperience))
        {
            EquipmentExperience = ExperiencePolicy{};
            ExperienceValid = false;
            LOG_ERROR("module", "Wayfarer XP: another equipment XP provider is already registered.");
        }
#endif
        if (!SelfSetupAccount.empty())
        {
            SelfSetupAccountId = AccountMgr::GetId(SelfSetupAccount);
            if (!SelfSetupAccountId)
                LOG_ERROR("module", "Wayfarer: the configured playtest setup account does not exist.");
        }
        if (!PrototypeArmor.empty())
        {
            auto exists = WorldDatabase.Query("SELECT COUNT(*) FROM information_schema.TABLES "
                "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME='wayfarer_small_armor'");
            if (exists && exists->Fetch()[0].Get<uint64>() == 1)
            {
                auto ledger = WorldDatabase.Query("SELECT COUNT(*) FROM wayfarer_small_armor WHERE id=1 AND active=1");
                PrototypeGrantActive = ledger && ledger->Fetch()[0].Get<uint64>() == 1;
            }
        }

#if defined(ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK) && ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK == 1
        if (!PrototypeAttributes.empty())
        {
            if (!Acore::EquipmentAttributes::RegisterProvider(ResolvePrototypeAttributes))
            {
                PrototypeAttributes.clear();
                AttributeArmor.clear();
                LOG_ERROR("module", "Wayfarer attributes: another provider was registered.");
            }
            else
            {
                auto exists = WorldDatabase.Query("SELECT COUNT(*) FROM information_schema.TABLES "
                    "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME='wayfarer_attribute_prototypes'");
                if (exists && exists->Fetch()[0].Get<uint64>() == 1)
                {
                    auto ledger = WorldDatabase.Query("SELECT COUNT(*) FROM wayfarer_attribute_prototypes WHERE id=1 AND active=1");
                    AttributeGrantActive = ledger && ledger->Fetch()[0].Get<uint64>() == 1;
                }
            }
        }
#endif
        RegisterShieldOffers();
        RegisterSmallArmorOffers();
    }

private:
    void RegisterSmallArmorOffers()
    {
        if (!SmallArmorVendorEnabled || PrototypeArmor.empty() || !EnforcementActive() ||
            !Policy.MerchantStatus(900001).allowed)
            return;
        auto exists = WorldDatabase.Query("SELECT COUNT(*) FROM information_schema.TABLES "
            "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME='wayfarer_small_armor_expansion'");
        if (!exists || exists->Fetch()[0].Get<uint64>() != 1)
            return;
        auto ledger = WorldDatabase.Query("SELECT COUNT(*) FROM wayfarer_small_armor_expansion WHERE id=1 AND active=1");
        if (!ledger || ledger->Fetch()[0].Get<uint64>() != 1)
            return;
        auto const* current = sObjectMgr->GetNpcVendorItemList(900001);
        unsigned const expected = 71 + (ShieldsAcquirable ? Shields().size() : 0);
        if (!current || current->GetItemCount() != expected || expected + SmallArmorItems().size() > MAX_VENDOR_ITEMS)
            return;
        std::set<OfferKey> verified;
        for (uint32 slot = 0; slot < current->GetItemCount(); ++slot)
        {
            auto const* row = current->GetItem(slot);
            if (!row || FindSmallArmor(row->item) || (!ShieldsAcquirable && FindShield(row->item)))
                return;
            OfferKey const key{900001, row->item, row->ExtendedCost};
            if (!FindOffer(key) || !verified.insert(key).second)
                return;
        }
        for (auto const& definition : SmallArmorItems())
        {
            auto const* item = sObjectMgr->GetItemTemplate(definition.item);
            if (!item || !MatchesSmallArmor(*item, definition) ||
                !sScalingStatDistributionStore.LookupEntry(definition.distribution))
                return;
        }
        for (auto const& definition : SmallArmorItems())
            sObjectMgr->AddVendorItem(900001, definition.item, 0, 0, 0, false);
        SmallArmorAcquirable = true;
        LOG_INFO("module", "Wayfarer: {} experimental small armor offers registered.", SmallArmorItems().size());
    }

    void RegisterShieldOffers()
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

bool ExperienceStatus(ChatHandler* handler)
{
    auto const mode = EquipmentExperience.Mode();
    auto const* policy = mode == ExperienceMode::Native ? "Native" :
        mode == ExperienceMode::Disabled ? "Disabled" : "Configured";
    handler->PSendSysMessage("Wayfarer XP | runtime {} | replacement capability {} | policy {}{} | cap {}%",
        EquipmentExperience.Active() ? policy : "Native", ExperienceCapability ? "available" : "unavailable",
        ExperienceValid ? policy : "rejected", EquipmentExperience.DiagnosticOnly() ? " preview" : "",
        EquipmentExperience.Cap());
    handler->PSendSysMessage("Native item definitions: spell 57353 = 10%, spell 71354 = 5%, kill and quest auras. Live stacking and progression compatibility require gameplay validation.");
    return true;
}

bool ExperienceItemStatus(ChatHandler* handler, uint32 id)
{
    if (auto const* item = FindExperienceItem(id))
    {
        auto const contribution = EquipmentExperience.Resolve(*item);
        handler->PSendSysMessage("XP item {} | {} / {} / profile {} | baseline spell {} | item preview {}% ({})",
            id, item->category, item->slot, item->profile, item->spell, contribution.percent, contribution.origin);
    }
    else
        handler->PSendSysMessage("Item {} is outside the managed XP registry.", id);
    return true;
}

bool ExperienceEquipment(ChatHandler* handler)
{
    auto const* player = handler->getSelectedPlayerOrSelf();
    if (!player)
    {
        handler->PSendSysMessage("Select an online player or run this command in game.");
        return true;
    }

    std::vector<EquippedExperienceItem> equipped;
    for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
    {
        auto const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        if (!item || item->IsBroken())
            continue;
        auto const* entry = FindExperienceItem(item->GetEntry());
        if (!entry)
            continue;
        if (!player->CanUseAttackType(Player::GetAttackBySlot(slot)))
            continue;
        auto const hand = ExperienceHand(slot);
        equipped.push_back({entry->id, hand});
        auto const contribution = EquipmentExperience.Resolve(*entry, hand);
        handler->PSendSysMessage("Equipment slot {} | item {} | preview {}% ({})",
            slot, entry->id, contribution.percent, contribution.origin);
    }
    if (EquipmentExperience.Mode() == ExperienceMode::Configured)
        handler->PSendSysMessage("Calculated configured bonus {}% after cap. Runtime replacement {}.",
            EquipmentExperience.Bonus(equipped), EquipmentExperience.Active() ? "active" : "inactive");
    else
        handler->PSendSysMessage("Item previews do not measure active aura stacking or awarded XP.");
    return true;
}

Player* SelfSetupPlayer(ChatHandler* handler)
{
    auto* session = handler->GetSession();
    if (session && SelfSetupAccountId && session->GetAccountId() == SelfSetupAccountId)
        return session->GetPlayer();

    handler->SendSysMessage("Self setup is unavailable for this account.");
    return nullptr;
}

bool SelfMoney(ChatHandler* handler, uint32 copper)
{
    auto* player = SelfSetupPlayer(handler);
    if (!player)
        return true;

    if (!copper || copper > MAX_MONEY_AMOUNT || player->GetMoney() > MAX_MONEY_AMOUNT - copper)
    {
        handler->SendSysMessage("Specify a positive copper amount within the money cap.");
        return true;
    }

    if (player->ModifyMoney(static_cast<int32>(copper)))
        handler->PSendSysMessage("Added {} copper to your character.", copper);
    return true;
}

bool SelfLevel(ChatHandler* handler, uint32 level)
{
    auto* player = SelfSetupPlayer(handler);
    if (!player)
        return true;

    auto const maximum = std::min<uint32>(DEFAULT_MAX_LEVEL, sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL));
    if (!level || level > maximum)
    {
        handler->PSendSysMessage("Specify a character level from 1 to {}.", maximum);
        return true;
    }

    if (level != player->GetLevel())
    {
        player->GiveLevel(static_cast<uint8>(level));
        player->InitTalentForLevel();
        player->SetUInt32Value(PLAYER_XP, 0);
    }
    handler->PSendSysMessage("Your character is level {}.", player->GetLevel());
    return true;
}

bool SmallArmorStatus(ChatHandler* handler, uint32 item, uint32 level)
{
    auto const* definition = FindSmallArmor(item);
    auto const* proto = sObjectMgr->GetItemTemplate(item);
    auto const curve = PrototypeArmor.find(item);
    if (!definition || !proto || !MatchesSmallArmor(*proto, *definition) || level < 1 || level > 80)
    {
        handler->SendSysMessage("Specify an installed prototype and level 1–80.");
        return true;
    }
    auto const armor = curve == PrototypeArmor.end() ? proto->Armor : curve->second.Evaluate(level);
    handler->PSendSysMessage("Prototype {} at level {} | expected armor {} | static armor {} | DBC distribution {} mask {} | grants {}",
        item, level, armor, proto->Armor, definition->distribution, definition->mask,
        PrototypeGrantActive ? "active" : "inactive");
    auto const* distribution = sScalingStatDistributionStore.LookupEntry(definition->distribution);
    auto const* values = distribution ?
        sScalingStatValuesStore.LookupEntry(std::min(level, distribution->MaxLevel)) : nullptr;
    if (values)
    {
        auto const budget = values->getssdMultiplier(definition->mask);
        handler->PSendSysMessage("Native attribute budget {}", budget);
        for (unsigned index = 0; index < 10; ++index)
            if (distribution->StatMod[index] >= 0)
                handler->PSendSysMessage("Stat {} | expected {}", distribution->StatMod[index],
                    budget * distribution->Modifier[index] / 10000);
    }
    return true;
}

bool GrantSmallArmor(ChatHandler* handler, uint32 item)
{
    auto* player = handler->getSelectedPlayerOrSelf();
    auto const* definition = FindSmallArmor(item);
    auto const* proto = sObjectMgr->GetItemTemplate(item);
    if (!player || (item < 910804 ? !PrototypeGrantActive : !SmallArmorAcquirable) || !definition || !proto || !MatchesSmallArmor(*proto, *definition))
    {
        handler->SendSysMessage("Select a player and an active prototype.");
        return true;
    }
    if (player->AddItem(item, 1))
        handler->PSendSysMessage("Granted prototype {}.", item);
    return true;
}

bool AttributeStatus(ChatHandler* handler, uint32 item, uint32 level)
{
    auto const profile = PrototypeAttributes.find(item);
    auto const* definition = FindAttributeItem(item);
    auto const* proto = sObjectMgr->GetItemTemplate(item);
    if (!definition || !proto || !MatchesSmallArmor(*proto, *definition) ||
        profile == PrototypeAttributes.end() || level < 1 || level > 80)
    {
        handler->SendSysMessage("Specify an installed active attribute prototype and level 1–80.");
        return true;
    }

    handler->PSendSysMessage("Attribute prototype {} at level {} | expected armor {} | tooltip armor {} | grants {}",
        item, level, AttributeArmor.at(item).Evaluate(level), proto->Armor, AttributeGrantActive ? "active" : "inactive");
    for (auto const& value : profile->second.Evaluate(level))
        handler->PSendSysMessage("Stat {} | expected {}", static_cast<unsigned>(value.type), value.value);
    return true;
}

bool GrantAttributePrototype(ChatHandler* handler, uint32 item)
{
    auto* player = handler->getSelectedPlayerOrSelf();
    auto const* definition = FindAttributeItem(item);
    auto const* proto = sObjectMgr->GetItemTemplate(item);
    if (!player || !AttributeGrantActive || !definition || !proto || !MatchesSmallArmor(*proto, *definition))
    {
        handler->SendSysMessage("Select a player and an active attribute prototype.");
        return true;
    }
    if (player->AddItem(item, 1))
        handler->PSendSysMessage("Granted attribute prototype {}.", item);
    return true;
}

#include "gear/InspectorRuntime.inc"

class WayfarerCommands final : public CommandScript
{
public:
    WayfarerCommands() : CommandScript("WayfarerCommands") {}

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable const commands{
            {"equipped", EquippedGear, SEC_PLAYER, Console::No},
            {"recommend", RecommendGear, SEC_PLAYER, Console::No},
            {"inspect", InspectGear, SEC_PLAYER, Console::Yes},
            {"compare", CompareGear, SEC_PLAYER, Console::Yes},
            {"self-money", SelfMoney, SEC_PLAYER, Console::No},
            {"self-level", SelfLevel, SEC_PLAYER, Console::No},
            {"attributes", AttributeStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"attribute-grant", GrantAttributePrototype, SEC_ADMINISTRATOR, Console::No},
            {"prototype", SmallArmorStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"prototype-grant", GrantSmallArmor, SEC_ADMINISTRATOR, Console::No},
            {"status", Status, SEC_ADMINISTRATOR, Console::Yes},
            {"merchants", ListMerchants, SEC_ADMINISTRATOR, Console::Yes},
            {"inventory", Inventory, SEC_ADMINISTRATOR, Console::Yes},
            {"item", ItemStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"heirlooms", HeirloomStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"xp", ExperienceStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"xp-item", ExperienceItemStatus, SEC_ADMINISTRATOR, Console::Yes},
            {"xp-equipment", ExperienceEquipment, SEC_ADMINISTRATOR, Console::No},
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
    new WayfarerGearSage();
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
