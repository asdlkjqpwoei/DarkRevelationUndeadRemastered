"""Compile the project's flat YAML tables and UTF-8 translation sheet. No external dependencies."""
import csv
import json
import re
import sys
from pathlib import Path

Source = Path(__file__).resolve().parents[1] / "src"
Destination = Path(sys.argv[1])
Destination.mkdir(parents=True, exist_ok=True)
Actions = ("Up", "Down", "Left", "Right", "Attack", "Confirm", "Back", "FastForward",
           "Skip", "Digit7", "Digit3", "Digit9", "Hash", "Digit0", "Star", "Move")
Parameters = r"@\d|\|\d|\{[A-Za-z0-9]+\}|%[-+0-9.]*[diufsgxX]"


def Save(Name, Lines):
    Content = ("\r\n".join(Lines) + "\r\n").encode("utf-8")
    Target = Destination / Name
    if not Target.exists() or Target.read_bytes() != Content:
        Target.write_bytes(Content)


def ReadRows(Name):
    # YAML subset used here consists of unique keys and integers or integer flow sequences.
    Result = {}
    for Line in (Source / Name).read_text(encoding="utf-8-sig").splitlines():
        Line = Line.split("#", 1)[0].strip()
        if not Line:
            continue
        Key, Contents = Line.split(":", 1)
        Numbers = json.loads(Contents.strip())
        if Key in Result or not re.fullmatch(r"[A-Za-z]+\d*", Key):
            raise ValueError(f"{Name} invalid or duplicate key {Key}")
        for Number in Numbers if isinstance(Numbers, list) else [Numbers]:
            if type(Number) is not int or not -1 <= Number <= 10000000:
                raise ValueError(f"{Name} invalid number in {Key}")
        Result[Key] = Numbers
    return Result


def EmitRules():
    Config = ReadRows("Gameplay.yaml")
    Lines = ["#pragma once", "#include <array>", "struct Gameplay", "{"]
    Rates = Config.pop("SpeedPercent")
    if len(Rates) != 4 or Rates[0] != 100 or Rates != sorted(set(Rates)) or max(Rates) > 400:
        raise ValueError("SpeedPercent needs four ascending rates starting at 100, up to 400")
    Lines.append("    static constexpr std::array<int,4> SpeedPercent = {" + ", ".join(map(str, Rates)) + "};")
    for Key, Limit in (("StickThreshold", 32766), ("AttributePointsPerLevel", 99), ("SkillPointsPerLevel", 99),
                       ("PrimaryAttributeLimit", 127), ("CriticalMultiplier", 100000),
                       ("PracticeHoldTicks", 60)):
        Amount = Config.pop(Key)
        if not 1 <= Amount <= Limit:
            raise ValueError(f"Gameplay.yaml invalid {Key}")
        Lines.append(f"    static constexpr int {Key} = {Amount};")
    Lines.append("    static constexpr std::array<std::array<int,6>,12> Scaling = {{")
    for Role in ("Knight", "Hunter", "Witch"):
        for Attribute in ("Strength", "Agility", "Intellect", "Stamina"):
            Factors = Config.pop(Role + Attribute)
            if len(Factors) != 6 or min(Factors) < 0 or max(Factors) > 200000:
                raise ValueError(f"Invalid scaling {Role} {Attribute}")
            Lines.append("        {" + ", ".join(map(str, Factors)) + "},")
    if Config:
        raise ValueError(f"Unused settings {list(Config)}")
    Lines.append('    }};')
    Rows = ReadRows("Balance.yaml")
    if Rows.pop("Version") != 1:
        raise ValueError("Unknown balance schema")
    Lines.append('    static constexpr char Defaults[] = R"yaml(Version: 1')
    for Kind, Count in (("Hero", 3), ("Item", 540), ("Skill", 30)):
        for Index in range(Count):
            Key = Kind + str(Index)
            Row = Rows.pop(Key)
            if Kind == "Hero":
                Valid = (len(Row) == 13 and all(1 <= V <= 999 for V in Row[:4]) and
                         all(-1 <= V <= 32767 for V in Row[4:8]) and 0 not in Row[4:6]
                         and all(-1 <= V <= 100 for V in Row[8:]))
            elif Kind == "Item":
                Valid = len(Row) == 3 and 0 <= Row[0] <= 32767 and 1 <= Row[1] <= 99 and Row[2] >= 0
            else:
                Length = 49 if Index in (3, 4, 8, 26, 27) else 26
                Valid = (len(Row) == Length and 1 <= Row[0] <= 99 and 0 <= Row[1] <= 9999 and
                         0 <= Row[2] <= 999 and all(0 <= V <= 32767 for V in Row[3:]) and
                         (Index != 26 or all(1 <= V <= 30 for V in Row[3:26])))
            if not Valid:
                raise ValueError(f"Invalid balance row {Key}")
            Lines.append(Key + ": " + json.dumps(Row))
    if Rows:
        raise ValueError(f"Unused rows {list(Rows)}")
    Lines += [')yaml";', '};']
    Lines.extend(['#include "GameText.h"', 'struct SkillParameter { int Skill, Column, Default, Minimum, Maximum; const wchar_t* Label; };', 'struct SkillEffects', '{'])
    Entries = ReadRows("SkillEffects.yaml")
    Used = set()
    for Key, Row in Entries.items():
        Skill, Column, Default, Minimum, Maximum = Row
        if (Skill, Column) in Used or not 0 <= Skill < 30 or not 0 <= Column < 2 or not 0 <= Minimum <= Default <= Maximum <= 3000:
            raise ValueError(f"Invalid skill parameter {Key}")
        Used.add((Skill, Column))
        Lines.append("    static constexpr SkillParameter " + Key + " = {" + ", ".join(map(str, Row)) + ", GameText::Param" + Key + "};")
    Lines.append("    static constexpr SkillParameter Entries[] = {" + ", ".join(Entries) + "};")
    Lines.append("    static constexpr const wchar_t* Descriptions[30] = {")
    for Skill in range(30):
        Lines.append(("        GameText::SkillSummary" + str(Skill) if (Skill, 0) in Used else "        nullptr") + ",")
    Lines.append("    };")
    Lines.append("};")
    Save("Gameplay.h", Lines)


def EncodeHint(Match):
    return "\\u%04x" % (0xe000 + Actions.index(Match[1]))


def EmitText():
    Seen = set()
    Declarations = ["#pragma once", "struct GameText", "{"]
    Resources = []
    with (Source / "Text.csv").open(encoding="utf-8-sig", newline="") as Input:
        for Key, Text, Required in list(csv.reader(Input))[1:]:
            if Key in Seen or not re.fullmatch(r"[A-Za-z][A-Za-z0-9]*", Key):
                raise ValueError(f"Duplicate or invalid translation key {Key}")
            Seen.add(Key)
            if " ".join(re.findall(Parameters, Text)) != Required or not Text:
                raise ValueError(f"Missing or invalid parameters in {Key}")
            Literal = json.dumps(Text, ensure_ascii=False)
            Literal = re.sub(r"\{([A-Za-z0-9]+)\}", EncodeHint, Literal)
            Declarations.append(f"    static constexpr wchar_t {Key}[] = L{Literal};")
            if Key.startswith("TrainerCaption"):
                Resources.append(f"#define TXT_{Key} {Literal}")
    for Filename, Class, Type, Prefix in (("Assets.csv", "GameResource", "wchar_t", "L"),
                                           ("Diagnostics.csv", "Diagnostic", "char", "")):
        Declarations.extend(["};", "struct " + Class, "{"])
        with (Source / Filename).open(encoding="utf-8-sig", newline="") as Input:
            for Key, Content in list(csv.reader(Input))[1:]:
                if Key in Seen or not re.fullmatch(r"[A-Z][A-Za-z0-9]*", Key) or not Content:
                    raise ValueError(f"Invalid or duplicate entry {Key} in {Filename}")
                Seen.add(Key)
                Literal = json.dumps(Content, ensure_ascii=False)
                if Class == "Diagnostic" and Key.startswith("Wide"):
                    Declarations.append(f"    static constexpr wchar_t {Key}[] = L{Literal};")
                else:
                    Declarations.append(f"    static constexpr {Type} {Key}[] = {Prefix}{Literal};")
    Save("GameText.h", Declarations + ["};"])
    Save("TrainerText.h", Resources)


def ReadTable(Name):
    Rows = {}
    for Line in (Source / Name).read_text(encoding="utf-8-sig").splitlines():
        Line = Line.split("#", 1)[0].strip()
        if not Line:
            continue
        Key, Payload = Line.split(":", 1)
        if Key in Rows or not re.fullmatch(r"[A-Z][A-Za-z0-9]*", Key):
            raise ValueError(f"{Name} duplicate or invalid key {Key}")
        Rows[Key] = json.loads(Payload)
    return Rows


def Numbers(Row, Width, Label, Minimum=-2147483648, Maximum=2147483647):
    if (not isinstance(Row, list) or len(Row) != Width or
            any(type(Cell) is not int or not Minimum <= Cell <= Maximum for Cell in Row)):
        raise ValueError(f"Invalid values or width for {Label}")
    return ", ".join(map(str, Row))


def EmitTables():
    # Dimensions are part of the original asset and animation formats.
    Shapes = {
        "TownServiceCenters": [2] * 6,
        "TownChapterTargets": 91,
        "TownFirstVisits": 4,
        "TutorialPages": [4] * 8,
        "AttributeBarGlyphs": [2, 2, 2, 2],
        "AttributeWidgetGlyphs": 3,
        "BattleBackgroundBackdropIndices": 30,
        "BattleBackgroundExitLayouts": [0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 2, 2, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 2, 2],
        "BattleHotbarIconRows": [2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2],
        "BattleHotbarSlotValues": 4,
        "ChapterDialogueSpeakers": 17,
        "CombatBattlefieldData": [2, 2, 2, 2, 2, 2],
        "ComboDisplayDigits": 8,
        "EnemyActorActionChances": 4,
        "EnemyActorDirectionChances": 4,
        "EnemyActorDirectionChoices": [2, 2, 2, 2],
        "EnemyActorDirectionParameters": [6, 6, 6, 6],
        "EnemyActorPathDurations": 3,
        "EnemyAttackOffsets0": 2,
        "EnemyAttackOffsets1": 2,
        "EnemyAttackOffsets10": [2, 2],
        "EnemyAttackOffsets11": [2, 2, 2],
        "EnemyAttackOffsets2": 2,
        "EnemyAttackOffsets3": 2,
        "EnemyAttackOffsets4": 2,
        "EnemyAttackOffsets5": 2,
        "EnemyAttackOffsets6": 2,
        "EnemyAttackOffsets7": 2,
        "EnemyAttackOffsets8": [2, 2],
        "EnemyAttackOffsets9": [2, 2],
        "EnemyPattern0MeleeReach": 3,
        "EquipmentDefinitionFlags": 5,
        "EquipmentNameColors": 6,
        "EquipmentOutlineColors": 6,
        "EquipmentUpgradeSteps": 21,
        "GameRandomAngleTable": 45,
        "GameRandomSineTable": 91,
        "HeroLevelBarGlyphsFirst": [2, 2, 2, 2, 2, 2],
        "HeroLevelBarGlyphsSecond": [2, 2, 2, 2, 2, 2],
        "HeroLevelBarGlyphsThird": [2, 2, 2, 2, 2, 2],
        "HeroRecordPanelGlyphs": [2, 2, 2],
        "HeroSelectHeroFramesHunter": [3, 3, 3, 3],
        "HeroSelectHeroFramesKnight": [3, 3, 3],
        "HeroSelectHeroFramesWitch": [3, 3, 3],
        "HeroSelectSelectionFrames": [2, 2, 2],
        "HeroSkillGrowthTable": [1, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1],
        "HeroStatsClassAttributes": [5, 5, 5],
        "HeroStatsStartingValues": [4, 4],
        "HunterWeaponSockets": [3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3],
        "ItemAttributeAttributeTypes": 63,
        "KeyMapDispatchOrder": 22,
        "KnightWeaponSockets": [3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3],
        "PanelBorderBorderColors": 7,
        "PotionButtonIconFrames": 6,
        "ProgressDataChapters": 3,
        "ProgressDataDifficultyStages": 3,
        "SaveGameSlotValues": 100,
        "SkillClassOffsets": 3,
        "SkillGaugeGlyphs": 3,
        "SkillsPanelSkillCoordinates": [2, 2, 2, 2, 2, 2, 2, 2, 2, 2],
        "SkillsPanelSkillOrder": 4,
        "SoundPromptFrameOrder": 3,
        "SpriteTransformCombinations0": 8,
        "SpriteTransformCombinations1": 8,
        "SpriteTransformCombinations2": 8,
        "SpriteTransformCombinations3": 8,
        "SpriteTransformCombinations4": 8,
        "SpriteTransformCombinations5": 8,
        "SpriteTransformCombinations6": 8,
        "SpriteTransformCombinations7": 8,
        "StageNameNameCoordinates": [1, 1, 1, 3, 1, 1, 3, 1, 3, 1, 3, 1, 3, 3, 1],
        "StageResultsResultOrder": 5,
        "StageResultsRewardOffsets": 5,
        "StageResultsRewardOrder": 5,
        "StatPainterGlyphOrder": 12,
        "StatWidgetGlyphs": [2, 2, 2, 2],
        "SummonSpriteFrameOrder": 8,
        "TitleMenuActionTable": [4, 4, 4, 4, 4],
        "TitleMenuPanelOffsets": 10,
        "TutorialDirectionPrompts": [2, 2, 2],
        "TutorialPortraitIndices": [18, 18, 18],
        "UpgradeStatsGlyphs": [3, 2, 2, 2, 2],
        "WitchWeaponSockets": [3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3],
        "WorldMapRouteIndices": 91,
        "WorldMapStageCoordinates": [2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2],
    }
    Tables = ReadTable("GameTables.yaml")
    if Tables.keys() != Shapes.keys():
        raise ValueError(f"Unexpected or missing tables {Tables.keys() ^ Shapes.keys()}")
    for Target in Tables["TownChapterTargets"] + Tables["TownFirstVisits"]:
        if type(Target) is not int or not -1 <= Target < len(Tables["TownServiceCenters"]):
            raise ValueError("Invalid town service")
    for Point in Tables["TownServiceCenters"]:
        if len(Point) != 2 or not 0 <= Point[0] < 240 or not 0 <= Point[1] < 320:
            raise ValueError("Town point outside the canvas")
    Lines = ["#pragma once", "#include <span>", "struct GameTables", "{"]
    for Key, Shape in Shapes.items():
        Data = Tables[Key]
        if type(Shape) is int:
            Lines.append(f"static constexpr int {Key}[] = {{{Numbers(Data, Shape, Key)}}};")
            continue
        if len(Shape) != len(Data):
            raise ValueError(f"Row count changed for {Key}")
        Names = []
        for Index, Width in enumerate(Shape):
            Name = Key + "Row" + str(Index)
            Cells = Numbers(Data[Index], Width, Name)
            if Width:
                Lines.append(f"static constexpr int {Name}[] = {{{Cells}}};")
            Names.append(Name if Width else "{}")
        Lines.append("static constexpr std::span<const int> " + Key + "[] = {" + ", ".join(Names) + "};")
    Lines.extend(["};", "struct AttributeRange { int First, Last; };",
                  "struct AttributeBonus { int KindId, Amount; };",
                  "struct AffixRule { std::span<const AttributeRange> Rolled; std::span<const AttributeBonus> Fixed; };",
                  "struct AffixRules", "{"])
    Bonuses = ReadTable("Affixes.yaml")
    for Name in sorted(Key[:-6] for Key in Bonuses if Key.endswith("Rolled")):
        Ranges = Bonuses.pop(Name + "Rolled")
        Fixed = Bonuses.pop(Name + "Fixed")
        if not Ranges or len(Ranges) % 2 or not isinstance(Fixed, list):
            raise ValueError("Incomplete affix rules for " + Name)
        Numbers(Ranges, len(Ranges), Name, 0, 255)
        Bounds = []
        for First, Last in zip(Ranges[::2], Ranges[1::2]):
            if First > Last:
                raise ValueError("Inverted affix range " + Name)
            Bounds.append(f"{{{First}, {Last}}}")
        Values = ["{" + Numbers(Pair, 2, Name) + "}" for Pair in Fixed]
        if len(set(Pair[0] for Pair in Fixed)) != len(Fixed) or any(Pair[0] < 0 or Pair[0] > 255 for Pair in Fixed):
            raise ValueError("Invalid or duplicate affix id " + Name)
        Lines.append(f"static constexpr AttributeRange {Name}Ranges[] = {{" + ", ".join(Bounds) + "};")
        if Values:
            Lines.append(f"static constexpr AttributeBonus {Name}Bonuses[] = {{" + ", ".join(Values) + "};")
        FixedEntries = Name + "Bonuses" if Values else "{}"
        Lines.append(f"static constexpr AffixRule {Name} = {{{Name}Ranges, {FixedEntries}}};")
    if Bonuses:
        raise ValueError("Unexpected affixes " + str(list(Bonuses)))
    Lines.extend(["};", "struct EquipmentPools", "{", "static constexpr int TemplatesPerGrade = 180;"])
    Pools = ReadTable("EquipmentPools.yaml")
    if not Pools:
        raise ValueError("No equipment pools")
    for Key, Candidates in Pools.items():
        if not re.fullmatch(r"Level[1-9][0-9]?", Key) or not Candidates:
            raise ValueError("Invalid equipment pool " + Key)
        Contents = Numbers(Candidates, len(Candidates), Key, 0, 179)
        Lines.append(f"static constexpr int {Key}[] = {{{Contents}}};")
    Lines.extend(["static std::span<const int> ForLevel(long long Level)", "{", "switch (Level)", "{"])
    for Key in Pools:
        Lines.append(f"case {Key[5:]}: return {Key};")
    Lines.extend(["default: return {};", "}", "}", "};"])
    Save("GameTables.h", Lines)


def EmitTuning():
    Groups = {}
    for File in ("Tuning.yaml", "Layout.yaml", "Actions.yaml"):
        for Line in (Source / File).read_text(encoding="utf-8-sig").splitlines():
            Line = Line.split("#", 1)[0].strip()
            if not Line:
                continue
            Key, Payload = Line.split(":", 1)
            if not re.fullmatch(r"[A-Z][a-zA-Z0-9]*[.][A-Z][a-zA-Z0-9]*", Key):
                raise ValueError(f"Invalid parameter {Key}")
            Group, Name = Key.split(".")
            Fields = Groups.setdefault(Group, {})
            Bounds = json.loads(Payload)
            Numbers(Bounds, 3, Key)
            Amount, Low, High = Bounds
            if Name in Fields or not Low <= Amount <= High:
                raise ValueError(f"Duplicate or invalid parameter {Key}")
            Fields[Name] = Amount
    for Fields in Groups.values():
        for Name, Minimum in Fields.items():
            Maximum = Fields.get(Name.replace("Minimum", "Maximum"))
            if Maximum is not None and Minimum > Maximum:
                raise ValueError(f"Inverted bounds for {Name}")
    Layout = Groups["LayoutRules"]

    if not (Layout["StartupShadeY"] < Layout["StartupDividerY"] < Layout["StartupTitleY"] - 3 and
            Layout["StartupTitleY"] + Layout["StartupTitleHeight"] < Layout["StartupChoicesY"]):
        raise ValueError("Overlapping startup title, separator or controls")

    Rewards = Groups["Rewards"]
    if Rewards["StartingPotionCount"] > min(Rewards["NormalPotionCapacity"], Rewards["StarterPackPotionCapacity"]):
        raise ValueError("Initial potion count exceeds capacity")
    if Groups["CombatRules"]["BossOpeningChance"] > Groups["CombatRules"]["BossSecondActionThreshold"]:
        raise ValueError("Inverted boss attack thresholds")
    # The two running totals each occupy a signed byte in the original save format.
    for Suffix in ("SkillPoint", "AttributePoints"):
        Total = sum(Amount for Name, Amount in Groups["QuestRewards"].items() if Name.endswith(Suffix))
        if Total > 127:
            raise ValueError(f"Quest {Suffix} total exceeds the saved byte")
    Attacks = Groups["AttackRules"]
    if Attacks["BladeInitialSpeed"] >= Attacks["BladeSpeedLimit"]:
        raise ValueError("Blade must start below its speed limit")
    Meteors = Groups["RandomRanges"]
    if Attacks["MeteorImpactDistance"] >= Meteors["MeteorSpellLaunchDistanceMinimum"]:
        raise ValueError("Meteor must start above its impact distance")
    Combat = Groups["CombatRules"]
    if (Rewards["GoldPerLevelMin"] > Rewards["GoldPerLevelMax"] or
            Rewards["MaximumLostRanks"] > Rewards["DowngradeThreshold"] or
            Combat["EnemyDamagePercentMin"] > Combat["EnemyDamagePercentMax"]):
        raise ValueError("Invalid reward, upgrade or damage range")
    Lines = ["#pragma once", "struct CombatUnits { static constexpr int BasisPoints = 10000; static constexpr int Percent = 100; };",
             "struct DefeatReward { int Attempts, DropChance, EncounterChance, LevelChance, GoldMultiplier, ExperienceMultiplier; };"]
    for Group, Fields in Groups.items():
        Lines.extend(["struct " + Group, "{"])
        for Name, Number in Fields.items():
            Lines.append(f"    static constexpr int {Name} = {Number};")
        if Group == "Rewards":
            Lines.extend(["static constexpr DefeatReward ForRank(long long Rank)", "{", "switch (Rank)", "{"])
            for Index, Label in enumerate(("Normal", "Elite", "Boss", "Special")):
                Columns = ("Attempts", "DropChance", "EncounterChance", "LevelChance", "GoldMultiplier", "ExperienceMultiplier")
                Lines.append("case " + str(Index) + ": return {" + ", ".join(Label + Column for Column in Columns) + "};")
            Lines.extend(["default: return {};", "}", "}"])
        Lines.append("};")
    Save("Tuning.h", Lines)


EmitTuning()
EmitTables()
EmitRules()
EmitText()
