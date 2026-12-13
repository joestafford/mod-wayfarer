#!/usr/bin/env python3
"""Emit only allowlisted numeric and enum compatibility settings."""
import argparse
from pathlib import Path
import re


PUBLIC_KEYS = {
    "MaxPlayerLevel", "StartPlayerLevel", "StartHeroicPlayerLevel", "Expansion",
    "Trial.LevelCap", "Rate.XP.BattlegroundBonus",
    "Rate.XP.BattlegroundKillAV", "Rate.XP.BattlegroundKillWSG", "Rate.XP.BattlegroundKillAB",
    "Rate.XP.BattlegroundKillEOTS", "Rate.XP.BattlegroundKillSOTA", "Rate.XP.BattlegroundKillIC",
    "IndividualXp.MaxXPRate", "IndividualXp.DefaultXPRate",
    "IndividualProgression.QuestXPFix", "IndividualProgression.QuestMoneyAtLevelCap",
    "IndividualProgression.RepeatableVanillaQuestsXP", "IndividualProgression.BotAccountsMaxLevel",
    "Rate.XP.Kill", "Rate.XP.Quest", "Rate.XP.Quest.DF", "Rate.XP.Explore", "Rate.XP.Pet",
    "Playerbots.Enabled", "Playerbots.RandomBotAutologin", "Playerbots.RandomBotXPRate",
    "AutoBalance.enable", "AutoBalance.enable.rewardScaling.XP",
}
SCOPED_KEY = re.compile(
    r"(?:Wayfarer\.(?:Enable|(?:Merchants|Heirlooms|Inventory|Economy|Scaling|Availability|Debug)"
    r"(?:\.[A-Za-z0-9_]+)+)|"
    r"(?:IndividualXP|IndividualXp|IndividualProgression|GuildHouse|Guildhouse)"
    r"\.(?:[A-Za-z0-9_]+\.)*(?:Enable|Enabled|MaxLevel|Rate|Multiplier|XP|XPRate))"
)
SECRET_KEY = re.compile(r"password|passwd|token|secret|credential|database|hostname|address|service|apikey", re.I)
SAFE_VALUE = re.compile(r"(?:\d{1,10}(?:\.\d{1,6})?|true|false|on|off|yes|no|Preserve|Native|Free|Fixed|Multiplier|Disabled|Configured)")


def allowed(key, value):
    return (key in PUBLIC_KEYS or bool(SCOPED_KEY.fullmatch(key))) and not SECRET_KEY.search(key) and SAFE_VALUE.fullmatch(value)


def env_name(name):
    result = ["AC_"]
    for i, char in enumerate(name):
        if char in " .-":
            result.append("_")
            continue
        result.append(char.upper())
        if i + 1 == len(name):
            continue
        nxt = name[i + 1]
        if (not char.isupper() and nxt.isupper()) or char.isdigit() != nxt.isdigit():
            result.append("_")
    return "".join(result)


def export(files, environment=None):
    pairs = {}
    for filename in files:
        for line in filename.read_text().splitlines():
            key, equal, value = line.partition("=")
            if not equal or key.lstrip().startswith(("#", ";")):
                continue
            key, value = key.strip(), value.split("#", 1)[0].strip().strip('"')
            if key in PUBLIC_KEYS or SCOPED_KEY.fullmatch(key):
                pairs[key] = value
    environment = environment or {}
    result = {}
    for key, value in pairs.items():
        effective = environment.get(env_name(key), value)
        if allowed(key, effective):
            result[key] = effective
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", type=Path, nargs="+", help="effective load order, .dist before each installed .conf")
    parser.add_argument("--process-id", type=int, help="Linux PID of the running worldserver")
    args = parser.parse_args()
    environment = {}
    if args.process_id is not None:
        if args.process_id < 1:
            parser.error("PID must be positive")
        for raw in Path(f"/proc/{args.process_id}/environ").read_bytes().split(b"\0"):
            key, equal, value = raw.partition(b"=")
            if equal and key.startswith(b"AC_"):
                environment[key.decode("ascii", errors="ignore")] = value.decode(errors="replace")
    print("[worldserver]")
    for name, value in sorted(export(args.files, environment).items()):
        print(f"{name} = {value}")


if __name__ == "__main__":
    main()
