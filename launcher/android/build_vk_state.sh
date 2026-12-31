#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-only
# vk_state.cpp for the Android app: build_vk_state.sh NDK OUT.so
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
"$1/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android30-clang++" -std=c++20 -O2 -Wall -Wextra -shared -fPIC -fvisibility=hidden -static-libstdc++ "-ffile-prefix-map=$HERE=launcher/android" "$HERE/vk_state.cpp" -Wl,-soname,libvkfixn.so -Wl,--exclude-libs,ALL -Wl,--gc-sections -Wl,-z,max-page-size=16384 -s -o "$2"
