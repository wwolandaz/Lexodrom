#!/bin/bash
# Run against the exact locally installed development bundles.
set -euo pipefail
cd "$(dirname "$0")/.."
build=$(cd "${1:-build-mac}" && pwd)
version=$(cat VERSION)
plug="$HOME/Library/Audio/Plug-Ins"
for path in Components/Lexodrom.component VST3/Lexodrom.vst3;do
  diff -qr "$plug/$path" "$build/plugins/${path#*/}"
done
ctest --test-dir "$build" --output-on-failure
ref="$PWD/tests/golden"
mkdir -p "$build/results"
cd "$build/results"
for i in {1..15};do
  if auval -v aufx Lxdr Rlex >auval.txt 2>&1 && grep -q "Component Version: $version " auval.txt;then break;fi
  sleep 1
done
grep "Component Version: $version " auval.txt
grep 'AU VALIDATION SUCCEEDED' auval.txt
if command -v validator >/dev/null;then
  validator "$plug/VST3/Lexodrom.vst3" >validator.txt 2>&1
  grep 'Result:' validator.txt
fi
"$build/tests/smoke" >smoke.txt 2>&1
"$build/tests/vst_smoke" "$plug/VST3/Lexodrom.vst3" >vst_smoke.txt 2>&1
cat smoke.txt vst_smoke.txt
host="$build/tests/regression"
"$host" legacy "$ref/0.1.18.lxd" 0
"$host" names 0 0 >names.tsv
cmp names.tsv "$ref/names.tsv"
pids=()
for i in {0..4};do
  "$host" "$i" 299 5 >"job$i.tsv" 2>"job$i.log" &
  pids+=($!)
done
failed=0
for pid in "${pids[@]}";do wait "$pid" || failed=1;done
cat job*.log
(( !failed )) || exit 1
head -1 "$ref/results.tsv" >results.tsv
LC_ALL=C sort -k1,1n -k3,3n -k4,4n job{0,1,2,3,4}.tsv >>results.tsv
cmp results.tsv "$ref/results.tsv"
echo "1196 AU vs VST3 comparisons and golden metrics passed"
