#!/usr/bin/env python3
"""Check native quote order in an isolated core with both vendor patches applied."""
from pathlib import Path
import sys


def ordered(source, *tokens):
    offset = 0
    for token in tokens:
        order = source.find(token, offset)
        if order < 0:
            raise RuntimeError(f"Expected, in order: {token}")
        offset = order + len(token)


root = Path(sys.argv[1]) / "src/server/game"
handler = (root / "Handlers/ItemHandler.cpp").read_text()
player = (root / "Entities/Player/Player.cpp").read_text()
scripts = (root / "Scripting/ScriptDefines/PlayerScript.cpp").read_text()
listing = handler[handler.index("void WorldSession::SendListInventory("):
                  handler.index("void WorldSession::HandleAutoStoreBagItemOpcode(")]
buy = player[player.index("bool Player::BuyItemFromVendorSlot("):
             player.index("uint32 Player::GetMaxPersonalArenaRatingRequirement(")]
ordered(listing, "OnPlayerCanAccessVendorOffer", "GetVendorGoldQuote", "VendorGoldQuoteResult::Deny",
        "continue;", "VendorGoldQuoteResult::Native", "data << uint32(price)", "data << uint32(itemTemplate->BuyCount)",
        "data << uint32(item->ExtendedCost)")
ordered(buy, "OnPlayerCanAccessVendorOffer", "sItemExtendedCostStore.LookupEntry(crItem->ExtendedCost)",
        "GetVendorGoldQuote", "VendorGoldQuoteResult::Deny", "return false;", "VendorGoldQuoteResult::Override",
        "uint64(bundlePrice) * count", "HasEnoughMoney", "price = uint32(total)",
        "else if (crItem->IsGoldRequired(pProto)", "_StoreOrEquipNewItem")
if buy.count("GetReputationPriceDiscount(creature)") != 1:
    raise RuntimeError("Buyer discount must be calculated once")
ordered(scripts, "ScriptMgr::GetVendorGoldQuote", "bool claimed = false", "uint32 candidate = UINT32_MAX",
        "result == VendorGoldQuoteResult::Deny || (result == VendorGoldQuoteResult::Override && claimed)",
        "return VendorGoldQuoteResult::Deny")
print("Gold quote ordering and conflict checks passed. No gameplay packets were executed.")
