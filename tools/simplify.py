"""Simplify straight-line DSP temporaries after route specialization.

Only the small expression language emitted by the graph generators is pure.
Treat every other statement as an ordering barrier, including writes through
different indices of a delay line. Keep the original IDs for scalar cross-checks.
"""

from collections import Counter
import re

TEMP = re.compile(r"\b(?:v|t|next)\d+\b")
DECL = re.compile(r"const int ((?:v|t|next)\d+)=(.+);")
NUMBER = re.compile(r"-?\d+")
STATE = r"(?:d\.)?s\[\d+\]"
PARAM = r"(?:d\.)?p\[\d+\]"
RING = rf"(?:d\.)?[ab]\[\(n[+-](?:\d+|{PARAM})\)&\d+\]"
ATOM = re.compile(rf"(?:[LR]|gain|{STATE}|{PARAM}|{RING})")
STORE = re.compile(rf"({STATE})=(\w+);")
SELECT = re.compile(r"(-?\d+|(?:d\.)?p\[\d+\])(?:==(\d+))?\?(.+?)(?<!:):(?!:)(.+)")
CALL = re.compile(r"(Dsp::clip18|Dsp::mac20|fast422::mac18|fast423::mix|"
                  r"fast423::fixed<(-?\d+),(?:true|false)>)\((.+)\)")
OVERLOAD = re.compile(r"if\(\((v\d+)<-131072\|\|\1>131071\)\)d.overload=true;")


def arithmetic(a, op, b):
    if NUMBER.fullmatch(a) and NUMBER.fullmatch(b):
        x, y = int(a), int(b)
        if op == ">>":
            assert 0 <= y < 32
            return str(x >> y)
        result = {"+": x + y, "*": x * y, "&": x & y}[op]
        # The native kernels use signed 32-bit wraparound (-fwrapv).
        return str((result + 2**31) % 2**32 - 2**31)
    if op == "*":
        if "0" in (a, b):
            return "0"
        if "1" in (a, b):
            return b if a == "1" else a
        if a == "-1":
            return f"-{b}"
    if op == "+" and "0" in (a, b):
        return b if a == "0" else a
    if op == "+" and b.startswith("-"):
        return f"{a} - {b[1:]}"
    if op == ">>" and (a == "0" or b == "0"):
        return a
    return f"{a} {op} {b}"


def simplify(expr, bounded):
    """Fold one scalar RHS. Inputs name prior values, never expanded expressions."""
    if NUMBER.fullmatch(expr) or TEMP.fullmatch(expr) or ATOM.fullmatch(expr):
        return expr
    if expr.startswith("(") and expr.endswith(")"):
        return simplify(expr[1:-1], bounded)
    if match := SELECT.fullmatch(expr):
        flag, test, yes, no = match.groups()
        if NUMBER.fullmatch(flag):
            take = int(flag) == int(test) if test is not None else int(flag) != 0
            return simplify(yes if take else no, bounded)
        yes, no = simplify(yes, bounded), simplify(no, bounded)
        if yes == no:
            return yes
        cond = flag if test is None else f"{flag} == {test}"
        return f"{cond} ? {yes} : {no}"
    if match := CALL.fullmatch(expr):
        fn, gain, args = match.groups()
        # Calls in scalar graphs have only leaf inputs or an accumulator select.
        values = [simplify(x, bounded) for x in args.split(",")]
        if fn == "Dsp::clip18":
            x, = values
            if NUMBER.fullmatch(x):
                return str(max(-131072, min(131071, int(x))))
            if bounded.get(x, 32) <= 18:
                return x
        if fn in ("Dsp::mac20", "fast422::mac18"):
            x, g, scale, acc = values
            if g == "0" or x == "0":
                bits = 20 if fn == "Dsp::mac20" else 18
                rail = 1 << (bits - 1)
                if NUMBER.fullmatch(acc):
                    return str(max(-rail, min(rail - 1, int(acc))))
                if bounded.get(acc, 32) <= bits:
                    return acc
                # A zero product still saturates the accumulator.
                if bits == 18:
                    return f"Dsp::clip18({acc})"
                return f"std::clamp({acc}, -524288, 524287)"
        if gain and fn.endswith(",false>") and int(gain) % 4 == 0:
            # The 224X range pass already proved this sum needs no rail.
            acc, x = values
            term = arithmetic(x, "*", str(int(gain) // 4))
            return arithmetic(acc, "+", term)
        return f"{fn}({', '.join(values)})"
    if match := re.fullmatch(r"(.+?)(>>|\+|\*|&)(.+)", expr):
        a, op, b = match.groups()
        return arithmetic(simplify(a, bounded), op, simplify(b, bounded))
    raise ValueError(f"Unknown DSP expression: {expr}")


def specialize(body):
    aliases, bounded, common = {}, {}, {}
    snapshots = {}
    for raw in body.splitlines():
        line = raw.strip()
        if not line:
            continue
        # Constant write enables and the PCM70 overload monitor.
        if line.startswith(("if((0))", "if((0)&&")):
            continue
        line = line.removeprefix("if((1))").replace("if((1)&&", "if(")
        if check := OVERLOAD.fullmatch(line):
            v = aliases.get(check[1], check[1])
            if bounded.get(v, 32) <= 18:
                continue
            if NUMBER.fullmatch(v):
                if -131072 <= int(v) <= 131071:
                    continue
                line = "d.overload = true;"
            else:
                line = f"if ({v} < -131072 || {v} > 131071) d.overload = true;"
        if decl := DECL.fullmatch(line):
            name, rhs = decl.groups()
            rhs = TEMP.sub(lambda m: aliases.get(m[0], m[0]), rhs)
            rhs = re.sub(r"(?<![\w>])\((-?\d+)\)", r"\1", rhs)
            expr = simplify(rhs, bounded)
            if TEMP.fullmatch(expr) or NUMBER.fullmatch(expr) or expr in ("L", "R"):
                aliases[name] = expr
                continue
            if expr in common:
                aliases[name] = common[expr]
                continue
            if re.fullmatch(STATE, expr):
                snapshots[expr] = name
            common[expr] = name
            if expr.startswith(("Dsp::clip18(", "fast422::mac18(")):
                bounded[name] = 18
            elif expr.startswith(("Dsp::mac20(", "std::clamp(")):
                bounded[name] = 20
            yield name, expr
        else:
            common.clear()
            line = TEMP.sub(lambda m: aliases.get(m[0], m[0]), line)
            line = re.sub(r"\(n([+-])\((-?\d+)\)\)", r"(n\1\2)", line)
            # A register copied back to itself is redundant only if no
            # intervening write changed it. Other snapshots may implement swaps.
            if store := STORE.fullmatch(line):
                if snapshots.pop(store[1], None) == store[2]:
                    continue
            else:
                snapshots.clear()
            yield None, line


def outputs(body):
    """Capture all output lanes together, before updating next-frame state."""
    if "int out[4]{};" not in body:
        return body
    body = body.replace("int out[4]{};", "")
    tail = "return {out[0],out[1],out[2],out[3]};"
    assert body.rstrip().endswith(tail)
    body = body.rstrip().removesuffix(tail)
    group = re.search(r"(?:out\[\d\]=[^;]+;\s*)+", body)
    assert group and body.count("out[") == group[0].count("out[")
    fields = re.findall(r"out\[(\d)\]=([^;]+);", group[0])
    assert [int(i) for i, _ in fields] in ([0, 1], [0, 1, 2, 3])
    values = ", ".join(v for _, v in fields)
    prefix, rest = body[:group.start()], body[group.end():].strip()
    if not rest:
        return prefix + "return {" + values + "};"
    return prefix + "const Stereo out{" + values + "};\n" + rest + "\nreturn out;"


def compact(body):
    """Trace uses backwards from effects, then inline short single-use expressions."""
    uses = Counter()
    live = []
    for name, text in reversed(list(specialize(outputs(body)))):
        if name and not uses[name]:
            continue
        uses.update(TEMP.findall(text))
        live.append((name, text))

    lines = []
    pending = {}
    for name, text in reversed(live):
        # Never move a read past a store. Even two different parameters can
        # select the same physical ring address. Avoid long nested formulas.
        atomic = ATOM.fullmatch(text) or CALL.fullmatch(text) or text.startswith("std::clamp(")
        for value in TEMP.findall(text):
            if value not in pending:
                continue
            pos, expr = pending.pop(value)
            if len(text) + len(expr) > (78 if name else 95):
                continue
            shift = re.fullmatch(r"\((.+) >> (\d+)\)", expr)
            outer = re.fullmatch(rf"{value} >> (\d+)", text)
            if shift and outer and int(shift[2]) + int(outer[1]) < 32:
                text = f"{shift[1]} >> {int(shift[2]) + int(outer[1])}"
            else:
                text = re.sub(rf"\b{value}\b", lambda _: expr, text)
            lines[pos] = None
        if name:
            if uses[name] == 1:
                pending[name] = len(lines), text if atomic else f"({text})"
            lines.append(f"const int {name} = {text};")
        else:
            pending.clear()
            text = re.sub(r"\]=(?![=])", "] = ", text)
            text = re.sub(r"^if\(([^()]+)\)", r"if (\1) ", text)
            lines.append(text)
    return "\n".join("    " + line for line in lines if line)
