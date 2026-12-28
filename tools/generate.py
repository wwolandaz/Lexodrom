"""Regenerate the guarded DSP variants from the scalar graphs. Python 3.9+."""

import argparse
from pathlib import Path
import tempfile
import re
from lowering import shared, vintage
from simplify import compact

root = Path(__file__).resolve().parents[1] / "engine"
graphs = root / "algorithms"
target = root / "optimized"


def pcm(src, out, tag, rows):
    indices = set(map(int, re.findall(r"d\.p\[(\d+)\]", src)))
    assert indices == set(range(len(rows))), tag

    def fold(m):
        _, value, live = rows[int(m[1])]
        return m[0] if live else f"({value})"

    name = "common" + "".join(part.capitalize() for part in tag.split("_"))
    source = re.sub(r"d\.p\[(\d+)\]", fold, src).replace("kernel_PCM70_" + tag, name)
    header, body = source.split("){\n", 1)
    assert body.rstrip().endswith("}\n}")
    source = header + "){\n" + compact(body.rstrip()[:-3]) + "\n}\n}\n"
    hall = tag == "hall"
    (out / ("shared.cpp" if hall else tag + ".cpp")).write_text(source)
    with (out / ("layout.inc" if hall else tag + ".inc")).open("w") as f:
        for field in ("expected", "mask"):
            words = [
                0 if live else x if field == "expected" else -1 for _, x, live in rows
            ]
            words.extend([0] * (-len(words) % 16))
            extent = str(len(words)) if hall else ""
            print(
                "alignas(64) static constexpr int " + field + "[" + extent + "]={",
                file=f,
            )
            for i in range(0, len(words), 16):
                print("    " + ",".join(map(str, words[i : i + 16])) + ",", file=f)
            print("};", file=f)


def generate(out):
    for path in ("pcm70/hall", "pcm70/reverb", "pcm70/delay", "shared", "224x/graphs"):
        (out / path).mkdir(parents=True, exist_ok=True)
    layouts = ["// Generated from tools/layouts. X marks an editable graph position.",
               "namespace rg::factory {", "inline constexpr int X = unset;"]
    vintage(graphs / "224X", out / "224x/graphs")
    includes = ['#include "arithmetic.hpp"', "namespace rg {"]
    for src in sorted(graphs.glob("*/*.cpp")):
        model, name = src.parent.name, src.stem
        if model == "224X":
            continue
        tag = name if model == "PCM70" else model + "_" + name
        # Each layout word is either a guarded constant or a live parameter (*).
        data = Path(__file__).with_name("layouts") / (tag + ".layout")
        rows = [
            (i, 0 if x == "*" else int(x), x == "*")
            for i, x in enumerate(data.read_text().split())
        ]
        layouts.append(f"inline constexpr std::array<int, {len(rows)}> layout{model}_{name}{{")
        for i in range(0, len(rows), 16):
            layouts.append("    " + ", ".join(
                "X" if live else str(x) for _, x, live in rows[i : i + 16]) + ",")
        layouts.append("};")
        if model == "PCM70":
            group = (
                "hall"
                if name == "hall"
                else "reverb"
                if name in ("chamber", "plate")
                else "delay"
            )
            pcm(src.read_text(), out / "pcm70" / group, tag, rows)
        else:
            shared(src.read_text(), out / "shared", tag, rows)
            includes.append(f'#include "{tag}.inc"')
    layouts.append("} // namespace rg::factory")
    (out / "factory_layouts.inc").write_text("\n".join(layouts) + "\n")
    (out / "shared/kernels.cpp").write_text("\n".join(includes + ["}"]) + "\n")


def main():
    if not __debug__:
        raise SystemExit("Generator checks require normal Python mode")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp)
        generate(out)
        files = {p.relative_to(out) for p in out.rglob("*") if p.is_file()}
        manual = {"dispatch.cpp", "routes.cpp", "delay_routes.cpp"}
        stale = {
            p.relative_to(target) for p in target.rglob("*")
            if p.suffix in {".inc", ".cpp"} and p.name not in manual
        } - files
        changed = []
        for f in sorted(files):
            dest = target / f
            if not dest.exists() or dest.read_bytes() != (out / f).read_bytes():
                changed.append(str(f))
                if not args.check:
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_bytes((out / f).read_bytes())
        if stale or (changed and args.check):
            raise SystemExit(f"stale: {sorted(stale)}, changed: {changed}")
        print(f"{len(files)} generated files, {len(changed)} updated")


if __name__ == "__main__":
    main()
