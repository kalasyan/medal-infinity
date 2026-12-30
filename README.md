# Medabots Infinity (GameCube)

A native port of *Medabots Infinity*, made from your own disc. **Not started yet: this is the template, waiting for a disc.**

It is a modified version of [Bionicle-GC-Recomp](https://github.com/thebabyhippo303/Bionicle-GC-Recomp) by
[thebabyhippo303 and the Nimbus Recomp Project](https://nimbusrecomp.org), by way of our version for the European disc of
BIONICLE. They made the port, its launchers and the tools it stands on: Nimbus Lifter, Kami-No-Shinden and Eye of Providence.
This one isn't made or endorsed by them.

## Starting with a disc

    python3 tools/new_disc.py DISC          # what the disc is
    python3 tools/new_disc.py DISC --set    # make it the disc this port is for

Then make `lift/gx.json` with the lifter's `chain/dgx/dgx_game.py`, and build as in [`docs/BUILDING.md`](docs/BUILDING.md)
with `--as-released`.

Still to do: the icons, which are BIONICLE's, and `patches/shaders.db`, the optional list of shaders.

## No game data

There is no game code or art in this repository.

## License

**GPL-3.0-only** (`LICENSE`), the same as the original. Third-party parts are in [`PROVENANCE.md`](PROVENANCE.md), with their
licenses in `LICENSES/`.
