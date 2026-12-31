# Provenance

Modified from https://github.com/thebabyhippo303/Bionicle-GC-Recomp at commit `3fec30cf4772ba0dddd810df5aac6b38cffff251`, by the Nimbus Recomp Project, GPL-3.0-only.

## Game input (not in this repository)

- Medabots Infinity, GameCube, USA, `GM6EE9`. SHA-256 of `main.dol`: `6945911b85ffc3d7df025f99d10646024c3a3a830ae65f7f97d0c3ee5bcc0b25`

`build.py` checks the game ID and `main.dol` before it uses a disc.

## Parts fetched when building

| Part | Source | Revision |
| :--- | :--- | :--- |
| Host | https://github.com/thebabyhippo303/Kami-No-Shinden | `5edcd97a8040bb4d02544514998df20b15785244`, with the patches of `patches/`: `host-pal`, `host-text-pack`, `host-song-reads`, `host-z-held-disc` and `host-z-player-order` |
| Renderer | https://github.com/thebabyhippo303/eye-of-providence | `v0.1.21`; in the Android app its library opens Vulkan through ours, see below |
| Lifter | https://github.com/thebabyhippo303/Nimbus-Lifter | `3afce85e80091062fe991789825548c9d95c1408` |
| SDL 3.4.10 | https://github.com/libsdl-org/SDL | `12b34280415ec8418c864408b93d008a20a6530687ee613d60bfbd20411f2785` (archive SHA-256) |

The Android app's `libsagas_live_graphics.so` is the published one with one name changed by `build.py`: `libvulkan.so` is now
`libvkfixn.so`, built from `launcher/android/vk_state.cpp`. That library passes everything on to the system's Vulkan and, on
Qualcomm GPUs, sends the draw settings again after each pipeline change. Without it an AYN Thor (Adreno 740, driver 676.53)
leaves out parts of the picture, such as a character's face.

## Third-party files in this repository

| File | What it is | License |
| :--- | :--- | :--- |
| `launcher/src/stb_truetype.h` | Font drawing, by Sean Barrett | MIT or Unlicense |
| `launcher/src/tnrp_fonts.inc` | The Lato font, by Łukasz Dziedzic | OFL-1.1 |
| `launcher/import/src/launcher/vendor/zstd` | zstd, for compressed discs and the program's own package, by Meta Platforms, Inc. and affiliates | BSD-3-Clause |
| `launcher/import/src/launcher/vendor/lzma` | LZMA SDK, for 7z archives and compressed discs, by Igor Pavlov | LZMA-SDK-9.22 |
| `launcher/import/src/launcher/vendor/bzip2` | bzip2, for compressed discs, by Julian R Seward | bzip2-1.0.6 |
| `launcher/import/src/third_party/unrar` | UnRAR 7.3.2, opens RAR archives. It may not be used to make a RAR archiver, by Alexander Roshal | LicenseRef-UnRAR |

The icons are drawn by a program from the game's name and code. They contain no game art.

The Spanish text (`text/`) is this project's own translation. The added letters are described as pieces of the game's own; the
fonts themselves are only in the player's disc.
