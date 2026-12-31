<div align="center">

<img src="launcher/icon.png" alt="Medal Infinity" width="128">

# Medal Infinity

A native Android version of the GameCube game *Medabots Infinity*, in English and Spanish

[![Available on Recompa](https://recompa.app/badge-en.svg)](https://recompa.app/port/medal-infinity/)

[Español](README.es.md)

</div>

**The game isn't included.** You need your own USA disc. This is an unofficial fan project. It isn't affiliated with, or endorsed by, the owners of the game.

## Based on Nimbus's port

This is a modified version of **[Bionicle-GC-Recomp](https://github.com/thebabyhippo303/Bionicle-GC-Recomp)** by
**[thebabyhippo303 and the Nimbus Recomp Project](https://nimbusrecomp.org)**, by way of our
[version for the European disc](https://github.com/kalasyan/bionicle-gc-recomp-eu). They made the port it starts from, its launchers and every tool it stands on:

- [Nimbus Lifter](https://github.com/thebabyhippo303/Nimbus-Lifter), which translates the game's PowerPC code to C
- [Kami-No-Shinden](https://github.com/thebabyhippo303/Kami-No-Shinden), the GameCube host
- [Eye of Providence](https://github.com/thebabyhippo303/eye-of-providence), the Vulkan renderer

This one isn't made or endorsed by them, so please report its problems here and not to them.

## Playing on Android

You need Android 11 or newer on a 64-bit ARM device with Vulkan 1.1, and your own disc: the **USA** one, with code **`GM6EE9`**. No other version works.

1. Download the APK from the [latest release](https://github.com/kalasyan/medal-infinity/releases/latest) and install it. You can also [build it](#building).
2. Open it, tap **Choose Disc…** and pick your disc: ISO, GCM, NKit, RVZ, WIA, CISO or GCZ, or a ZIP, 7z or RAR with one inside. The app checks it.
3. Tap **Play**. **Language**, on the same screen, chooses between English and Spanish.

The app doesn't need access to all your files. It only asks for it if you use **Find My Files**, which looks for the disc by itself.

## Status

**Playable on Android** (version 0.1.3. The game part is that of 0.1.2, played on an AYN Thor and an AYANEO KONKR Pocket FIT).

| | |
| :--- | :--- |
| Speed | 60 fps on both |
| Picture, music, sound effects | Work |
| Whole game | Not played to the end yet |
| Linux and Windows | Untested |

## The Spanish text

The disc has no Spanish. `text/es` has our own translation, message by message, and `text/letters.json` how to put together the letters the game's fonts lack.
The app lays it over the disc in memory and never writes to your file. A few words are pictures in the game and stay in English, like TIME and the labels of the
results screen.

## What this version changes

Besides the game itself and the Spanish text, compared to Nimbus's port (changes since 2026-12-30; all of them in [`patches/`](patches) and in the history):

- Songs are read at the drive's speed, so the music goes on after a pause.
- On Qualcomm GPUs the draw settings are sent again after each pipeline change; without it parts of the picture were missing.
- The disc you choose is read through the access Android gives for that one file.
- The first controller you use is player 1.
- The app's screens are also in Spanish.

## Building

    python3 build.py package --disc DISC --platform android --as-released

[`docs/BUILDING.md`](docs/BUILDING.md) has what it needs.

## No game data

There is no game code or art in this repository. The app in the releases has the game's program translated to native code, but not the disc or its art, sound or
movies: it doesn't work without a disc.

## License

**GPL-3.0-only** ([`LICENSE`](LICENSE)), the same as the original. Third-party parts are in [`PROVENANCE.md`](PROVENANCE.md), with their licenses in `LICENSES/`.
The game and its name belong to their owners.

The Game Boy Advance games of the series are in [Medal Core](https://github.com/kalasyan/medal-core).
