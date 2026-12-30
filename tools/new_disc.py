#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Look at a GameCube disc image (ISO or GCM) and, with --set, make it the disc this port is for.

    python3 tools/new_disc.py DISC [--list] [--set]

Nothing from the disc is written except its ID and the checksum of main.dol."""
import argparse, hashlib, json, re, struct
from collections import Counter
from pathlib import Path
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
FULL = 1459978240
REGIONS = {0: "Japan (NTSC)", 1: "USA (NTSC)", 2: "Europe (PAL)"}
AUDIO = {"AX": rb"Dolphin SDK - AX\b", "MusyX": rb"MusyX", "JAudio": rb"JAudio|JASystem|JAIBasic", "DSP-ADPCM streams": rb"DTK|AXART"}


def u32(b, o=0):
    return struct.unpack_from(">I", b, o)[0]


def files(f, size):
    f.seek(0x424)
    at, length = struct.unpack(">II", f.read(8))
    f.seek(at)
    fst = f.read(length)
    count = u32(fst, 8)
    names = count * 12
    out, folders = [], [("", count)]
    for i in range(1, count):
        while i >= folders[-1][1]:
            folders.pop()
        kind, a, b = struct.unpack_from(">III", fst, i * 12)
        start = names + (kind & 0xFFFFFF)
        path = folders[-1][0] + fst[start:fst.index(b"\0", start)].decode("shift_jis", "replace")
        if kind >> 24:
            folders.append((path + "/", b))
        else:
            out.append((path, a, b))
    return out


def main_dol(f):
    f.seek(0x420)
    at = u32(f.read(4))
    f.seek(at)
    head = f.read(0x100)
    end = max(u32(head, 4 * i) + u32(head, 0x90 + 4 * i) for i in range(18))
    f.seek(at)
    return f.read(end)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("disc", type=Path)
    ap.add_argument("--list", action="store_true", help="name every file")
    ap.add_argument("--set", action="store_true", help="write the ID and the checksum to the port's files")
    a = ap.parse_args()
    size = a.disc.stat().st_size
    with a.disc.open("rb") as f:
        head = f.read(0x440)
        if u32(head, 0x1C) != 0xC2339F3D:
            raise SystemExit("not a plain GameCube image; build.py can unpack NKit, RVZ, 7z and the rest")
        game = head[:6].decode("ascii")
        f.seek(0x458)
        region = u32(f.read(4))
        listing, dol = files(f, size), main_dol(f)
        f.seek(0)
        whole = hashlib.file_digest(f, "sha1").hexdigest()
    print(f"ID         {game}, revision {head[7]}, {head[0x20:0x60].split(bytes(1))[0].decode('latin1')}")
    print(f"Region     {REGIONS.get(region, region)}")
    print(f"Size       {size} ({'full disc' if size == FULL else 'NOT the size of a full disc'})")
    print(f"NKit       {'yes' if head[0x200:0x204] == b'NKIT' else 'no'}")
    print(f"SHA-1      {whole}")
    print(f"main.dol   {len(dol)} bytes, sha1 {hashlib.sha1(dol).hexdigest()}, sha256 {hashlib.sha256(dol).hexdigest()}")
    past = [p for p, at, n in listing if at + n > size]
    print(f"Files      {len(listing)}, {len(past)} past the end of the image")
    kinds = Counter()
    for p, _, n in listing:
        kinds[Path(p).suffix.lower() or "(none)"] += n
    print("Kinds      " + ", ".join(f"{k} {n >> 10} KiB" for k, n in kinds.most_common()))
    print("RELs       " + (", ".join(p for p, _, _ in listing if p.lower().endswith((".rel", ".rso"))) or "none"))
    print("Movies     " + (", ".join(p for p, _, _ in listing if p.lower().endswith((".thp", ".bik", ".h4m", ".sfd", ".vp6"))) or "none by name"))
    print("Audio      " + (", ".join(k for k, r in AUDIO.items() if re.search(r, dol)) or "no known library named"))
    for s in sorted(set(re.findall(rb"<< (?:RVL|Dolphin) SDK[^\0]{5,100}", dol))):
        print("SDK        " + s.decode("latin1").strip())
    if a.list:
        for p, at, n in listing:
            print(f"{at:10d} {n:10d} {p}")
    if a.set:
        port = json.loads((ROOT / "game.json").read_text())
        port["games"][0].update(id=game, main_dol_sha256=hashlib.sha256(dol).hexdigest())
        port["slug"] = f"medabots-infinity-{game.lower()}"
        (ROOT / "game.json").write_text(json.dumps(port, indent=2) + "\n")
        prof = json.loads((ROOT / "lift/profile.json").read_text())
        prof["id"] = game
        (ROOT / "lift/profile.json").write_text(json.dumps(prof, indent=2) + "\n")
        path = ROOT / "android/res/values/strings.xml"
        tree = ET.parse(path)
        for el in tree.getroot():
            if el.get("name") in ("game_ids", "game_dols"):
                el[0].text = game if el.get("name") == "game_ids" else hashlib.sha256(dol).hexdigest()
        tree.write(path, encoding="utf-8", xml_declaration=True)
        print(f"The port is now for {game}")


main()
