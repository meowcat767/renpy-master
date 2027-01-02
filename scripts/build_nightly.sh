# Copyright (c) 2027 nullptr developments
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of
# this software and associated documentation files (the "Software"), to deal in
# the Software without restriction, including without limitation the rights to
# use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
# the Software, and to permit persons to whom the Software is furnished to do so,
# subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
# COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
# IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.


#!/bin/bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILDER="${1:?Path to renpy-build checkout is required}"
ASSET_DIR="${2:?Output directory is required}"
PLATFORMS="linux,windows,android,web"
ANDROID_NDK_VERSION="android-ndk-r29"
CCACHE_DIR="${CCACHE_DIR:-${RUNNER_TEMP:-$HOME/.cache}/renpy-ccache}"

mkdir -p "$CCACHE_DIR"
export CCACHE_DIR

if [ ! -f "$BUILDER/prepare.sh" ] || [ ! -f "$BUILDER/build.sh" ]; then
    echo "The renpy-build checkout is incomplete: $BUILDER" >&2
    exit 1
fi

# Skip the builder's maintainer-specific nightly checkout and use this workspace instead.
mv "$BUILDER/nightly" "$BUILDER/.nightly-disabled"
restore_nightly() {
    if [ -d "$BUILDER/.nightly-disabled" ] && [ ! -e "$BUILDER/nightly" ]; then
        mv "$BUILDER/.nightly-disabled" "$BUILDER/nightly"
    fi
}
trap restore_nightly EXIT

# Ubuntu 24.04 does not provide SDL3 development packages. Remove those
# dependencies so renpy-build uses its source-built SDL3 and SDL3_image.
sed -i '/libsdl3-dev/d; /libsdl3-image-dev/d' "$BUILDER/prepare.sh"
if grep -Eq 'libsdl3(-image)?-dev' "$BUILDER/prepare.sh"; then
    echo "SDL3 apt dependencies remain in $BUILDER/prepare.sh." >&2
    exit 1
fi

# Ubuntu 24.04 binutils rejects FFmpeg 4.3.1 assembly relocations when
# its static libraries are linked into Ren'Py's shared extensions.
# Rebuild the Linux FFmpeg libraries with PIC and without assembly.
python3 - "$BUILDER/tasks/ffmpeg.py" <<'PY'
from pathlib import Path
import sys

path = Path(sys.argv[1])
text = path.read_text()

build_start = text.index("def build(c: Context):")
build_end = text.index('@task(platforms="web")', build_start)
build_text = text[build_start:build_end]

if '--extra-cflags="{{ CFLAGS }}"' not in build_text:
    raise RuntimeError("FFmpeg CFLAGS configure option was not found")
if '--extra-cxxflags="{{ CFLAGS }}"' not in build_text:
    raise RuntimeError("FFmpeg CXXFLAGS configure option was not found")
if '--enable-pic\n        --enable-static' not in build_text:
    raise RuntimeError("FFmpeg PIC/static configure options were not found")

build_text = build_text.replace(
    '--extra-cflags="{{ CFLAGS }}"',
    '--extra-cflags="{{ CFLAGS }} -fPIC"',
)
build_text = build_text.replace(
    '--extra-cxxflags="{{ CFLAGS }}"',
    '--extra-cxxflags="{{ CFLAGS }} -fPIC"',
)
build_text = build_text.replace(
    '--enable-pic\n        --enable-static',
    '--enable-pic\n'
    '{% if c.platform == "linux" %}\n'
    '        --disable-asm\n'
    '{% endif %}\n'
    '        --enable-static',
    1,
)

text = text[:build_start] + build_text + text[build_end:]
path.write_text(text)
PY

(cd "$BUILDER" && bash prepare.sh)
ccache --max-size=1G
ccache --zero-stats
restore_nightly
trap - EXIT

mkdir -p "$BUILDER/tars"
curl --fail --location --retry 5 \
    "https://dl.google.com/android/repository/$ANDROID_NDK_VERSION-linux.zip" \
    --output "$BUILDER/tars/$ANDROID_NDK_VERSION-linux.zip"
curl --fail --location --retry 5 \
    https://github.com/mmozeiko/build-angle/releases/download/2026-12-06/angle-x64-2026-12-06.zip \
    --output "$BUILDER/tars/angle-x64-2026-12-06.zip"

if [ -e "$BUILDER/renpy" ] || [ -L "$BUILDER/renpy" ]; then
    rm -rf "$BUILDER/renpy"
fi
ln -s "$ROOT" "$BUILDER/renpy"

export RENPY_DEPS_INSTALL="/usr::/usr/lib/x86_64-linux-gnu/"
export RENPY_CYTHON=cython
export RENPY_SIMPLE_EXCEPTIONS=1

bash "$BUILDER/build.sh" --platforms "$PLATFORMS"
ccache --show-stats

PKG_CONFIG_DIRS="$(find "$BUILDER/tmp/host" "$BUILDER/tmp/install.linux-x86_64" -type f -name '*.pc' -printf '%h\n' | sort -u | paste -sd: -)"
SYSTEM_PKG_CONFIG_PATH="/usr/lib/x86_64-linux-gnu/pkgconfig:/usr/share/pkgconfig:/usr/lib/pkgconfig"
export PKG_CONFIG_PATH="$PKG_CONFIG_DIRS${PKG_CONFIG_DIRS:+:}${SYSTEM_PKG_CONFIG_PATH}${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"

if ! pkg-config --print-errors --exists sdl3 sdl3-image libjpeg; then
    echo "SDL3 or libjpeg pkg-config files were not found." >&2
    find "$BUILDER/tmp/host" -type f -name '*.pc' -print >&2
    find "$BUILDER/tmp/install.linux-x86_64" -type f -name '*.pc' -print >&2
    exit 1
fi

pkg-config --modversion sdl3 sdl3-image libjpeg

PYTHON="$ROOT/lib/py3-linux-x86_64/python"
if [ ! -x "$PYTHON" ]; then
    echo "The cross-build did not produce $PYTHON" >&2
    exit 1
fi

"$PYTHON" -c "import renpy.pygame.image"

"$PYTHON" distribute.py --nightly --vc-version-only
bash "$ROOT/sphinx/build.sh"
"$PYTHON" -O distribute.py --fast --nightly --nosign --platforms "$PLATFORMS"

VERSION="$("$PYTHON" -O distribute.py --print-version)"
DESTINATION="$ROOT/dl/$VERSION-fast"
mkdir -p "$ASSET_DIR"
cp "$DESTINATION/renpy-$VERSION-sdk.zip" "$ASSET_DIR/diva3d-nightly-sdk.zip"
cp "$DESTINATION/renpy-$VERSION-sdk.tar.bz2" "$ASSET_DIR/diva3d-nightly-sdk.tar.bz2"
cp "$DESTINATION/renpy-$VERSION-rapt.zip" "$ASSET_DIR/diva3d-nightly-android.zip"
cp "$DESTINATION/renpy-$VERSION-web.zip" "$ASSET_DIR/diva3d-nightly-web.zip"

if [ -n "${GITHUB_OUTPUT:-}" ]; then
    printf 'version=%s\n' "$VERSION" >> "$GITHUB_OUTPUT"
fi
