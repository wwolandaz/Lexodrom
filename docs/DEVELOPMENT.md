# Working on Lexodrom

## Source map

| Task | Files |
|---|---|
| Program order, numbers, names, ranges and reflection mappings | [Program bank](../engine/bank/programs.inc) and [bank validation](../engine/bank/bank.cpp) |
| Signal tree and factory settings for one program | [Preset index](PRESETS.md) and [224X Concert Hall example](../engine/presets/224X/224-01.hpp) |
| Initial state for all four families | [Factory calculations](../engine/controllers/factory.cpp) and [recall notes](FACTORY.md) |
| Scalar and optimized DSP | [Algorithms](../engine/algorithms) and [optimized kernels](../engine/optimized) |
| Modulation and control changes | [Controllers](../engine/controllers) and [panel updates](../engine/controllers/panel.cpp) |
| Graph selection and audio processing | [Engine](../engine/engine.cpp) and [core](../engine/core.cpp) |
| Analog signal path, sample-rate conversion and tempo | [Analog](../engine/analog), [resampling](../engine/resampling) and [sync](../engine/sync.cpp) |
| Editor, text input, value formatting and drawing | [Editor](../editor/editor.cpp), [text fields](../editor/text_field.cpp), [values](../editor/values.cpp) and [painting](../editor/paint.cpp) |
| Native windows | [macOS](../editor/view.mm) and [Windows](../editor/winview.hpp) |
| Host integration | [AU](../plugin/au.mm) and [VST3](../plugin/vst.cpp) |
| Test hosts, regression tests and reference results | [Tests](../tests) and [golden files](../tests/golden) |

## Control changes and saved sessions

The 299 programs use 40 DSP graphs. Preserve program order, the 69 automation IDs and the binary state format to maintain compatibility with existing sessions.

Fader changes pass through [Panel::applyPosition](../engine/controllers/panel.cpp) and family handlers for [224X](../engine/controllers/panel_224.cpp), [PCM70](../engine/controllers/panel_70.cpp), [480L](../engine/controllers/panel_480.cpp) and [300L](../engine/controllers/panel_300.cpp). The [shared code](../engine/controllers/panel_network.cpp) recalculates interacting parameters in edit order and updates the running graph.

[Tempo sync](../engine/sync.cpp) uses the bank's `ControlRole` and `SyncRoute` fields, so changing an on-screen label does not change its function. The [sync regression](../tests/sync_test.cpp) checks 299 programs across 3 tempos, 16 note values and 7 reference taps against the 0.1.18 checksum.

[VST3 automation](../plugin/automation.hpp) merges parameter queues by sample offset. Program selection precedes fader changes at the same offset. Stepped parameters hold their values between points. Continuous faders interpolate between points and map to the selected program's detents. In offline mode the engine constructs the requested program at the event boundary. Real-time playback keeps program loading on the worker thread. Transport reset reuses the active program's delay banks, resampling filters and loader.

AU and VST3 share the [LX01 codec](../engine/state_codec.cpp). Numbers are little-endian 32-bit values. The signature and total size precede the active program's string ID, bypass state, quality, global settings and program records. Strings carry their byte length and arrays start with an entry count. Parameter entries pair a key with an integer value.

The reader skips unknown parameters and restores missing ones to factory defaults. It rejects unknown active programs, duplicate keys, truncated data, out-of-range values and unsupported versions before changing the bank. The maximum block size is 1 MiB.

The [legacy map](../engine/bank/legacy.inc) preserves the 299 × 49 LXD5 slots used in versions 0.1.16–0.1.18. Those versions cannot read LX01. The [0.1.18 AU fixture](../tests/golden/0.1.18.lxd) has Dry/Wet set to 43.5%.

## Changing a DSP graph

Edit the [signal graph](../engine/algorithms/README.md) for the family, for example [PCM70 Chamber](../engine/algorithms/PCM70/chamber.dsp). The generator writes both the general C++ next to the source and the specialized kernel in `engine/optimized`. Direct changes to either generated file will be overwritten. Then run the generator with Python 3.9 or newer from the repository root.

```sh
python3 tools/generate.py
python3 tools/generate.py --check
python3 -m unittest discover -s tests
```

Each [layout](../tools/layouts) uses an asterisk for a variable word and a number for a checked constant. For 224X, the generator uses range analysis. It stops on unfamiliar expression structures. After a structural change, review the layout and the selection logic in [engine.cpp](../engine/engine.cpp). The repository includes the generated C++ so regular builds require no research files or generation step.

The [graph reader](../tools/graph.py) expands the primitives into ordered integer operations. Both emitters share this representation. After specialization, [simplify.py](../tools/simplify.py) folds fixed selectors and arithmetic, traces live values backwards from outputs and side effects, and inlines short expressions used once. Signal names follow the source where possible. Intermediate products and partial sums can disappear during specialization. A delay read must stay on its original side of a write even when the indices look different. A zero gain may still require accumulator clipping. The [generator tests](../tests/test_simplify.py) cover these cases.

### Comparing two builds sample by sample

The optional [render_bank](../tests/render_bank.cpp) target renders every preset twice at its native rate. One run uses factory settings. The other uses a fixed seed and changes controls between blocks. Both include a silent input tail and all output channels. Allow about 510 MiB per file. Run the first two commands on the reference build, then repeat them on the candidate with a different output filename.

```sh
cmake --build --preset mac --target render_bank
build-mac/tests/render_bank build-mac/reference.raw
# After editing the generator
python3 tools/generate.py
cmake --build --preset mac --target render_bank
build-mac/tests/render_bank build-mac/candidate.raw
cmp build-mac/reference.raw build-mac/candidate.raw
```

For a revision without the target, compile the same driver against that build's static library. Use the same machine byte order for both raw streams. Each row on standard error reports the preset, model, motion flags, output channels, frame count, edit count and number of nonzero sample values.

### Measuring render time

Build the optional [benchmark](../tests/bench.cpp) on a quiet machine. The default sweep uses the first program of each graph. The final argument can select the whole bank or one program.

```sh
cmake --build --preset mac --target bench
build-mac/tests/bench 48000
build-mac/tests/bench 44100 0 5 32768 all
build-mac/tests/bench 96000 2 7 65536 480-2
```

The arguments are host rate, quality (0 Live, 1 High, 2 Studio), rounds, frames per round (a multiple of 128) and optional selection. Each timing is the median after a 4,096-frame warmup. Initialization, preset loading and the UI are excluded. `native_ns` measures one frame through the native DSP API. `host_ns` measures one host frame through the complete Core path including analog processing, rate conversion and mixing. The clocks may differ. `percent` estimates the fraction of a single CPU core in percent at the selected host rate. The final-block checksum is a quick comparison for identical arguments. For exact output checks run the [block-size regression](../tests/resampling_test.cpp) and the plug-in tests.

On Apple Silicon the stereo resampler can compute up to four output phases in parallel within each eight-frame group. Each phase accumulates its own taps in order. Startup, quality transitions and short remainders keep the one-frame path. The same clocks, coefficient banks and latency calculation serve both paths.

## Local testing

Pass `-DLEXODROM_STRICT=ON` when configuring CMake to treat warnings in the engine and editor as errors. Vendor SDKs have separate warning settings.

On macOS, `ctest --preset mac` runs the [automation and reset checks](../tests/automation.inc) against the plug-ins in the build directory. Run `build-mac/tests/transport_test all` to repeat reset comparisons on all 299 programs. To run the existing regression host against the local bundles, set `LEXODROM_TEST_PLUGINS="$PWD/build-mac/plugins"` for that invocation.

On macOS, [the installer](../packaging/install-mac.sh) backs up existing bundles to `~/Library/Application Support/Lexodrom/Backups`. The [host test script](../tests/mac.sh) verifies that the installed files match the local build. It runs auval, the Steinberg validator when available on PATH, both editor tests and audio comparisons against saved metrics. Reports and screenshots go to `build-mac/results`. Run `bash tests/sanitize.sh` for editor tests under AddressSanitizer and UndefinedBehaviorSanitizer.

The Windows cross-build was tested with MinGW-w64 GCC 15.1 on macOS. If NSIS is installed outside the standard locations, set `NSISDIR` to its resource directory. The [Wine tests](../tests/wine.sh) use a separate prefix under the build directory and compare the ZIP contents with the installed VST3 bundle. Wine cannot cover every native Windows host or DAW.
