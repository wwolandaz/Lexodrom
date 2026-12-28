"""Generate scalar and guarded DSP kernels from the .dsp graphs. Python 3.9+."""

import argparse
from pathlib import Path
import tempfile
import re
from graph import Graph
from lowering import shared, vintage
from simplify import compact

root = Path(__file__).resolve().parents[1] / "engine"
graphs = root / "algorithms"


def pcm(graph, out, tag, rows):
    src = graph.body()
    indices = set(map(int, re.findall(r"d\.p\[(\d+)\]", src)))
    assert indices == set(range(len(rows))), tag

    def fold(m):
        _, value, live = rows[int(m[1])]
        return m[0] if live else f"({value})"

    name = "common" + "".join(part.capitalize() for part in tag.split("_"))
    body = re.sub(r"d\.p\[(\d+)\]", fold, src)
    source = f"""// Generated from PCM70/{tag}.dsp by tools/generate.py.
#include "graph.hpp"
namespace rg {{
Stereo {name}(Dsp &d, uint32_t n, int L, int /*mono*/) {{
{graph.readable(compact(body))}
}}
}} // namespace rg
"""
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


def generate(folder):
    out = folder / "optimized"
    for path in ("pcm70/hall", "pcm70/reverb", "pcm70/delay", "shared", "224x/graphs"):
        (out / path).mkdir(parents=True, exist_ok=True)
    layouts = ["// Generated from tools/layouts. X marks an editable graph position.",
               "namespace rg::factory {", "inline constexpr int X = unset;"]
    mono = ['#include "mix.hpp"', "namespace rg {"]
    includes = ['#include "arithmetic.hpp"', "namespace rg {"]
    for src in sorted(graphs.glob("*/*.dsp")):
        model, name = src.parent.name, src.stem
        scalar = folder / "algorithms" / model / (name + ".cpp")
        scalar.parent.mkdir(parents=True, exist_ok=True)
        if model == "224X":
            graph = Graph(src, 2112)
            scalar.write_text(graph.scalar())
            vintage(graph, out / "224x/graphs")
            mono.append(f'#include "graphs/{name}.inc"')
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
        graph = Graph(src, len(rows))
        scalar.write_text(graph.scalar())
        if model == "PCM70":
            group = (
                "hall"
                if name == "hall"
                else "reverb"
                if name in ("chamber", "plate")
                else "delay"
            )
            pcm(graph, out / "pcm70" / group, tag, rows)
        else:
            shared(graph, out / "shared", rows)
            includes.append(f'#include "{tag}.inc"')
    (out / "224x/kernels.cpp").write_text("\n".join(mono + ["}"]) + "\n")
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
            p.relative_to(root) for category in ("optimized", "algorithms")
            for p in (root / category).rglob("*")
            if p.suffix in {".inc", ".cpp"} and p.name not in manual
        } - files
        changed = []
        for f in sorted(files):
            dest = root / f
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
