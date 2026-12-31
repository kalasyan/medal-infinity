#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Make the text pack the host lays over the disc (patches/host-text-pack.patch has the format).

    text_pack.py text/es OUT.bin

text/es/<file>.json maps a message's number to its new text, for each of the game's message files. text/letters.json says how to
draw the letters the game's fonts lack out of the ones they have. Neither has anything of the game's."""
import json, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def pack(folder, letters):
    out, files = b"MTXP0001", sorted(folder.glob("*.json"))
    out += struct.pack(">H", len(files))
    for p in files:
        name = f"event/msg/English/{p.stem}.dat".encode()
        messages = {int(k): v for k, v in json.loads(p.read_text(encoding="utf-8")).items()}
        out += bytes([len(name)]) + name + struct.pack(">H", len(messages))
        for i, text in sorted(messages.items()):
            if text[-1] != "\uff03":
                raise SystemExit(f"{p.name} {i}: a message ends in \uff03")
            data = text.encode("utf-16-be")
            out += struct.pack(">HH", i, len(data) // 2) + data
    out += bytes([len(letters)])
    for f in letters:
        out += struct.pack(">4IB", f["address"], f["packed"], f["size"], f["sum"], len(f["letters"]))
        for new in f["letters"]:
            out += struct.pack(">HHBB", ord(new["letter"]), ord(new["instead_of"]), new["width"], len(new["steps"]))
            for s in new["steps"]:
                if "from" in s:
                    out += struct.pack(">BH7bB", 0, ord(s["from"]), *s["take"], *s["put"], s.get("flip", 0))
                else:
                    rows = s["draw"]
                    out += struct.pack(">BbbBBBB", 1, *s["at"], s["ink"], s["edge"], len(rows[0]), len(rows))
                    out += b"".join(struct.pack(">H", int(r, 2)) for r in rows)
    return out


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    data = pack(Path(sys.argv[1]), json.loads((ROOT / "text/letters.json").read_text(encoding="utf-8")))
    Path(sys.argv[2]).write_bytes(data)
    print(f"{len(data)} bytes")
