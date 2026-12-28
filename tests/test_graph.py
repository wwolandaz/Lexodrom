"""Run with python3 -m unittest discover -s tests."""
import sys
import tempfile
import unittest
from pathlib import Path

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "tools"))
from graph import Graph
from generate import pcm


class SourceTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.folder = Path(tmp.name)

    def graph(self, model, text, words=16):
        path = self.folder / model / "example.dsp"
        path.parent.mkdir(exist_ok=True)
        path.write_text(text)
        return Graph(path, words)

    def test_one_route_specializes_without_fixing_the_scalar(self):
        graph = self.graph("PCM70", """source = route(p[0], s[1], s[2], s[3], L)
limited = limit18(source, p[1])
output(limited, source)
""", 2)
        scalar = graph.scalar()
        self.assertIn("Dsp::route(d.p[0]", scalar)
        self.assertIn("if (d.p[1]) d.monitor18", scalar)
        self.assertIn("Dsp::clip18", scalar)
        pcm(graph, self.folder, "example", [(0, 3, False), (1, 0, False)])
        specialized = (self.folder / "example.cpp").read_text()
        self.assertNotIn("route(", specialized)
        self.assertNotIn("monitor18", specialized)
        self.assertIn("Dsp::clip18(L)", specialized)

    def test_cascade_rounds_after_each_pair(self):
        graph = self.graph("PCM70", "y = cascade(L, p[0], p[1], p[2], p[3])\noutput(y, L)")
        self.assertEqual(graph.body().count(">>1"), 3)
        self.assertIn("p[3]", graph.scalar())

    def test_delay_snapshots_and_register_swap(self):
        graph = self.graph("480L", """early = tapA(p[0])
writeA(p[1], L)
late = tapA(p[0])
output(early, late)
remember(s[1], s[0])
""")
        code = graph.scalar()
        before, after = code.split("d.a[(n-d.p[1])&65535] = L;")
        self.assertIn("d.a[(n-d.p[0])&65535]", before)
        self.assertIn("d.a[(n-d.p[0])&65535]", after)
        self.assertLess(code.index("= d.s[0];"), code.index("d.s[0] ="))
        self.assertLess(code.index("const Stereo out"), code.index("d.s[0] ="))

    def test_224_mix_and_aux(self):
        graph = self.graph("224X", """wet = mix(L, 32, tapA(12), -8)
output(wet, s[0], L, wet)
remember(wet)
""")
        code = graph.scalar()
        self.assertEqual(code.count("Dsp::mix16"), 2)
        self.assertEqual(code.count(">> 3"), 1)
        self.assertIn("out{wet, s[0], L, wet}", code)

    def test_zero_gain_bypasses_300_limiter(self):
        graph = self.graph("300L", """dry = scaleIfGain(L, p[0])
wet = addIfGain(R, p[1], dry)
output(dry, wet)
""")
        self.assertIn("p[0] ? Dsp::mac20(L, p[0], 16, 0) : L", graph.scalar())
        self.assertIn("p[1] ? Dsp::mac20(R, p[1], 16, dry) : dry", graph.scalar())

    def test_invalid_descriptions_fail_closed(self):
        for text in ("import os", "x = unrecognized(L)", "x = tapB(p[0])", "x = tapA(p[16])",
                     "x = tapA(-1)", "x = half(R)", "x = half(undefined)", "x = half(s[16])",
                     "x = half(L)\nx = half(L)", "remember(L)", "x = cascade(L, p[0])",
                     "x = half.__call__(L)", "x = half(L, extra=True)", "output(L, L)"):
            with self.subTest(text=text), self.assertRaises(ValueError):
                self.graph("PCM70", text + "\noutput(L, L)")

    def test_bank_has_both_forms_for_every_source(self):
        base = root / "engine" / "algorithms"
        sources = sorted(base.glob("*/*.dsp"))
        self.assertEqual(len(sources), 40)
        for source in sources:
            with self.subTest(source=source):
                model, name = source.parent.name, source.stem
                if model == "224X":
                    fast = "224x/graphs/" + name + ".inc"
                elif model == "PCM70":
                    fast = ("pcm70/hall/shared.cpp" if name == "hall" else
                            "pcm70/" + ("reverb/" if name in ("chamber", "plate") else "delay/") + name + ".cpp")
                else:
                    fast = "shared/" + model + "_" + name + ".inc"
                for path in (source, source.with_suffix(".cpp"), root / "engine" / "optimized" / fast):
                    self.assertNotRegex(path.read_text(), r"\bv\d+\b")


if __name__ == "__main__":
    unittest.main()
