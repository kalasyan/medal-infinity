# Building from source

You need Linux (or WSL on Windows), about 5 GB of free space for each game, and your own disc of the game as an `.iso`,
`.gcm` or `.nkit.iso`, or a `.zip` or `.7z` with one of those inside.

## Install the tools

On Ubuntu or Debian:

```sh
sudo apt install python3 python3-pil git patch build-essential clang-20 lld-20 llvm-20 cmake ninja-build p7zip-full zstd \
  libx11-dev libxext-dev libxcursor-dev libxi-dev libxrandr-dev libxss-dev libxtst-dev libxkbcommon-dev \
  libwayland-dev wayland-protocols libdecor-0-dev libegl-dev libgl-dev libdrm-dev libgbm-dev
```

For the Windows program, also get [llvm-mingw](https://github.com/mstorsjo/llvm-mingw/releases) (the `ucrt` build for
Linux) and set `LLVM_MINGW` to its folder.

For the Android app, also get JDK 17 or newer, the Android NDK r29, and the Android SDK with build-tools and platform
35. Set `ANDROID_NDK`, `ANDROID_SDK_ROOT` and `JAVA_HOME` to their folders.

## Build

```sh
python3 build.py package --disc GAME.iso --as-released
python3 build.py package --disc GAME.iso --platform windows --as-released
python3 build.py package --disc GAME.iso --platform android --as-released
```

The finished program goes to `dist/`. The first build translates the whole game, which takes several minutes.

`--as-released` uses the exact versions in `versions.json`. Without it the newest ones are used, and the patches in `patches/`
may not fit a newer host.

The Android app is signed with a key made on your computer, in `work/android-signing/`. An app signed with one key
can't update an app signed with another. To use your own key, name it `port` inside the keystore and set
`ANDROID_KEYSTORE` and `ANDROID_KEYSTORE_PASSWORD`.

## Before you publish changes

```sh
python3 build.py check
```

This looks for files without a license, passwords and keys, personal details such as home folder paths, and anything
that came from the game. Never publish `work/`: it holds code generated from your disc.

## Publishing a release

Attach `recompa.json` to every GitHub release, next to the `.apk`. [Recompa](https://recompa.app/sdk/) reads the app's description
and the disc it needs from there. After changing the file, check it:

```sh
pipx run check-jsonschema --schemafile https://recompa.app/schema/recompa.json recompa.json
```
