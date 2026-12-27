# Factory recall

When the library loads, [factory::recall](../engine/controllers/factory.hpp) builds the initial DSP state of each of the 299 presets once. Switching programs copies the prepared state. This avoids rendering silence, running the panel scanner or allocating memory per sample to initialize a program.

## How a preset gets its starting values

1. Each [preset file](../engine/presets) describes the signal tree, default controls and modulation settings. The call to `factory::recall` near the end connects these to the algorithm. See [480L Large+Stage](../engine/presets/480L/480-2.hpp) and [224X Concert Hall](../engine/presets/224X/224-01.hpp).
2. [Panel::factoryValues](../engine/controllers/factory.cpp) evaluates control curves and family-specific formulas. Loading a preset can produce different initial values from moving a fader. On PCM70 Inverse, for example, recall sets the feedback limits using MD SLOPE. A subsequent DEFINITION adjustment uses LO SLOPE.
3. [Shared defaults](../engine/controllers/factory_defaults.hpp) supply values that match across the tested presets of a family or mode. A preset can also specify individual values by graph index. These override the calculation and can include delay addresses, weights, initial phases and levels.
4. Fixed operands come from the same [layouts](../tools/layouts) as the optimized kernels. The [generator](../tools/generate.py) produces both the kernels and the [shared arrays](../engine/optimized/factory_layouts.inc). The 224X graphs embed their fixed operands directly in the arithmetic. Missing values and invalid indices indicate a malformed built-in bank and stop initialization.

## Breakdown of the 156,566 initial values

Each column except the last counts positions in the initial DSP state. A shared constant counts once for each position it fills.

| Family | Fixed layout | Shared defaults | Computed in C++ | Individual values | Presets without individual overrides |
|---|---:|---:|---:|---:|---:|
| 224X | 0 | 0 | 364 | 195 | 2 / 13 |
| PCM70 | 65,028 | 1,228 | 28,447 | 8 | 55 / 59 |
| 480L | 11,475 | 192 | 15,357 | 54 | 110 / 126 |
| 300L | 20,194 | 3,212 | 10,740 | 72 | 90 / 101 |
| **Total** | **96,697** | **4,632** | **54,908** | **329** | **257 / 299** |

Calculations use control curves, calibration data and the initial positions of moving taps. For 62 positions the calculation differed from the reference. Another 267 lack a complete formula. Presets store all 329 values explicitly, including 42 for 480L Multi Tap. These counts apply to factory settings. Agreement across several presets does not establish that a value stays constant for every combination of controls.

## Verification

The [factory test](../tests/factory_test.cpp) checks the number of entries and checksum of every preset's initial state. After building on macOS, run `ctest --preset mac` and `python3 tools/generate.py --check`. See [development notes](PROVENANCE.md) for the reconstruction methods.
