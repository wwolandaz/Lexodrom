#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=${1:-build-mac}
version=$(cat VERSION)
mkdir -p dist
for ext in component vst3;do
  src="$build/plugins/Lexodrom.$ext"
  test "$(plutil -extract CFBundleVersion raw "$src/Contents/Info.plist")" = "$version"
  codesign --verify --strict --deep "$src"
  name=AU
  if [[ $ext == vst3 ]];then name=VST3;fi
  zip="dist/Lexodrom-$version-macOS-arm64-$name.zip"
  ditto -c -k --keepParent "$src" "$zip"
  unzip -tq "$zip"
done
