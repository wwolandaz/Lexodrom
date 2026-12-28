"""Arithmetic lowering for guarded 300L/480L kernels and mono 224X graphs."""

import re
from simplify import compact


def shared(src, out, tag, rows):
    name = tag.replace("_", "/", 1)
    model, algorithm = name.split("/")
    n = len(rows)
    kernel = "kernel_" + tag
    fast = "fast_" + tag
    signature = "(Dsp &d,uint32_t n,int L,int R)"
    split = "Stereo " + kernel + signature + "{"
    assert src.count(split) == 1
    body = src.split(split)[1].rstrip().removesuffix("}").strip()
    # The normal Lexodrom engine has no missing-input injector. This diagnostic
    # pass propagates only false bits from the zero-initialized invalidity map.
    if name == "480L/plate":
        assert (
            "const bool z0=" in body
            and "std::copy_n(invalid,22,d.invalid);" in body
        )
        body = body.split("std::copy_n(invalid,22,d.invalid);")[1].replace(
            "return {muteL?0:out.left,muteR?0:out.right};", "return out;"
        )
        assert "invalid" not in body and "mute" not in body
    gains = set(
        map(int, re.findall(r"Dsp::mac(?:18|20)\([^,]+,(?:d\.)?p\[(\d+)\]", body))
    )
    assert body.count("Dsp::mac") == len(
        re.findall(r"Dsp::mac(?:18|20)\([^,]+,(?:d\.)?p\[\d+\]", body)
    ) + int(algorithm == "multitap")
    assert set(re.findall(r"Dsp::mac(?:18|20)\([^,]+,[^,]+,\(?(\d+)", body)) <= {
        "16",
        "128",
        "256",
    }
    words = set(map(int, re.findall(r"\bp\[(\d+)\]", body)))
    assert max(words) < n

    def fold(m):
        _, val, dyn = rows[int(m[1])]
        return m[0] if dyn else f"({val})"

    body = re.sub(r"\b(?:d\.)?p\[(\d+)\]", fold, body).replace(
        "Dsp::mac", "fast422::mac"
    )
    body = body.replace(
        "auto &s=d.s; auto &p=d.p; auto &a=d.a; auto &b=d.b;",
        "auto &s=d.s; const auto &p=d.p;",
    )
    body = body.replace("d.a[", "a[").replace("d.b[", "b[")
    if model == "300L":
        body = body.replace("fast422::mac20", "Dsp::mac20")
        gains = set()
        lines = [f"bool check_{tag}(const int* p){{"]
    else:
        lines = [f"Stereo {kernel}{signature};", f"Stereo {fast}{signature}{{"]
    assert body.endswith("}")
    origin = []
    mask = []
    for i, x, dyn in rows:
        if i in gains and not dyn:
            assert -1024 <= x < 1024
        if i not in words or (dyn and i not in gains):
            origin.append(0)
            mask.append(0)
        elif dyn:
            origin.append(-1024)
            mask.append(-2048)
        else:
            origin.append(x)
            mask.append(-1)
    for arr, key in [(origin, "origin"), (mask, "mask")]:
        arr.extend([0] * (-n % 16))
        lines.append(f"    alignas(64) static constexpr int {key}[]={{")
        for i in range(0, len(arr), 16):
            lines.append("        " + ",".join(map(str, arr[i : i + 16])) + ",")
        lines.append("    };")
    if model == "300L":
        lines.extend(
            [
                "    return fast422::matches(p,origin,mask);",
                "}",
                f"Stereo {fast}{signature}{{",
                "#ifdef TRACE_ROUTES",
                f"    if(!check_{tag}(d.p))std::abort();",
                "#endif",
            ]
        )
    else:
        lines.extend(
            [
                "    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {",
                "#ifdef TRACE_ROUTES",
                f'        fast422::miss("{tag}",d.p,origin,mask,{n});',
                "#endif",
                f"        return {kernel}(d,n,L,R);",
                "    }",
            ]
        )
    lines.extend(
        [
            "    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();",
            compact(body.removesuffix("}")),
            "}",
        ]
    )
    (out / (tag + ".inc")).write_text("\n".join(lines) + "\n")


rails = (-262144, 262143)
word = (-32768, 32767)


def inside(r, b):
    return b[0] <= r[0] and r[1] <= b[1]


def limited(v):
    return max(rails[0], min(rails[1], v))


def term(x, g):
    m = abs(g)
    return (-1 if g < 0 else 1) * (
        (m // 4) * x + ((x >> 1) if m & 2 else 0) + ((x >> 2) if m & 1 else 0)
    )


def transform(body):
    ranges = {"(0)": (0, 0), "L": word, "s[0]": word}
    lines = []
    fixed = dynamic = omitted = stores = 0
    for line in body.splitlines():
        s = line.strip()
        match = re.fullmatch(r"const int (v\d+)=(.*);", s)
        if match:
            name, expression = match.groups()
            if re.fullmatch(r"a\[\(n-(?:\(\d+\)|p\[\d+\])\)&65535\]", expression):
                ranges[name] = word
            elif expression.endswith(">>3"):
                x = expression[:-3]
                assert inside(ranges[x], rails)
                ranges[name] = tuple(v >> 3 for v in ranges[x])
            else:
                a, x, g = re.fullmatch(
                    r"Dsp::mix16\(([^,]+),([^,]+),(.+)\)", expression
                ).groups()
                assert inside(ranges[a], rails) and inside(ranges[x], word)
                if re.fullmatch(r"p\[\d+\]", g):
                    dynamic += 1
                    ranges[name] = rails
                    expr = f"fast423::mix({a},{x},{g})"
                else:
                    fixed += 1
                    gain = int(g[1:-1])
                    assert abs(gain) <= 64
                    lo, hi = sorted(term(v, gain) for v in ranges[x])
                    r = (ranges[a][0] + lo, ranges[a][1] + hi)
                    clip = not inside(r, rails)
                    omitted += not clip
                    ranges[name] = tuple(map(limited, r))
                    expr = f"fast423::fixed<{gain},{str(clip).lower()}>({a},{x})"
                line = line.replace(expression, expr)
        elif s.startswith("a["):
            assert inside(ranges[s.split("=")[1][:-1]], word)
            stores += 1
        elif s.startswith("const int t0="):
            ranges["t0"] = ranges[s[13:-1]]
        elif s == "s[0]=t0;":
            assert inside(ranges["t0"], word)
        elif s.startswith(("auto &s=", "auto &p=")):
            line = (
                "    "
                + ("auto &s=d.s; " if "auto &s=" in s else "")
                + "const auto &p=d.p; int* __restrict a=d.a.data();"
            )
        else:
            assert not s or s.startswith(("int out[", "out[", "return {")), s
        lines.append(line)
    assert dynamic + fixed == body.count("Dsp::mix16") and stores > 0
    return "\n".join(lines), (fixed, dynamic, omitted, stores)


def vintage(src, out):
    inc = ['#include "mix.hpp"', "namespace rg {"]
    for file in sorted(src.glob("*.cpp")):
        name = file.stem
        old = f"kernel_224X_{name}"
        new = f"fast_224X_{name}"
        sig = "(Dsp &d,uint32_t n,int L,int R)"
        decl = f"Stereo {old}{sig}"
        text = file.read_text().replace("int /*mono*/", "int R")
        body = text.split(decl + "{")[1].rstrip()
        assert body.endswith("}\n}")
        result, stats = transform(body[:-3])
        # A wide public API input may overflow old intermediate products.
        # Keep its exact legacy semantics. All writes still narrow by >>3.
        code = f"""// 224X {name} · generated from {file.name}
{decl};
Stereo {new}{sig}{{
    if(unsigned(L)+32768u>=65536u) [[unlikely]] return {old}(d,n,L,R);
{compact(result)}
}}
"""
        (out / (name + ".inc")).write_text(code)
        inc.append(f'#include "graphs/{name}.inc"')
    (out.parent / "kernels.cpp").write_text("\n".join(inc + ["}"]) + "\n")
