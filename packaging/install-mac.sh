#!/bin/bash
# Explicit local install only. Keep previous bundles outside the DAW scan paths.
set -euo pipefail
cd "$(dirname "$0")/.."
build=$(cd "${1:-build-mac}" && pwd)
plug="$HOME/Library/Audio/Plug-Ins"
version=$(cat VERSION)
paths=(Components/Lexodrom.component VST3/Lexodrom.vst3)
for path in "${paths[@]}"; do
  src="$build/plugins/${path#*/}"
  dest="$plug/$path"
  codesign --verify --deep --strict "$src"
  test "$(plutil -extract CFBundleVersion raw "$src/Contents/Info.plist")" = "$version"
  test ! -L "$dest"
  if [[ -e "$dest" ]];then
    test "$(plutil -extract CFBundleIdentifier raw "$dest/Contents/Info.plist")" = "$(plutil -extract CFBundleIdentifier raw "$src/Contents/Info.plist")"
  fi
done
backup="$HOME/Library/Application Support/Lexodrom/Backups"
mkdir -p "$backup"
backup=$(mktemp -d "$backup/previous-XXXXXXXX")
echo "Backup directory $backup"
for path in "${paths[@]}";do
  name=${path#*/}
  src="$build/plugins/$name"
  dest="$plug/$path"
  mkdir -p "$plug/${path%/*}"
  if [[ -d "$dest" ]] && diff -qr "$dest" "$src" >/dev/null;then continue;fi
  stage=$(mktemp -d "$plug/${path%/*}/.lexodrom.XXXXXXXX")
  ditto "$src" "$stage/new"
  diff -qr "$src" "$stage/new"
  if [[ -d "$dest" ]];then mv "$dest" "$backup/$name";fi
  if ! mv "$stage/new" "$dest";then
    if [[ -d "$backup/$name" ]];then mv "$backup/$name" "$dest";fi
    exit 1
  fi
  rmdir "$stage"
  touch "$dest" "$plug/${path%/*}"
  codesign --verify --strict --deep "$dest"
done
