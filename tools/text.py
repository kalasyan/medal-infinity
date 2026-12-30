#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The game's message files (event/msg/<language>/*.dat) to editable text and back.

    text.py export FOLDER OUT.json    FOLDER holds one language's .dat files, taken from your own disc
    text.py build  IN.json FOLDER     writes the .dat files

A file is a count, that many offsets, and messages of 16-bit big-endian Unicode, each ending in U+FF03. U+2193 is a new line
and U+25BC a wait for the button. The JSON holds the game's words: keep it out of git."""
import json, struct, sys
from pathlib import Path


def load(data):
    n = struct.unpack_from(">I", data)[0]
    at = [*struct.unpack_from(f">{n}I", data, 4), len(data)]
    return [data[a:b].decode("utf-16-be") for a, b in zip(at, at[1:])]


def dump(messages):
    at, offsets, body = 4 + 4 * len(messages), [], b""
    for m in messages:
        offsets.append(at + len(body))
        body += m.encode("utf-16-be")
    return struct.pack(f">I{len(messages)}I", len(messages), *offsets) + body


def main():
    if len(sys.argv) != 4 or sys.argv[1] not in ("export", "build"):
        raise SystemExit(__doc__)
    a, b = Path(sys.argv[2]), Path(sys.argv[3])
    if sys.argv[1] == "export":
        out = {}
        for p in sorted(a.glob("*.dat")):
            data = p.read_bytes()
            out[p.name] = load(data)
            if dump(out[p.name]) != data:
                raise SystemExit(f"{p.name} doesn't come back the same")
        b.write_text(json.dumps(out, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
        print(f"{len(out)} files, {sum(map(len, out.values()))} messages")
    else:
        b.mkdir(parents=True, exist_ok=True)
        for name, messages in json.loads(a.read_text(encoding="utf-8")).items():
            (b / Path(name).name).write_bytes(dump(messages))


main()
