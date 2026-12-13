"""Verify the equipment XP boundary precedes native award callbacks."""
import sys
from pathlib import Path

player = Path(sys.argv[1]) / "src/server/game/Entities/Player"
kills = (player / "KillRewarder.cpp").read_text()
quests = (player / "PlayerQuest.cpp").read_text()
assert kills.count("EquipmentExperience::Apply(") == 1
assert quests.count("EquipmentExperience::Apply(") == 1
assert kills.index("EquipmentExperience::Apply(") < kills.index("OnPlayerGiveXP") < kills.index("player->GiveXP(")
calculation = quests[quests.index("uint32 Player::CalculateQuestRewardXP("):]
assert calculation.index("GetQuestRate") < calculation.index("EquipmentExperience::Apply(")
assert "CalculateQuestRewardXP(quest);" in quests
reward = quests[quests.index("CalculateQuestRewardXP(quest);"):]
assert reward.index("OnPlayerQuestComputeXP") < reward.index("OnPlayerGiveXP") < reward.index("GiveXP(XP,")
print("Kill and quest equipment XP boundaries precede native reward callbacks.")
