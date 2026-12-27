#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=${1:-build-win}
version=$(cat VERSION)
base="Lexodrom-$version-Windows-x64-VST3"
payload=$(cd "$build/plugins/Lexodrom.vst3" && pwd)
test -s "$payload/Contents/x86_64-win/Lexodrom.vst3"
mkdir -p dist
out="$PWD/dist"
tmp=$(mktemp -d "$out/.lexodrom.XXXXXXXX")
trap 'rm -rf "$tmp"' EXIT
(cd "$payload/.."; zip -Xqr "$tmp/$base.zip" Lexodrom.vst3)
unzip -q "$tmp/$base.zip" -d "$tmp/check"
diff -qr "$payload" "$tmp/check/Lexodrom.vst3"
makensis -V2 "-DARTIFACT=$tmp/$base-Setup.exe" "-DEDITION=Windows x64" "-DLEXODROM_VERSION=$version" "-DPAYLOAD=$payload" "-DWELCOME_TEXT=Install Lexodrom $version with the native editor for 64-bit Windows." packaging/windows.nsi
mv "$tmp/$base.zip" "$tmp/$base-Setup.exe" "$out/"
