// Included by the module loader alongside the shared startup policy and runtime resolvers.
GearValues CalculateGear(ItemTemplate const& item, uint32 level)
{
    GearValues result;
    auto const* distribution = sScalingStatDistributionStore.LookupEntry(item.ScalingStatDistribution);
    if (distribution)
        result.levelCap = distribution->MaxLevel;
    auto const* values = item.ScalingStatValue ?
        sScalingStatValuesStore.LookupEntry(distribution ? std::min(level, distribution->MaxLevel) : level) : nullptr;
    if (auto const* profile = ActiveAttributeProfile(item))
    {
        result.custom = true;
        result.levelCap = 80;
        for (auto const& amount : profile->Evaluate(level))
            if (amount.value)
                result.attributes.emplace(static_cast<unsigned>(amount.type), amount.value);
    }
#if __has_include("EquipmentPreview.h")
    else if (values && distribution)
    {
        for (unsigned slot = 0; slot < MAX_ITEM_PROTO_STATS; ++slot)
            if (distribution->StatMod[slot] >= 0)
                result.attributes[distribution->StatMod[slot]] +=
                    Acore::EquipmentPreview::NativeStat(*values, item.ScalingStatValue, *distribution, slot);
        if (auto const spellPower = values->getSpellBonus(item.ScalingStatValue))
            result.attributes[ITEM_MOD_SPELL_POWER] += spellPower;
    }
#endif
    else if (item.ScalingStatValue)
        result.attributesKnown = false;
    else
        for (unsigned slot = 0; slot < item.StatsCount; ++slot)
            result.attributes[item.ItemStat[slot].ItemStatType] += item.ItemStat[slot].ItemStatValue;

    auto const armor = values ? values->getArmorMod(item.ScalingStatValue) : 0;
    if (item.ArmorDamageModifier == 0)
        result.armor = armor ? armor : item.Armor;
    if (item.InventoryType == INVTYPE_SHIELD)
        result.block = item.Block;
    if (auto const custom = CustomArmorAndBlock(item, level, item.Block))
    {
        result.custom = true;
        result.levelCap = 80;
        result.armor = custom->armor;
        if (result.block)
            result.block = custom->block;
    }

    if (item.Class == ITEM_CLASS_WEAPON)
    {
        result.delay = item.Delay;
        // The template damage is authoritative for static weapons before player-specific hooks.
        if (!item.ScalingStatValue)
            result.damage = std::pair{item.Damage[0].DamageMin, item.Damage[0].DamageMax};
#if __has_include("EquipmentPreview.h")
        else if (values)
            result.damage = Acore::EquipmentPreview::NativeWeaponDamage(*values, item.ScalingStatValue,
                item.ScalingStatValue, item.Delay).value_or(std::pair{item.Damage[0].DamageMin, item.Damage[0].DamageMax});
#endif
    }
    if (auto const* entry = FindExperienceItem(item.ItemId))
    {
        // A weapon can be subject to an equipped-hand override.
        if (!EquipmentExperience.Active() || entry->slot != "Weapon")
            result.xp = (EquipmentExperience.Active() ? EquipmentExperience : ExperiencePolicy{}).Resolve(*entry).percent;
    }
    else if (FindAttributeItem(item.ItemId) || FindSmallArmor(item.ItemId))
        result.xp = 0;
    return result;
}

std::string_view GearStatName(unsigned type)
{
    switch (type)
    {
        case 3: return "Agility";
        case 4: return "Strength";
        case 5: return "Intellect";
        case 6: return "Spirit";
        case 7: return "Stamina";
        case 12: return "Defense rating";
        case 13: return "Dodge rating";
        case 14: return "Parry rating";
        case 15: return "Block rating";
        case 18: return "Spell hit rating";
        case 31: return "Hit rating";
        case 32: return "Critical strike rating";
        case 35: return "Resilience rating";
        case 36: return "Haste rating";
        case 37: return "Expertise rating";
        case 38: return "Attack power";
        case 43: return "MP5";
        case 44: return "Armor penetration rating";
        case 45: return "Spell power";
        case 48: return "Block value";
        default: return "Native stat";
    }
}

std::optional<OfferKey> GearOffer(uint32 id)
{
    // The Keeper is the only equipment collection merchant. Use its live cache and offer policy.
    auto const* vendor = sObjectMgr->GetNpcVendorItemList(900001);
    if (!vendor || FindAttributeItem(id))
        return std::nullopt;
    for (unsigned slot = 0; slot < vendor->GetItemCount(); ++slot)
    {
        auto const* item = vendor->GetItem(slot);
        if (!item || item->item != id)
            continue;
        OfferKey const key{900001, id, item->ExtendedCost};
        if ((!Policy.DiagnosticOnly() && !Policy.Resolve(900001, key).allowed) ||
            (!FindOffer(key) && !FindSmallArmor(id) && !FindShield(id)))
            continue;
        return key;
    }
    return std::nullopt;
}

bool VisibleGear(Player const* player, uint32 id)
{
    auto const* proto = sObjectMgr->GetItemTemplate(id);
    if (!proto || !proto->InventoryType)
        return false;
    bool const admin = !player || player->GetSession()->GetSecurity() >= SEC_ADMINISTRATOR;
    if (FindAttributeItem(id))
        return admin;
    if (!FindExperienceItem(id) && !FindSmallArmor(id) && !FindShield(id))
        return false;
    return admin || GearOffer(id).has_value() || player->GetItemCount(id, true) != 0;
}

bool GearProficient(Player const& player, ItemTemplate const& item)
{
    if (item.SubClass >= 32)
        return false;
    if (item.Class == ITEM_CLASS_WEAPON)
        return player.GetWeaponProficiency() & (1u << item.SubClass);
    if (item.Class == ITEM_CLASS_ARMOR && item.SubClass != ITEM_SUBCLASS_ARMOR_MISC && item.InventoryType != INVTYPE_CLOAK)
        return player.GetArmorProficiency() & (1u << item.SubClass);
    return true;
}

std::string_view GearEligibility(Player const& player, ItemTemplate const& item)
{
    if (!GearProficient(player, item))
        return "proficiency required";
    auto const result = player.CanUseItem(&item);
    if (result == EQUIP_ERR_CANT_EQUIP_LEVEL_I)
        return "future level";
    return result == EQUIP_ERR_OK ? "meets item requirements; check slot conflicts" : "item requirements not met";
}

template<class Output>
void ShowGear(Output& chat, Player const* player, ItemTemplate const& item, uint32 level)
{
    auto const profile = CalculateGear(item, level);
    chat.PSendSysMessage("{} [{}] | level {} preview | slot {} | quality {} | class/subclass {}/{}",
        item.Name1, item.ItemId, level, item.InventoryType, item.Quality, item.Class, item.SubClass);
    chat.PSendSysMessage("Required level {} | class mask {} | display {} | DBC profile {} | {}",
        item.RequiredLevel, item.AllowableClass, item.DisplayInfoID, item.ScalingStatDistribution,
        profile.custom ? "custom server scaling; tooltip may differ" : "native template/DBC; instance modifiers excluded");
    if (profile.levelCap)
        chat.PSendSysMessage("Scaling cap {}", profile.levelCap);
    if (player)
        chat.PSendSysMessage("At your current level: {}", GearEligibility(*player, item));
    if (auto const offer = GearOffer(item.ItemId))
        chat.PSendSysMessage("Keeper of Legacies | extended cost {} | vendor and purchase checks apply", offer->extendedCost);
    else
        chat.SendSysMessage(FindAttributeItem(item.ItemId) ? "Experimental; administrator grant only when active." : "No active Wayfarer offer.");

    if (auto const* source = FindAttributeItem(item.ItemId))
        chat.PSendSysMessage("Appearance source {}", source->source);
    else if (auto const* source = FindSmallArmor(item.ItemId))
        chat.PSendSysMessage("Appearance source {}", source->source);
    if (profile.armor)
        chat.PSendSysMessage("Armor {}", *profile.armor);
    if (profile.block)
        chat.PSendSysMessage("Shield block value {}", *profile.block);
    if (profile.xp)
        chat.PSendSysMessage("Item XP contribution {}% before other items and caps", *profile.xp);
    if (profile.delay)
        chat.PSendSysMessage("Weapon speed {} ms; first damage range {}", profile.delay,
            profile.damage ? Acore::StringFormat("{}–{}", profile.damage->first, profile.damage->second) : "indeterminate");
    if (!profile.attributesKnown)
        chat.SendSysMessage("Effective attributes indeterminate for this DBC combination.");
    for (auto const& [type, value] : profile.attributes)
        if (value)
            chat.PSendSysMessage("{} [{}]: {}", GearStatName(type), type, value);
    for (auto const& effect : item.Spells)
        if (effect.SpellId > 0)
            chat.PSendSysMessage("Template spell {} (trigger {})", effect.SpellId, effect.SpellTrigger);
}

bool InspectGear(ChatHandler* chat, uint32 id, Optional<uint32> level)
{
    auto const* player = chat->GetSession() ? chat->GetSession()->GetPlayer() : nullptr;
    if (!InspectorEnabled || !InspectorCommands || !VisibleGear(player, id))
    {
        chat->SendSysMessage("Gear inspection unavailable for this item.");
        return true;
    }
    auto const at = level.value_or(player ? player->GetLevel() : 80);
    if (at < 1 || at > 80)
        chat->SendSysMessage("Specify a level from 1 to 80.");
    else
        ShowGear(*chat, player, *sObjectMgr->GetItemTemplate(id), at);
    return true;
}

template<class Output>
void ShowGearDelta(Output& chat, ItemTemplate const& from, ItemTemplate const& to, unsigned level)
{
    auto const a = CalculateGear(from, level);
    auto const b = CalculateGear(to, level);
    chat.PSendSysMessage("{} → {} at level {}{}", from.Name1, to.Name1, level,
        from.InventoryType != to.InventoryType ? " | different inventory types; check replacement slot" : "");
    if (a.armor && b.armor)
        chat.PSendSysMessage("Armor {} → {}", *a.armor, *b.armor);
    if (a.block && b.block)
        chat.PSendSysMessage("Shield block {} → {}", *a.block, *b.block);
    if (a.xp && b.xp)
        chat.PSendSysMessage("Item XP {}% → {}% before caps", *a.xp, *b.xp);
    if (a.delay && b.delay)
        chat.PSendSysMessage("Weapon speed {} → {} ms", a.delay, b.delay);
    if (a.damage && b.damage)
        chat.PSendSysMessage("First weapon damage range {}–{} → {}–{}", a.damage->first, a.damage->second,
            b.damage->first, b.damage->second);
    if (auto const changes = GearAttributeChanges(a, b))
    {
        for (auto const& [type, value] : *changes)
            if (value)
                chat.PSendSysMessage("{} [{}] change {:+}", GearStatName(type), type, value);
    }
    else
        chat.SendSysMessage("Attribute change indeterminate.");
}

bool CompareGear(ChatHandler* chat, uint32 a, uint32 b, Optional<uint32> level)
{
    auto const* player = chat->GetSession() ? chat->GetSession()->GetPlayer() : nullptr;
    auto const at = level.value_or(player ? player->GetLevel() : 80);
    if (!InspectorEnabled || !InspectorCommands || !VisibleGear(player, a) || !VisibleGear(player, b) || !at || at > 80)
        chat->SendSysMessage("Gear comparison unavailable. Use visible item entries and a level from 1 to 80.");
    else
    {
        auto const& from = *sObjectMgr->GetItemTemplate(a);
        auto const& to = *sObjectMgr->GetItemTemplate(b);
        ShowGearDelta(*chat, from, to, at);
        if (player)
            chat->PSendSysMessage("Current eligibility: {} → {}", GearEligibility(*player, from), GearEligibility(*player, to));
    }
    return true;
}

void ShowEquippedGear(ChatHandler& chat, Player const& player)
{
    chat.SendSysMessage("Managed equipment; use .wayfarer inspect <entry> for its raw contribution.");
    for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
        if (auto const* item = player.GetItemByPos(INVENTORY_SLOT_BAG_0, slot); item && VisibleGear(&player, item->GetEntry()))
            chat.PSendSysMessage("Slot {}: {} [{}]{}", slot, item->GetTemplate()->Name1, item->GetEntry(),
                item->IsBroken() ? " (broken)" : "");
}

bool EquippedGear(ChatHandler* chat)
{
    if (InspectorEnabled && InspectorCommands)
        ShowEquippedGear(*chat, *chat->GetSession()->GetPlayer());
    else
        chat->SendSysMessage("Gear inspection is disabled.");
    return true;
}

std::optional<uint8> RecommendedSlot(unsigned type)
{
    switch (type)
    {
        case INVTYPE_HEAD: return EQUIPMENT_SLOT_HEAD;
        case INVTYPE_SHOULDERS: return EQUIPMENT_SLOT_SHOULDERS;
        case INVTYPE_CHEST: case INVTYPE_ROBE: return EQUIPMENT_SLOT_CHEST;
        case INVTYPE_WAIST: return EQUIPMENT_SLOT_WAIST;
        case INVTYPE_LEGS: return EQUIPMENT_SLOT_LEGS;
        case INVTYPE_FEET: return EQUIPMENT_SLOT_FEET;
        case INVTYPE_WRISTS: return EQUIPMENT_SLOT_WRISTS;
        case INVTYPE_HANDS: return EQUIPMENT_SLOT_HANDS;
        case INVTYPE_CLOAK: return EQUIPMENT_SLOT_BACK;
        default: return std::nullopt;
    }
}

struct GearCandidate
{
    unsigned relevance;
    uint32 entry;
    uint32 level;
    uint8 slot;
};

std::vector<GearCandidate> FindGear(Player const& player, unsigned priority, unsigned filter)
{
    std::vector<GearCandidate> candidates;
    std::set<uint32> seen;
    auto const* vendor = sObjectMgr->GetNpcVendorItemList(900001);
    if (!vendor)
        return candidates;
    for (unsigned index = 0; index < vendor->GetItemCount(); ++index)
    {
        auto const* offer = vendor->GetItem(index);
        if (!offer || !seen.insert(offer->item).second || !GearOffer(offer->item))
            continue;
        auto const* item = sObjectMgr->GetItemTemplate(offer->item);
        if (!item || item->HasFlag(ITEM_FLAG_UNIQUE_EQUIPPABLE) || item->ItemLimitCategory)
            continue;
        auto const slot = RecommendedSlot(item->InventoryType);
        if (!slot || (filter && *slot + 1u != filter) || !GearProficient(player, *item))
            continue;
        if (auto const* current = player.GetItemByPos(INVENTORY_SLOT_BAG_0, *slot);
            current && current->GetEntry() == item->ItemId)
            continue;
        auto const eligibility = player.CanUseItem(item);
        bool const future = eligibility == EQUIP_ERR_CANT_EQUIP_LEVEL_I;
        if (eligibility != EQUIP_ERR_OK && (!IncludeFuture || !future || item->HolidayId || item->RequiredLevel > 80))
            continue;
        unsigned const level = future ? item->RequiredLevel : player.GetLevel();
        auto const relevance = GearRelevance(CalculateGear(*item, level), priority);
        if (relevance)
            candidates.push_back({relevance, item->ItemId, level, *slot});
    }
    std::ranges::sort(candidates, [&player](auto const& a, auto const& b)
    {
        return std::tuple{a.level > player.GetLevel(), -static_cast<int>(a.relevance), a.entry} <
            std::tuple{b.level > player.GetLevel(), -static_cast<int>(b.relevance), b.entry};
    });
    if (candidates.size() > MaximumRecommendations)
        candidates.resize(MaximumRecommendations);
    return candidates;
}

std::string CandidateReason(GearCandidate const& choice, unsigned priority)
{
    auto const& item = *sObjectMgr->GetItemTemplate(choice.entry);
    auto const values = CalculateGear(item, choice.level);
    std::string why;
    for (auto type : GearPriorities[priority].attributes)
        if (type && values.attributes.contains(type) && values.attributes.at(type) > 0)
            why += Acore::StringFormat("{}{} {}", why.empty() ? "" : ", ", values.attributes.at(type), GearStatName(type));
    if (why.empty() && values.xp)
        why = Acore::StringFormat("{}% item XP", *values.xp);
    return why;
}

void ExplainCandidate(ChatHandler& chat, Player const& player, GearCandidate const& choice, unsigned priority)
{
    auto const& item = *sObjectMgr->GetItemTemplate(choice.entry);
    auto const why = CandidateReason(choice, priority);
    chat.PSendSysMessage("{} [{}] | {} | {} | Keeper of Legacies",
        item.Name1, item.ItemId, why, choice.level > player.GetLevel() ?
        Acore::StringFormat("future, level {}", choice.level) : "meets current item requirements");
    if (auto const* current = player.GetItemByPos(INVENTORY_SLOT_BAG_0, choice.slot); current && CompareEquipped)
        ShowGearDelta(chat, *current->GetTemplate(), item, choice.level);
    else
        chat.SendSysMessage("Check other stats and effects before replacing equipment.");
}

bool RecommendGear(ChatHandler* chat, Optional<std::string_view> priority, Optional<uint32> slot)
{
    if (!InspectorEnabled || !InspectorCommands || !RecommendationsEnabled)
    {
        chat->SendSysMessage("Gear recommendations are disabled.");
        return true;
    }
    auto const found = std::ranges::find(GearPriorities, priority.value_or(""), &GearPriority::name);
    if (found == GearPriorities.end() || slot.value_or(0) > EQUIPMENT_SLOT_END)
    {
        chat->SendSysMessage("Use .wayfarer recommend <survival|threat|feral|ranged|casting|sustain|hybrid|pvp|mitigation|leveling> [equipment slot + 1].");
        return true;
    }
    auto const& player = *chat->GetSession()->GetPlayer();
    unsigned const index = std::distance(GearPriorities.begin(), found);
    auto const choices = FindGear(player, index, slot.value_or(0));
    if (choices.empty())
        chat->SendSysMessage("No available single-slot armor in this catalog matches your selected priorities and requirements.");
    for (auto const& choice : choices)
        ExplainCandidate(*chat, player, choice, index);
    return true;
}

struct SageRows
{
    std::vector<std::string> lines;
    void SendSysMessage(std::string_view line) { lines.emplace_back(line); }

    template<class... Args>
    void PSendSysMessage(char const* format, Args&&... args)
    {
        lines.push_back(Acore::StringFormat(format, std::forward<Args>(args)...));
    }
};

class WayfarerGearSage final : public CreatureScript
{
    enum Action : uint32 { Main, Priorities, Equipped, Slots, Scaling, Farewell, Recommendations,
        Browse, Inspect, Compare, PreviewLevels, Report };
    static constexpr unsigned PageSize = 6;

    struct Conversation
    {
        Player& player;
        Creature& sage;
        GossipMenu& menu;
        uint32 base;
        Dialogue dialogue;

        struct Option
        {
            std::string text;
            Action action;
            uint32 context;
            uint32 entry;
            uint32 level;
        };
        std::vector<Option> options;

        Conversation(Player& owner, Creature& npc)
            : player(owner), sage(npc), menu(owner.PlayerTalkClass->GetGossipMenu()),
              base(GossipSelection::NextPageId(menu.GetMenuId()))
        {
            ClearGossipMenuFor(&player);
            menu.SetMenuId(base);
        }

        // Actions and context live only in this player's current native gossip menu.
        void Add(std::string const& text, Action action, uint32 context = 0, uint32 entry = 0, uint32 level = 0)
        {
            options.push_back({text, action, context, entry, level});
        }

        void Info(std::string text) { dialogue.information.push_back(std::move(text)); }

        void Finish()
        {
            auto addOption = [this](std::string const& text, Action action, uint32 context, uint32 entry, uint32 level)
            {
                menu.AddMenuItem(GossipSelection::RowId(base, menu.GetMenuItemCount()), 0, text, context,
                    GossipSelection{uint32(action), entry, level}.Encode(), "", 0);
            };
            for (auto const& option : options)
                addOption(option.text, option.action, option.context, option.entry, option.level);
#if defined(ACORE_HAS_DYNAMIC_NPC_DIALOGUE) && ACORE_HAS_DYNAMIC_NPC_DIALOGUE == 1
            if (DynamicGearDialogue)
                if (auto const body = dialogue.NativeBody(); body &&
                    player.PlayerTalkClass->SendDynamicGossipMenu(sage.GetGUID(), *body))
                    return;
#endif
            // Native fallback uses labeled rows. A click reopens the same page.
            Action const current = fallback.action;
            auto append = [&](std::string const& text)
            {
                if (!text.empty())
                    addOption("— " + text, current, fallback.context, fallback.entry, fallback.level);
            };
            append(dialogue.heading);
            append(dialogue.introduction);
            for (auto const& text : dialogue.information)
                append(text);
            SendGossipMenuFor(&player, DEFAULT_GOSSIP_MESSAGE, &sage);
        }

        Option fallback{"", Main, 0, 0, 0};
    };

    static bool Enabled(Creature const& creature)
    {
        return InspectorEnabled && GearSageEnabled && creature.GetEntry() == GearSageEntry;
    }

    // Context preserves the list origin, priority or slot, list page and detail page.
    static uint32 Context(Action origin, unsigned selection = 0, unsigned listPage = 0, unsigned detailPage = 0)
    {
        return (uint32(origin) << 24) | (selection << 16) | (listPage << 8) | detailPage;
    }

    static std::string_view SlotName(unsigned slot)
    {
        constexpr std::array<std::string_view, EQUIPMENT_SLOT_END> names{
            "Head", "Neck", "Shoulders", "Shirt", "Chest", "Waist", "Legs", "Feet", "Wrists", "Hands",
            "Ring", "Ring", "Trinket", "Trinket", "Back", "Main hand", "Off hand", "Ranged", "Tabard"};
        return slot < names.size() ? names[slot] : "Gear";
    }

    static void Home(Conversation& page)
    {
        page.dialogue.introduction = "There are many paths to greatness, traveler. Tell me of yours.";
        if (RecommendationsEnabled)
            page.Add("Help me find equipment for my playstyle.", Priorities);
        page.Add("Inspect my equipped equipment.", Equipped);
        page.Add("Discover available armor by slot.", Slots);
        page.Add("Explain scaling and tooltips.", Scaling);
    }

    static void BrowsePage(Conversation& page, unsigned slot, unsigned listPage)
    {
        std::vector<uint32> entries;
        std::set<uint32> seen;
        auto const* vendor = sObjectMgr->GetNpcVendorItemList(900001);
        for (unsigned i = 0; vendor && i < vendor->GetItemCount(); ++i)
        {
            auto const* offer = vendor->GetItem(i);
            auto const* proto = offer ? sObjectMgr->GetItemTemplate(offer->item) : nullptr;
            if (proto && RecommendedSlot(proto->InventoryType) == slot && GearOffer(proto->ItemId) &&
                seen.insert(proto->ItemId).second)
                entries.push_back(proto->ItemId);
        }
        if (entries.empty())
            page.Info("The Consortium has no active offers for this slot.");
        else
        {
            listPage = std::min<unsigned>(listPage, (entries.size() - 1) / PageSize);
            auto const context = Context(Browse, slot, listPage);
            for (unsigned i = listPage * PageSize; i < entries.size() && i < (listPage + 1) * PageSize; ++i)
                page.Add(sObjectMgr->GetItemTemplate(entries[i])->Name1, Inspect, context, entries[i]);
            if (listPage)
                page.Add("Previous page", Browse, Context(Browse, slot, listPage - 1));
            if ((listPage + 1) * PageSize < entries.size())
                page.Add("Next page", Browse, Context(Browse, slot, listPage + 1));
        }
        page.Add("Choose another equipment slot", Slots);
    }

    static std::string Classification(ItemTemplate const& item)
    {
        if (item.Class == ITEM_CLASS_WEAPON)
            return "Weapon";
        if (item.InventoryType == INVTYPE_SHIELD)
            return "Shield";
        if (item.Class == ITEM_CLASS_ARMOR)
        {
            switch (item.SubClass)
            {
                case ITEM_SUBCLASS_ARMOR_CLOTH: return "Cloth armor";
                case ITEM_SUBCLASS_ARMOR_LEATHER: return "Leather armor";
                case ITEM_SUBCLASS_ARMOR_MAIL: return "Mail armor";
                case ITEM_SUBCLASS_ARMOR_PLATE: return "Plate armor";
                default: break;
            }
        }
        return "Equipment";
    }

    static std::vector<DialogueSection> InspectionSections(Player const& player, ItemTemplate const& item,
        unsigned level, bool broken, std::optional<GearCandidate> const& recommended, unsigned priority)
    {
        std::vector<DialogueSection> pages;
        auto const values = CalculateGear(item, level);
        auto const slot = RecommendedSlot(item.InventoryType);
        std::vector<std::string> identity{slot ? Acore::StringFormat("{} / {}", Classification(item), SlotName(*slot)) :
            Classification(item), Acore::StringFormat("Character level: {}. Preview level: {}.", player.GetLevel(), level)};
        if (values.levelCap)
            identity.push_back(Acore::StringFormat("Scaling cap: level {}.", values.levelCap));
        if (broken)
            identity.emplace_back("Broken. Preview values describe the intact item.");
        AddDialogueSection(pages, "Equipment", identity);

        SageRows stats;
        if (values.armor && *values.armor)
            stats.PSendSysMessage("Armor: {}", *values.armor);
        if (values.block)
            stats.PSendSysMessage("Shield block value: {}", *values.block);
        for (auto const& [type, value] : values.attributes)
            if (value)
                stats.PSendSysMessage("{}: {:+}", GearStatName(type), value);
        if (!values.attributesKnown)
            stats.SendSysMessage("Some attributes cannot be determined.");
        if (values.damage)
            stats.PSendSysMessage("Weapon damage: {} to {}", values.damage->first, values.damage->second);
        if (values.delay)
            stats.PSendSysMessage("Weapon speed: {} ms", values.delay);
        AddDialogueSection(pages, "Effective attributes", stats.lines);

        SageRows effects;
        for (auto const& effect : item.Spells)
            if (effect.SpellId > 0)
                effects.PSendSysMessage("Item effect: spell {}", effect.SpellId);
        if (values.xp)
            effects.PSendSysMessage("Item experience bonus: {}% before other items and caps.", *values.xp);
        AddDialogueSection(pages, "Effects and progression", effects.lines);

        SageRows assessment;
        if (recommended)
            assessment.PSendSysMessage("For your chosen path: {}.", CandidateReason(*recommended, priority));
        if (values.custom)
            assessment.SendSysMessage("This item uses custom scaling. The native tooltip may differ.");
        AddDialogueSection(pages, "The Sage's assessment", assessment.lines);

        SageRows availability;
        availability.PSendSysMessage("Current eligibility: {}.", GearEligibility(player, item));
        if (item.RequiredLevel > player.GetLevel())
            availability.PSendSysMessage("Required level: {}. Other requirements still apply.", item.RequiredLevel);
        if (GearOffer(item.ItemId))
            availability.SendSysMessage("Offered by the Keeper of Legacies. Purchase conditions apply.");
        else
            availability.SendSysMessage("No active Wayfarer offer.");
        AddDialogueSection(pages, "Availability", availability.lines);
        return pages;
    }

    static std::vector<DialogueSection> ComparisonSections(Player const& player, ItemTemplate const& from,
        ItemTemplate const& to, unsigned level)
    {
        auto const a = CalculateGear(from, level);
        auto const b = CalculateGear(to, level);
        std::vector<DialogueSection> pages;
        AddDialogueSection(pages, "Equipment comparison", {
            Acore::StringFormat("Currently equipped: {}", from.Name1),
            Acore::StringFormat("Suggested alternative: {}", to.Name1),
            Acore::StringFormat("Compared at level {}", level)});
        SageRows gains, losses, other;
        if (auto const changes = GearAttributeChanges(a, b))
            for (auto const& [type, value] : *changes)
                if (value)
                    (value > 0 ? gains : losses).PSendSysMessage("{}: {:+}", GearStatName(type), value);
        AddDialogueSection(pages, "Attribute increases", gains.lines);
        AddDialogueSection(pages, "Attribute decreases", losses.lines);
        if (a.armor && b.armor && a.armor != b.armor)
            other.PSendSysMessage("Armor: {} to {}", *a.armor, *b.armor);
        if (a.block && b.block && a.block != b.block)
            other.PSendSysMessage("Shield block: {} to {}", *a.block, *b.block);
        if (a.xp && b.xp && a.xp != b.xp)
            other.PSendSysMessage("Item experience: {}% to {}% before caps", *a.xp, *b.xp);
        if (!a.attributesKnown || !b.attributesKnown)
            other.SendSysMessage("Some attribute changes cannot be determined.");
        other.PSendSysMessage("Suggested item's current eligibility: {}.", GearEligibility(player, to));
        other.SendSysMessage("Weigh these changes against what matters to your path.");
        AddDialogueSection(pages, "Other considerations", other.lines);
        return pages;
    }

    static void ItemPage(Conversation& page, Action action, uint32 context, uint32 entry, uint32 level)
    {
        auto const origin = Action(context >> 24);
        unsigned const selection = (context >> 16) & 0xff;
        auto const* item = sObjectMgr->GetItemTemplate(entry);
        // This is deliberately stricter than the GM console/command view.
        if (!item || FindAttributeItem(entry) || !VisibleGear(&page.player, entry) || level > 80 ||
            (origin != Equipped && origin != Browse && origin != Recommendations) ||
            (origin != Equipped && !GearOffer(entry)))
        {
            page.Info("That equipment is no longer available for this conversation.");
            return;
        }
        bool broken = false;
        std::optional<GearCandidate> recommended;
        if (origin == Recommendations)
        {
            if (RecommendationsEnabled && selection < GearPriorities.size())
            {
                auto const choices = FindGear(page.player, selection, 0);
                if (auto const choice = std::ranges::find(choices, entry, &GearCandidate::entry); choice != choices.end())
                    recommended = *choice;
            }
            if (!recommended)
            {
                page.Info("Your options have changed.");
                page.Add("Return to your recommendations", Recommendations, context);
                return;
            }
        }
        if (origin == Equipped)
        {
            auto const* equipped = selection < EQUIPMENT_SLOT_END ?
                page.player.GetItemByPos(INVENTORY_SLOT_BAG_0, selection) : nullptr;
            if (!equipped || equipped->GetEntry() != entry)
            {
                page.Info("That equipment slot has changed.");
                page.Add("Return to equipped gear", Equipped);
                return;
            }
            broken = equipped->IsBroken();
        }
        if (!level)
            level = recommended ? recommended->level : std::clamp<uint32>(page.player.GetLevel(), 1, 80);

        auto const* current = recommended && CompareEquipped ?
            page.player.GetItemByPos(INVENTORY_SLOT_BAG_0, recommended->slot) : nullptr;
        auto const listContext = context & ~0xffu;
        if (action == PreviewLevels)
        {
            page.dialogue.heading = item->Name1;
            page.dialogue.introduction = Acore::StringFormat("Your level is {}. Choose a level to preview.", page.player.GetLevel());
            for (unsigned anchor : {1, 10, 20, 30, 40, 50, 60, 70, 80})
                page.Add(Acore::StringFormat("Preview at level {}", anchor), Inspect, listContext, entry, anchor);
            page.Add("Back to item details", Inspect, listContext, entry, level);
            return;
        }

        if (action == Report)
        {
            ChatHandler chat(page.player.GetSession());
            ShowGear(chat, &page.player, *item, level);
            page.Info("Detailed report sent to chat.");
            action = Inspect;
        }
        auto const sections = action == Compare && current ?
            ComparisonSections(page.player, *current->GetTemplate(), *item, level) :
            InspectionSections(page.player, *item, level, broken, recommended, selection);
        page.fallback = {"", action, context, entry, level};
        unsigned const detailPage = std::min<unsigned>(context & 0xff, sections.size() - 1);
        auto const& section = sections[detailPage];
        page.dialogue.heading = item->Name1;
        page.dialogue.introduction = Acore::StringFormat("{} ({}/{})", section.title, detailPage + 1, sections.size());
        page.dialogue.separateSections = true;
        for (auto const& line : section.lines)
            page.Info(line);
        if (detailPage)
            page.Add("Previous page", action, listContext | (detailPage - 1), entry, level);
        if (detailPage + 1 < sections.size())
            page.Add("Next page", action, listContext | (detailPage + 1), entry, level);
        if (action == Compare)
            page.Add("Back to item details", Inspect, listContext, entry, level);
        else
        {
            if (current)
                page.Add("Compare with my equipped item", Compare, listContext, entry, level);
            page.Add("Preview another level", PreviewLevels, listContext, entry, level);
            if (InspectorCommands)
                page.Add("Send a detailed report to chat", Report, listContext, entry, level);
        }
        page.Add("Back to equipment list", origin, listContext);
    }

public:
    WayfarerGearSage() : CreatureScript("wayfarer_gear_sage") {}

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (!Enabled(*creature))
        {
            CloseGossipMenuFor(player);
            return true;
        }
        Conversation page(*player, *creature);
        Home(page);
        page.Add("Farewell. May your legacy be your own.", Farewell);
        page.Finish();
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 context, uint32 packed) override
    {
        auto const selected = GossipSelection::Decode(packed);
        auto const action = Action(selected.action);
        if (!Enabled(*creature) || action == Farewell ||
            !player->GetNPCIfCanInteractWith(creature->GetGUID(), UNIT_NPC_FLAG_GOSSIP) ||
            player->PlayerTalkClass->GetGossipMenu().GetSenderGUID() != creature->GetGUID())
        {
            ClearGossipMenuFor(player);
            CloseGossipMenuFor(player);
            return true;
        }
        Conversation page(*player, *creature);
        unsigned const selection = (context >> 16) & 0xff;
        if (action <= Browse)
            page.fallback = {"", action, context, 0, 0};
        switch (action)
        {
            case Priorities:
                if (RecommendationsEnabled)
                    for (unsigned i = 0; i < GearPriorities.size(); ++i)
                        page.Add(std::string(GearPriorities[i].purpose), Recommendations, Context(Recommendations, i));
                break;
            case Equipped:
            {
                std::vector<std::pair<uint8, Item const*>> equipped;
                for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                    if (auto const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
                        item && !FindAttributeItem(item->GetEntry()) && VisibleGear(player, item->GetEntry()))
                        equipped.emplace_back(slot, item);
                if (equipped.empty())
                    page.Info("You have no equipped Wayfarer gear I can inspect.");
                else
                {
                    unsigned const listPage = std::min<unsigned>((context >> 8) & 0xff, (equipped.size() - 1) / PageSize);
                    for (unsigned i = listPage * PageSize; i < equipped.size() && i < (listPage + 1) * PageSize; ++i)
                    {
                        auto const& [slot, item] = equipped[i];
                        page.Add(Acore::StringFormat("{}: {}{}", SlotName(slot), item->GetTemplate()->Name1,
                            item->IsBroken() ? " (broken)" : ""), Inspect, Context(Equipped, slot, listPage), item->GetEntry());
                    }
                    if (listPage)
                        page.Add("Previous page", Equipped, Context(Equipped, 0, listPage - 1));
                    if ((listPage + 1) * PageSize < equipped.size())
                        page.Add("Next page", Equipped, Context(Equipped, 0, listPage + 1));
                }
                break;
            }
            case Slots:
                for (unsigned slot : {EQUIPMENT_SLOT_HEAD, EQUIPMENT_SLOT_SHOULDERS, EQUIPMENT_SLOT_CHEST,
                    EQUIPMENT_SLOT_WAIST, EQUIPMENT_SLOT_LEGS, EQUIPMENT_SLOT_FEET, EQUIPMENT_SLOT_WRISTS,
                    EQUIPMENT_SLOT_HANDS, EQUIPMENT_SLOT_BACK})
                    page.Add(std::string(SlotName(slot)), Browse, Context(Browse, slot));
                break;
            case Scaling:
                page.dialogue.introduction = "Some relics grow in ways the ordinary eye cannot perceive.";
                page.Info("Custom item values can differ from the original tooltip.");
                page.Info("Raw previews exclude talents, buffs, forms and enchantments.");
                break;
            case Recommendations:
                if (RecommendationsEnabled && selection < GearPriorities.size())
                {
                    page.dialogue.heading = "Your chosen path";
                    page.dialogue.introduction = GearPriorities[selection].purpose;
                    page.dialogue.separateSections = true;
                    auto const choices = FindGear(*player, selection, 0);
                    if (choices.empty())
                        page.Info("I have no suitable armor for this path. Let us consider another.");
                    else
                        page.Info("Available from the Keeper of Legacies. Select a piece to examine its tradeoffs.");
                    for (auto const& choice : choices)
                    {
                        auto const& item = *sObjectMgr->GetItemTemplate(choice.entry);
                        page.Info(Acore::StringFormat("{}: {}{}", item.Name1, CandidateReason(choice, selection),
                            choice.level > player->GetLevel() ? Acore::StringFormat(" (future: level {})", choice.level) : ""));
                        page.Add(Acore::StringFormat("{}: {}{}", SlotName(choice.slot), item.Name1,
                            choice.level > player->GetLevel() ? Acore::StringFormat(" (level {})", choice.level) : ""),
                            Inspect, context, choice.entry);
                    }
                    page.Add("Change playstyle preferences", Priorities);
                }
                break;
            case Browse:
                if (selection < EQUIPMENT_SLOT_END)
                    BrowsePage(page, selection, (context >> 8) & 0xff);
                break;
            case Inspect: case Compare: case PreviewLevels: case Report:
                if (action != Report || InspectorCommands)
                    ItemPage(page, action, context, selected.entry, selected.level);
                break;
            default:
                Home(page);
                break;
        }
        if (action != Main)
            page.Add("Return to main conversation", Main);
        page.Add("Farewell. May your legacy be your own.", Farewell);
        page.Finish();
        return true;
    }
};
