# Editing a DSP graph

Each `.dsp` file describes one frame of a shared algorithm. A preset supplies the
starting parameters and the controller updates them. For instance, the twenty
[PCM70 Chamber programs](../../docs/PRESETS.md) share [chamber.dsp](PCM70/chamber.dsp).
The generator emits [general C++](PCM70/chamber.cpp) and [specialized C++](../optimized/pcm70/reverb/chamber.cpp)
from that description. Both files are checked in. The plug-in runs compiled C++.

Edit the `.dsp` file, then [regenerate and test](../../docs/DEVELOPMENT.md#changing-a-dsp-graph).
The [graph reader](../../tools/graph.py) accepts signal assignments and primitive
calls in order. It parses this small subset of Python syntax without executing it.
Use a fresh name for each signal. Calls may be nested. Comments begin with `#`.

## One delay example

From [224X Concert Hall](224X/vintage01.dsp) the first two writes are

```text
tapA1 = tapA(19165)
blend1 = mix(L, 26, tapA1, 6)
tapA2 = tapA(1877)
tapA3 = tapA(3822)
writeA(19164, blend1)
writeA(1877, mix(tapA2, 32, tapA3, 8))
```

The second write replaces the value at offset 1877. A later use of `tapA2`
still refers to the sample captured before the write. Preserve this order
even for parameterized offsets. Two different controls can select the same address.

## Signals and state

| Expression | Meaning |
|---|---|
| `L`, `R` | Frame inputs. Mono graphs use L. |
| `p[i]`, `s[i]` | Parameter word and carried state. The indices follow the preset and controller layout. |
| `tapA(offset)`, `tapB(offset)` | Read the delay bank at the current frame minus the offset. PCM70 uses a forward offset. Ring lengths are 262144 for 300L and 65536 elsewhere. |
| `writeA(offset, x[, enable])`, `writeB(...)` | Store immediately unless a supplied enable is zero. Mono graphs use bank A. |
| `output(left, right[, auxL, auxR])` | Capture the outputs before the register update. Only 224X has auxiliary lanes. |
| `remember(x, y, ...)` | Optional final operation. Evaluate all values before replacing state words starting at index zero. |

## PCM70

| Primitive | Computation |
|---|---|
| `route(i, a, b, c, other)` | Select a, b or c for indices 0, 1 or 2. All other indices select the last input. |
| `pick(flag, yes, no)`, `routeOr(i, a, b, c, other, flag, alt)` | A nonzero flag selects yes or overrides the route with alt. |
| `weightedSum(x, g, y, h[, bias])`, `addScaled(x, y, h[, bias])` | Compute g·x + h·y + bias or x + h·y + bias. The default bias is zero. |
| `stage(x, g, y, h)` | Arithmetic right shift of the weighted sum by one bit. |
| `cascade(x, g1, h1, ...)` | Start at x >> 1. Each pair replaces the running value with stage(x, g, running, h). Round separately at every step. |
| `half(x)`, `to16(x)`, `to18(x)`, `clearLowBits(x)` | Shift right by one, shift right by two, multiply by four, or clear the lowest two bits. |
| `limit18(x[, monitor])` | Saturate to the signed 18-bit range. The optional flag gates overload detection only. |

## 224X, 480L and 300L

| Primitive | Computation |
|---|---|
| 224X `mix(x, g, ...)` | Start at zero. Apply mix16 to every sample and gain pair in order, saturating after each addition. Finish with a three-bit right shift. |
| 224X `mix16(acc, x, g, ...)`, `narrow(acc)` | Continue from an existing accumulator or apply the final shift separately. |
| 480L `mac18(x, gain, scale, acc)` | Add the scaled product and clamp to 18 bits using [the fixed-point arithmetic](../controllers/graph.hpp). |
| 480L `latchedGain(p[0], s[6])` | Multi Tap combines the current high gain bits with five low bits saved from the previous frame. |
| 480L `plateMask()` | Propagate missing-input flags in the [Plate diagnostic path](480L/plate_mask.hpp). The optimized path assumes ordinary input. |
| 300L `mac20(x, gain, scale, acc[, keep])` | Add the scaled product and clamp to 20 bits. A zero keep flag replaces the incoming accumulator with zero. |
| 300L `scaleIfGain(x, g)`, `addIfGain(x, g, acc)` | Use scale 16. At zero gain pass through x or acc respectively, bypassing saturation. |
| 300L `readThroughA(enable, x, offset)`, `readThroughB(...)` | Select x when enabled, otherwise read the bank at this point in the graph. |
