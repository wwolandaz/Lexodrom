"""Compile one .dsp signal graph to ordered integer expressions for both emitters.

The file format is a closed subset of Python syntax. It is parsed, never run.
Every tap is a snapshot. Emitting a write immediately preserves address aliasing.
"""
import ast
from collections import Counter
import re

from simplify import TEMP, compact


class Graph:
    def __init__(self, path, words):
        if not __debug__:
            raise RuntimeError("Graph validation requires normal Python mode")
        self.model = path.parent.name
        if self.model not in ("224X", "PCM70", "300L", "480L"):
            raise ValueError(self.model)
        self.tag = self.model + "_" + path.stem
        self.words = words
        self.prefix = "" if self.model in ("224X", "300L") else "d."
        self.lines = []
        self.signals = {"L": "L"}
        if self.model in ("300L", "480L"):
            self.signals["R"] = "R"
        self.labels = {}
        self.counts = Counter()
        self.outputs = self.state = None
        self.mask = False
        self.latch = False
        source = path.read_text()
        for line in ast.parse(source, str(path)).body:
            try:
                self.statement(line)
            except (ValueError, KeyError, IndexError, TypeError, AssertionError) as error:
                raise ValueError(f"{path}:{line.lineno}: {ast.unparse(line)}") from error
        if not self.outputs or self.mask != (self.tag == "480L_plate") or self.latch != (self.tag == "480L_multitap"):
            raise ValueError(f"Incomplete graph: {path}")

    def emit(self, expr, kind):
        var = f"v{len(self.labels)}"
        self.counts[kind] += 1
        self.labels[var] = f"{kind}_{self.counts[kind]}"
        self.lines.append(f"const int {var}={expr};")
        return var

    def address(self, bank, offset):
        assert re.fullmatch(r"(?:d\.)?p\[\d+\]|\(\d+\)", offset)
        assert bank == "A" or (bank == "B" and self.model in ("480L", "300L"))
        sign = "+" if self.model == "PCM70" else "-"
        mask = 262143 if self.model == "300L" else 65535
        return f"{self.prefix}{bank.lower()}[(n{sign}{offset})&{mask}]"

    def value(self, node):
        if isinstance(node, ast.Name):
            return self.signals[node.id]
        if isinstance(node, ast.Subscript) and isinstance(node.value, ast.Name):
            key = node.value.id
            assert key in ("p", "s") and isinstance(node.slice, ast.Constant)
            index = node.slice.value
            assert type(index) is int and 0 <= index < (self.words if key == "p" else 16)
            return f"{self.prefix}{key}[{index}]"
        if isinstance(node, ast.UnaryOp) and isinstance(node.op, ast.USub):
            assert isinstance(node.operand, ast.Constant) and type(node.operand.value) is int
            assert node.operand.value <= 65535
            return f"({-node.operand.value})"
        if isinstance(node, ast.Constant) and type(node.value) is int:
            assert 0 <= node.value <= 65535
            return f"({node.value})"
        op, args = self.call(node)
        if op in ("tapA", "tapB"):
            offset, = args
            return self.emit(self.address(op[-1], offset), op)
        if op in ("mac18", "mac20"):
            assert len(args) >= 4 and args[2] in ("(16)", "(128)", "(256)")
        if self.model == "PCM70":
            return self.pcm(op, *args)
        if self.model == "224X":
            return self.vintage(op, args)
        if self.model == "300L":
            if op in ("readThroughA", "readThroughB"):
                enabled, sample, offset = args
                return self.emit(f"{enabled}?{sample}:{self.address(op[-1], offset)}", "bypass")
            if op == "scaleIfGain":
                x, gain = args
                return self.emit(f"{gain}?Dsp::mac20({x},{gain},16,0):{x}", "scaled")
            if op == "addIfGain":
                x, gain, acc = args
                return self.emit(f"{gain}?Dsp::mac20({x},{gain},16,{acc}):{acc}", "sum")
            if op == "mac20":
                x, gain, scale, acc, *gate = args
                assert len(gate) <= 1
                if gate:
                    acc = f"{gate[0]}?{acc}:0"
                return self.emit(f"Dsp::mac20({x},{gain},{scale},{acc})", "sum")
        if self.model == "480L":
            if op == "mac18":
                x, gain, scale, acc = args
                return self.emit(f"Dsp::mac18({x},{gain},{scale},{acc})", "sum")
            if op == "latchedGain":
                assert not self.lines and not self.latch and args == ["d.p[0]", "d.s[6]"]
                self.latch = True
                return "gain"
        raise ValueError(op)

    def vintage(self, op, args):
        if op == "narrow":
            x, = args
            return self.emit(f"{x}>>3", "word")
        if op not in ("mix", "mix16"):
            raise ValueError(op)
        acc = "(0)" if op == "mix" else args.pop(0)
        assert args and len(args) % 2 == 0
        for x, gain in zip(args[::2], args[1::2]):
            acc = self.emit(f"Dsp::mix16({acc},{x},{gain})", "mix")
        return self.emit(f"{acc}>>3", "word") if op == "mix" else acc

    def pcm(self, op, *args):
        emit = self.emit
        if op in ("half", "to16", "to18", "clearLowBits"):
            x, = args
            suffix = {"half": ">>1", "to16": ">>2", "to18": "*(4)", "clearLowBits": "&-4"}
            return emit(x + suffix[op], op)
        if op == "pick":
            flag, a, b = args
            return emit(f"{flag}?{a}:{b}", "selected")
        if op in ("route", "routeOr"):
            key, a, b, c, other, *override = args
            source = emit(f"{key}==0?{a}:{key}==1?{b}:{key}==2?{c}:{other}", "route")
            if op == "routeOr":
                flag, alt = override
                return self.pcm("pick", flag, alt, source)
            assert not override
            return source
        if op == "cascade":
            # Arithmetic right shift at *each* stage is part of the transfer function.
            x, *coeffs = args
            assert coeffs and len(coeffs) % 2 == 0
            partial = self.pcm("half", x)
            for g, h in zip(coeffs[::2], coeffs[1::2]):
                partial = self.pcm("stage", x, g, partial, h)
            return partial
        if op in ("stage", "weightedSum", "addScaled"):
            if op == "addScaled":
                base, y, h, *bias = args
            else:
                x, g, y, h, *bias = args
                base = emit(f"{g}*{x}", "product")
            term = emit(f"{h}*{y}", "product")
            total = emit(f"{base}+{term}", "sum")
            if bias:
                offset, = bias
                total = emit(f"{total}+{offset}", "biased")
            return self.pcm("half", total) if op == "stage" else total
        if op == "limit18":
            x, *gate = args
            assert len(gate) <= 1
            # The gate only controls the overload light. Always clip the value.
            enable = f"{gate[0]}&&" if gate else ""
            self.lines.append(f"if({enable}({x}<-131072||{x}>131071))d.overload=true;")
            return emit(f"Dsp::clip18({x})", "limited")
        raise ValueError(op)

    def call(self, node):
        if not isinstance(node, ast.Call) or not isinstance(node.func, ast.Name) or node.keywords:
            raise ValueError("Expected a primitive call")
        return node.func.id, [self.value(arg) for arg in node.args]

    def statement(self, line):
        if isinstance(line, ast.Assign):
            target, = line.targets
            assert isinstance(target, ast.Name) and not self.outputs
            name = target.id
            assert re.fullmatch("[a-z][a-zA-Z0-9]*", name) and name not in self.signals
            assert name not in ("s", "p", "a", "b", "n", "d", "out", "mute", "low", "magnitude")
            assert not TEMP.fullmatch(name) and not re.fullmatch("nextState[0-9]+", name)
            assert isinstance(line.value, ast.Call)
            result = self.value(line.value)
            self.signals[name] = result
            assert (result == "gain") == (name == "gain")
            if result != "gain":
                self.labels[result] = name
            return
        assert isinstance(line, ast.Expr)
        op, args = self.call(line.value)
        if op == "remember":
            assert self.outputs and self.state is None and 1 <= len(args) <= 16
            self.state = args
            return
        assert not self.outputs
        if op == "output":
            assert len(args) == 2 or (self.model == "224X" and len(args) == 4)
            self.outputs = args
        elif op in ("writeA", "writeB"):
            offset, sample, *gate = args
            assert len(gate) <= 1
            guard = f"if({gate[0]})" if gate else ""
            self.lines.append(f"{guard}{self.address(op[-1], offset)}={sample};")
        elif op == "plateMask":
            assert not self.lines and not self.mask and not args
            self.mask = True
        else:
            raise ValueError(op)

    def body(self):
        lines = []
        if self.model == "300L":
            lines.append("auto &s=d.s; auto &p=d.p; auto &a=d.a; auto &b=d.b;")
        elif self.model == "224X":
            state = "auto &s=d.s; " if self.state else ""
            lines.append(state + "auto &p=d.p; auto &a=d.a;")
        if self.latch:
            lines.extend([
                "const unsigned magnitude=unsigned(d.p[0]<0?-d.p[0]:d.p[0]);",
                "const unsigned low=n?unsigned(d.s[6]):(magnitude&31);",
                "const int gain=(d.p[0]>0?1:-1)*int((magnitude&224)|low);",
                "d.s[6]=int(magnitude&31);",
            ])
        lines.extend(self.lines)
        lines.append("const Stereo out{" + ", ".join(self.outputs) + "};")
        # Snapshot every next-state value before overwriting the first register.
        for i, value in enumerate(self.state or ()):
            lines.append(f"const int t{i}={value};")
        for i in range(len(self.state or ())):
            lines.append(f"{self.prefix}s[{i}]=t{i};")
        lines.append("return out;")
        return "\n".join(lines)

    def readable(self, text):
        def label(match):
            key = match[0]
            if key.startswith("t"):
                return "nextState" + key[1:]
            return self.labels[key]
        return TEMP.sub(label, text)

    def scalar(self):
        right = "R" if "R" in self.signals else "/*mono*/"
        lines = [f"// Generated from {self.tag.split('_', 1)[1]}.dsp by tools/generate.py.",
                 '#include "graph.hpp"']
        if self.mask:
            lines.append('#include "plate_mask.hpp"')
        lines += ["namespace rg {", f"Stereo kernel_{self.tag}(Dsp &d, uint32_t n, int L, int {right}) {{"]
        if self.mask:
            lines.append("    const auto mute = advancePlateMask(d, n);")
        body = compact(self.body())
        if self.mask:
            body = body.replace("return out;", "return {mute.left ? 0 : out.left, mute.right ? 0 : out.right};")
        lines.extend([self.readable(body), "}", "} // namespace rg", ""])
        return "\n".join(lines)
