"""Regression cases for the generated DSP graph pass. Run from the project root."""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from simplify import compact


class GraphTests(unittest.TestCase):
    def test_pcm_selector_and_dead_path(self):
        result = compact("""
            const int v248=d.p[12]*L;
            const int v255=R;
            const int v268=(3)==0?v248:(3)==1?L:(3)==2?d.s[5]:d.s[4];
            const int v269=(0)?v248:v268;
            const int v270=(0)?v269:v255;
            const int v271=(1)*v270;
            if((0))d.a[(n+d.p[3])&65535]=v248;
            if((1))d.s[0]=v271;
        """)
        self.assertEqual(result.strip(), "d.s[0] = R;")

    def test_overload_is_an_effect_even_when_output_is_dead(self):
        result = compact("""
            const int v0=L*(4);
            if((1)&&(v0<-131072||v0>131071))d.overload=true;
            const int v1=Dsp::clip18(v0);
            if((0)&&(v1<-131072||v1>131071))d.overload=true;
        """)
        self.assertEqual(result.count("d.overload"), 1)
        self.assertIn("L * 4", result)
        self.assertNotIn("clip18", result)

    def test_constant_call_argument(self):
        result = compact("""
            const int v0=(0)*L;
            const int v1=Dsp::clip18(v0);
            return {v1,R};
        """)
        self.assertEqual(result.strip(), "return {0,R};")

    def test_zero_gain_still_saturates(self):
        result = compact("""
            const int v1=fast422::mac18(L,(0),(256),R);
            const int v2=Dsp::mac20(R,(0),256,(1)?L:0);
            return {v1,v2};
        """)
        self.assertIn("Dsp::clip18(R)", result)
        self.assertIn("std::clamp(L, -524288, 524287)", result)

    def test_store_is_a_barrier_even_for_different_indices(self):
        result = compact("""
            const int v1=a[(n-p[1])&65535];
            if(p[3])a[(n-p[2])&65535]=R;
            const int v2=a[(n-p[1])&65535];
            return {v1,v2};
        """)
        before, after = result.split("if (p[3])")
        self.assertIn("a[(n-p[1])&65535]", before)
        self.assertIn("a[(n-p[1])&65535]", after)

    def test_state_swap_and_self_copy(self):
        result = compact("""
            const int t0=d.s[1];
            const int t1=d.s[0];
            const int t2=d.s[2];
            d.s[0]=t0;
            d.s[1]=t1;
            d.s[2]=t2;
        """)
        self.assertNotIn("d.s[2]", result)
        self.assertLess(result.index("t1 = d.s[0]"), result.index("d.s[0] ="))
        self.assertIn("d.s[1] = t1", result)

    def test_fixed_gain_requires_both_divisibility_and_range_proof(self):
        result = compact("""
            const int v1=fast423::fixed<32,false>((0),L);
            const int v2=fast423::fixed<31,false>((0),L);
            const int v3=fast423::fixed<32,true>((0),L);
            return {v1,v2,v3};
        """)
        self.assertIn("L * 8", result)
        self.assertIn("fixed<31,false>", result)
        self.assertIn("fixed<32,true>", result)

    def test_live_selection_and_signed_shifts(self):
        result = compact("""
            const int v0=L>>1;
            const int v1=v0>>2;
            const int v2=d.p[1]?v1:R;
            return {v2,R};
        """)
        self.assertIn("d.p[1] ? (L >> 3) : R", result)

    def test_output_precedes_state_update(self):
        result = compact("""
            int out[4]{};
            out[0]=s[2];out[1]=s[3];
            s[2]=R;
            return {out[0],out[1],out[2],out[3]};
        """)
        self.assertLess(result.index("const Stereo out{s[2], s[3]}"), result.index("s[2] = R"))

    def test_unrecognized_call_is_not_discarded(self):
        with self.assertRaises(ValueError):
            compact("const int v0=unknown(L);")


if __name__ == "__main__":
    unittest.main()
