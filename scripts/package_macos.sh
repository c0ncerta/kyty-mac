#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Experimental local .app/.dmg staging from a Qt-enabled x86-64 build.
# No third-party runtimes, game files, caches or captures are copied from a
# developer's working directory; only CMake-installed files enter the image.
set -euo pipefail

if [[ $# != 2 ]] || [[ "$(uname -s)" != Darwin ]]; then
    echo "Usage (macOS): $0 <configured x86_64 build directory> <output.dmg>" >&2
    exit 2
fi

root="$(cd "$(dirname "$0")/.." && pwd)"
build="$(cd "$1" && pwd)"
output="$(cd "$(dirname "$2")" && pwd)/$(basename "$2")"
[[ "$output" = *.dmg && ! -e "$output" ]] || {
    echo "Output must be a new .dmg path" >&2
    exit 2
}
grep -q '^KYTY_BUILD_LAUNCHER:BOOL=ON$' "$build/CMakeCache.txt" || {
    echo "Configure this build with -DKYTY_BUILD_LAUNCHER=ON and an x86-64 Qt SDK" >&2
    exit 2
}
grep -q '^CMAKE_OSX_ARCHITECTURES:STRING=x86_64$' "$build/CMakeCache.txt" || {
    echo "Expected x86_64 guest runtime (Rosetta on Apple Silicon)" >&2
    exit 2
}

stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT
cmake --build "$build" --target launcher
cmake --install "$build" --prefix "$stage"
app="$stage/Kyty-Mac.app"
guest="$app/Contents/MacOS/kyty_emulator"
test -f "$guest"
lipo -verify_arch x86_64 "$guest"
# macdeployqt / CMake install can re-sign or modify helper executables. Restore
# their own entitlements first, then sign the outer bundle without --deep so
# nested executable entitlements remain intact.
for binary in "$guest" "$stage/kyty_emulator"; do
    if [[ -f "$binary" ]]; then
        codesign -s - --force --options runtime \
            --entitlements "$root/src/macos_jit.entitlements" "$binary"
        codesign --verify --strict "$binary"
    fi
done
codesign -s - --force "$app"
codesign --verify --deep --strict "$app"

# Retain the full staged install tree so licenses and optional support files
# stay alongside the app. This is an ad-hoc signed local image, not notarized.
hdiutil create -format UDZO -volname "PS5 Emulator Development Build" \
    -srcfolder "$stage" "$output"
echo "Created local, ad-hoc signed development image: $output"
