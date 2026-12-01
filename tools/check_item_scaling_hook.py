"""Check single native armor/block value-hook placement on the pinned patched source."""
from pathlib import Path
import sys


source = (Path(sys.argv[1]) / "src/server/game/Entities/Player/Player.cpp").read_text()
bonuses = source[source.index("void Player::_ApplyItemBonuses("):
                 source.index("void Player::_ApplyWeaponDamage(")]
order = ("if (only_level_scale && !ssv)", "OnPlayerItemArmorAndBlock(",
         "HandleStatFlatModifier(UNIT_MOD_ARMOR", "HandleBaseModFlatValue(SHIELD_BLOCK_VALUE, float(block), apply)",
         "_ApplyWeaponDamage(")
offset = 0
for token in order:
    offset = bonuses.index(token, offset) + len(token)
if source.count("OnPlayerItemArmorAndBlock(") != 1:
    raise RuntimeError("Armor/block values must be resolved once in the native item modifier path")
print("Native armor/block hook ordering checked. No character stats were modified.")
