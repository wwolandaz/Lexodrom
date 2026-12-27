#!/bin/bash
# Run only in a disposable Wine prefix created for this project.
set -euo pipefail
cd "$(dirname "$0")/.."
build=$(cd "${1:-build-win}" && pwd)
export WINEPREFIX="$build/test-wine" WINEDEBUG=-all WINEDLLOVERRIDES='mscoree,mshtml='
mkdir -p "$build/results"
if [[ ! -f "$WINEPREFIX/system.reg" ]];then wineboot -i;fi
wine "$build/tests/text_test.exe"
wine "$build/tests/sync_test.exe"
wine "$build/tests/state_test.exe"
wine "$build/tests/units_test.exe"
wine "$build/tests/factory_test.exe"
wine "$build/tests/editor_test.exe"
base="dist/Lexodrom-$(cat VERSION)-Windows-x64-VST3"
tmp=$(mktemp -d "$build/results/zip-XXXXXXXX")
unzip -q "$base.zip" -d "$tmp"
dll='Contents/x86_64-win/Lexodrom.vst3'
wine "$build/tests/winhost.exe" "$(winepath -w "$tmp/Lexodrom.vst3/$dll")" >"$build/results/zip.tsv"
wine "$base-Setup.exe" /S
dest="$WINEPREFIX/drive_c/Program Files/Common Files/VST3/Lexodrom.vst3"
diff -qr "$tmp/Lexodrom.vst3/Contents" "$dest/Contents"
wine "$build/tests/winhost.exe" "$(winepath -w "$dest/$dll")" >"$build/results/setup.tsv"
cmp "$build/results/zip.tsv" "$build/results/setup.tsv"
cmp <(head -299 "$build/results/setup.tsv") <(head -299 tests/golden/windows.tsv)
tail -3 "$build/results/setup.tsv"
