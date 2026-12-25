"""Pack offline media only. Gameplay is implemented by the versioned C++ sources under Game/."""
import csv
import hashlib
import json
import io
import os
from pathlib import Path
import re
import struct
import sys
import zipfile
import zlib


# A leading * marks a source field superseded by the live balance tables.
Definitions = (
    ("tail", "Story", 90, "btbb", "Speaker Line Trigger Advance"),
    ("herobase", "Hero", 3, "ttthhhhhbbbbbb", "Name Class Description StartingItemOne StartingItemTwo StartingItemThree StartingItemFour StartingItemFive *Strength *Agility *Intellect *Stamina SkillFactor SkillGrowth"),
    ("itembase", "EquipmentName", 180, "tbbb", "Name Icon Slot Grade"),
    ("itemvalue", "Equipment", 540, "hbhbibb", "NameIndex Group *Base *Level *Price Reserved Identification"),
    ("itemdrop", "Drop", 27, "hh", "Minimum Maximum"),
    ("itemfix", "Modifier", 117, "thhtbb", "Name Minimum Maximum Description Level Group"),
    ("itemset", "Set", 9, "thhhhhb", "Name BonusOne BonusTwo BonusThree BonusFour BonusFive Group"),
    ("skillbase", "Skill", 30, "tttbbbtbbbb", "Name Description Detail *RequiredLevel *Cost *Growth Effect Shortcut UsesCost Prerequisite PrerequisiteLevel"),
    ("skillvalue", "Growth", 35, "hhhhhhhhhhhhhhhhhhhhhhh", "*Level1 *Level2 *Level3 *Level4 *Level5 *Level6 *Level7 *Level8 *Level9 *Level10 *Level11 *Level12 *Level13 *Level14 *Level15 *Level16 *Level17 *Level18 *Level19 *Level20 *Level21 *Level22 *Level23"),
    ("monsterbase", "Enemy", 12, "tbbbbbb", "Resource HitOffsetX HitOffsetY HitHeight Type NameOffsetX NameOffsetY"),
    ("monstervalue", "Encounter", 43, "tbhbbhbbb", "Name Enemy Placement SpawnType SpawnGroup SpawnPosition WaveType WaveGroup Direction"),
    ("battle", "Stage", 25, "bbbbbbbb", "Code Preview EncounterOne EncounterTwo EncounterThree EncounterFour MinimumLevel MaximumLevel"),
    ("stage", "Backdrop", 42, "tbhh", "Resource Type OffsetX OffsetY"),
)


def ReadDefinitions(Folder):
    Words = {}
    with (Folder / "Definitions.csv").open(encoding="utf-8-sig", newline="") as Input:
        for Key, Content, Required in list(csv.reader(Input))[1:]:
            Tokens = re.findall(r"@\d|\|\d|\{[A-Za-z0-9]+\}|%[-+0-9.]*[diufsgxX]", Content)
            if Key in Words or not Content or " ".join(Tokens) != Required:
                raise ValueError(f"Duplicate or incomplete definition {Key}")
            # DataInputStream stores UTF-16 code units as modified UTF-8.
            Words[Key] = Content.encode("utf-16-be")
    Tables = {}
    for Line in (Folder / "Definitions.yaml").read_text(encoding="utf-8-sig").splitlines():
        Line = Line.split("#", 1)[0].strip()
        if Line:
            Key, Values = Line.split(":", 1)
            if Key in Tables:
                raise ValueError(f"Duplicate row {Key}")
            Tables[Key] = json.loads(Values)
    return Words, Tables


def EncodeModifiedUtf(Units):
    Payload = bytearray()
    for (Unit,) in struct.iter_unpack(">H", Units):
        if 0 < Unit < 128:
            Payload.append(Unit)
        elif Unit < 2048:
            Payload.extend([192 | Unit >> 6, 128 | Unit & 63])
        else:
            Payload.extend([224 | Unit >> 12, 128 | (Unit >> 6) & 63, 128 | Unit & 63])
    if len(Payload) > 65535:
        raise ValueError("Resource text exceeds the unsigned 16-bit length")
    return struct.pack(">H", len(Payload)) + Payload


def EncodeTable(Original, Name, Rows, Layout, Fields, Words, Tables):
    if int.from_bytes(Original[:2], "big") != Rows:
        raise ValueError(f"Resource row count changed for {Name}")
    Output = bytearray(Original[:2])
    Offset = 2
    Width = sum(Code != 't' and not Key.startswith('*') for Code, Key in zip(Layout, Fields))
    for Index in range(Rows):
        Prefix = Name + str(Index)
        Values = Tables.pop(Prefix) if Width else []
        if not isinstance(Values, list) or len(Values) != Width or any(type(Cell) is not int for Cell in Values):
            raise ValueError(f"Expected {Width} integers for {Prefix}")
        Cells = iter(Values)
        for Code, Key in zip(Layout, Fields):
            if Code == "t":
                Length = struct.unpack_from(">H", Original, Offset)[0]
                Offset += 2 + Length
                Output.extend(EncodeModifiedUtf(Words.pop(Prefix + Key)))
            else:
                Size = struct.calcsize(">" + Code)
                if Key.startswith("*"):
                    Output.extend(Original[Offset:Offset + Size])
                else:
                    Number = next(Cells)
                    try:
                        Output.extend(struct.pack(">" + Code, Number))
                    except struct.error as Error:
                        raise ValueError(f"Out of range {Prefix} {Key} = {Number}") from Error
                Offset += Size
    if Offset != len(Original):
        raise ValueError(f"Resource schema mismatch for {Name}")
    return Output


def ValidateArtwork(Name, Native, Detail):
    Signature = b"\x89PNG\r\n\x1a\n"

    if len(Detail) < 33 or not Native.startswith(Signature) or not Detail.startswith(Signature):
        raise ValueError(f"Artwork must replace a PNG image: {Name}")

    Width, Height = struct.unpack_from(">II", Native, 16)
    Size = struct.unpack_from(">II", Detail, 16)

    if Size not in ((2 * Width, 2 * Height), (4 * Width, 4 * Height)) or max(Size) > 4096:
        raise ValueError(f"{Name} must be exactly 2x or 4x {Width}x{Height}, up to 4096 per axis")

    Offset = len(Signature)
    HasPixels = False

    while Offset + 12 <= len(Detail):
        Length, Kind = struct.unpack_from(">I4s", Detail, Offset)
        End = Offset + 8 + Length

        if End + 4 > len(Detail) or zlib.crc32(Detail[Offset + 4:End]) != struct.unpack_from(">I", Detail, End)[0]:
            raise ValueError(f"Truncated or corrupt artwork: {Name}")

        if Offset == len(Signature) and (Kind != b"IHDR" or Length != 13):
            raise ValueError(f"Missing PNG header: {Name}")

        HasPixels |= Kind == b"IDAT" and Length > 0
        Offset = End + 4

        if Kind == b"IEND":
            if HasPixels and Length == 0 and Offset == len(Detail):
                return

            break

    raise ValueError(f"Incomplete artwork: {Name}")


def SaveMedia(Archive, Output, Folder):
    Words, Tables = ReadDefinitions(Folder)
    Translated = {}
    for File, Name, Rows, Layout, Fields in Definitions:
        Entry = "res/" + File + ".dat"
        Translated[Entry] = EncodeTable(Archive.read(Entry), Name, Rows, Layout, Fields.split(), Words, Tables)
    if Words or Tables:
        raise ValueError(f"Unknown resource keys {list(Words)} {list(Tables)}")
    ArtworkFolder = Folder.parent / "Artwork"
    Artwork = {Image.relative_to(ArtworkFolder).as_posix(): Image for Image in ArtworkFolder.rglob("*.png")}
    Data = bytearray()
    Catalog = ["#pragma once", "static const ResourceInfo Files[] = {"]
    for PathName in Archive.namelist():
        if PathName.endswith(('.class', '/', '.txt', '.MF', '_mdo.mid')):
            continue
        Chunk = Translated[PathName] if PathName in Translated else Archive.read(PathName)
        Fields = [len(Data), len(Chunk)]
        Data.extend(Chunk)

        if PathName.endswith((".img", ".png")):
            Name = Path(PathName).with_suffix(".png").as_posix()
            Image = Artwork.pop(Name, None)

            if Image:
                Detail = Image.read_bytes()
                ValidateArtwork(Name, Chunk, Detail)
                Fields.extend([len(Data), len(Detail)])
                Data.extend(Detail)

        Catalog.append("    {L" + json.dumps("/" + PathName) + ", " + ", ".join(map(str, Fields)) + "},")

    if Artwork:
        raise ValueError(f"Unknown image names in Artwork: {sorted(Artwork)}")

    Catalog.append("};")
    (Output / 'MediaIndex.h').write_text("\n".join(Catalog) + "\n", encoding="utf-8", newline="\r\n")
    (Output / 'Media.bin').write_bytes(Data)
    Name = 'icon32.png'
    Logo = Archive.read(Name)
    Width, Height = struct.unpack('>II', Logo[16:24])
    Icon = struct.pack('<HHHBBBBHHII', 0, 1, 1, Width, Height, 0, 0, 1, 32, len(Logo), 22)
    (Output / 'Game.ico').write_bytes(Icon + Logo)
    Resource = '101 RCDATA "Media.bin"\n102 ICON "Game.ico"\n'
    (Output / 'Media.rc').write_text(Resource, encoding='utf-8', newline='\r\n')


def Main():
    Root = Path(__file__).resolve().parents[1]
    Config = {}

    for Line in (Root / 'Tools/Game.yaml').read_text(encoding='utf-8').splitlines():
        Key, Value = Line.split(': ', 1)
        Config[Key] = Value

    Locations = [Root / 'Input', Root.parent.parent / 'Caches']

    if os.environ.get("MIDLET_DIR"):
        Locations.insert(0, Path(os.environ["MIDLET_DIR"]))

    Source = next((Folder / Config['File'] for Folder in Locations if (Folder / Config['File']).is_file()), None)

    if Source is None:
        raise FileNotFoundError('Set MIDLET_DIR to the directory containing ' + Config['File'])

    Data = Source.read_bytes()

    if hashlib.sha256(Data).hexdigest() != Config['SHA256']:
        raise ValueError('Unexpected source file, refusing to pack media')

    Output = Path(sys.argv[1])
    Output.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(io.BytesIO(Data)) as Archive:
        SaveMedia(Archive, Output, Root / 'src')


if __name__ == '__main__':
    Main()
