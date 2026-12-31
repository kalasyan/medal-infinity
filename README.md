# Medabots Infinity (GameCube)

A native port of *Medabots Infinity*, made from your own disc. It plays the USA disc (`GM6EE9`), in the disc's own
language or in Spanish, and is tested on an AYN Thor.

It is a modified version of [Bionicle-GC-Recomp](https://github.com/thebabyhippo303/Bionicle-GC-Recomp) by
[thebabyhippo303 and the Nimbus Recomp Project](https://nimbusrecomp.org), by way of our version for the European disc of
BIONICLE. They made the port, its launchers and the tools it stands on: Nimbus Lifter, Kami-No-Shinden and Eye of Providence.
This one isn't made or endorsed by them.

## Building

    python3 build.py package --disc DISC --platform android --as-released

[`docs/BUILDING.md`](docs/BUILDING.md) has what it needs.

## The Spanish text

The disc has no Spanish. `text/es` has our translation, message by message, and `text/letters.json` how to put together the
letters the game's fonts lack. `tools/text_pack.py` makes one file of them, and the host lays it over the disc in memory
(`patches/host-text-pack.patch`): the player's disc is never written to. A few words are pictures in the game and stay in English,
like TIME and the labels of the results screen.

Still to do: `patches/shaders.db`, the optional list of shaders.

## No game data

There is no game code or art in this repository.

## License

**GPL-3.0-only** (`LICENSE`), the same as the original. Third-party parts are in [`PROVENANCE.md`](PROVENANCE.md), with their
licenses in `LICENSES/`.
