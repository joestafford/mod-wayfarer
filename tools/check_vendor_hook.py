#!/usr/bin/env python3
"""Check the native vendor authorization placement on the pinned patched source."""
from pathlib import Path
import sys


def ordered(source, *tokens):
    offset = 0
    for token in tokens:
        found = source.find(token, offset)
        if found < 0:
            raise RuntimeError(f"Expected, in order: {token}")
        offset = found + len(token)


root = Path(sys.argv[1]) / "src/server/game"
handler = (root / "Handlers/ItemHandler.cpp").read_text()
player = (root / "Entities/Player/Player.cpp").read_text()
scripts = (root / "Scripting/ScriptDefines/PlayerScript.cpp").read_text()
listing = handler[handler.index("void WorldSession::SendListInventory("):
                  handler.index("void WorldSession::HandleAutoStoreBagItemOpcode(")]
buy = player[player.index("bool Player::BuyItemFromVendorSlot("):
             player.index("uint32 Player::GetMaxPersonalArenaRatingRequirement(")]
delivery = player[player.index("inline bool Player::_StoreOrEquipNewItem("):
                  player.index("bool Player::BuyItemFromVendorSlot(")]

ordered(listing, "GetNPCIfCanInteractWith", "GetItem(slot)", "IsObjectMeetToConditions",
        "OnPlayerCanAccessVendorOffer(_player, vendor, inventoryEntry, *item)", "continue;",
        "int32 price", "data << uint32(slot + 1)")
ordered(buy, "OnPlayerBeforeBuyItemFromVendor", "GetNPCIfCanInteractWith",
        "GetItem(vendorslot)", "crItem->item != item",
        "OnPlayerCanAccessVendorOffer(this, creature, inventoryEntry, *crItem)",
        "SendBuyError", "return false;", "GetVendorItemCurrentCount", "GetHonorPoints",
        "HasEnoughMoney", "_StoreOrEquipNewItem")
ordered(delivery, "ModifyMoney", "ModifyHonorPoints", "DestroyItemCount", "StoreNewItem",
        "UpdateVendorItemCurrentCount")
ordered(scripts, "bool ScriptMgr::OnPlayerCanAccessVendorOffer(",
        "CALL_ENABLED_BOOLEAN_HOOKS(PlayerScript, PLAYERHOOK_CAN_ACCESS_VENDOR_OFFER",
        "!script->OnPlayerCanAccessVendorOffer(player, vendor, inventoryEntry, offer)")
if handler.count("GetPlayer()->BuyItemFromVendorSlot(") != 2:
    raise RuntimeError("The two native buy opcode paths must use the checked purchase method")
print("Native vendor hook placement checks passed. No gameplay packets were executed.")
