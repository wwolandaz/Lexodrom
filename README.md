# Lexodrom

[Download Lexodrom 0.1.20](https://github.com/wwolandaz/relex/releases/tag/lexodrom-v0.1.20) · [Developer guide](docs/DEVELOPMENT.md) · [Browse all 299 presets](docs/PRESETS.md) · [GPL-3.0-only](LICENSE)

Lexodrom is a stereo reverb and delay plug-in for macOS and Windows. One searchable bank brings together 299 programs based on the Lexicon 224X, PCM70, 480L and 300L. It runs locally without firmware images, an external emulator or a network connection.

<img src="docs/Lexodrom.png" alt="Lexodrom showing Large Hall with tempo-synced predelay at 110 BPM" width="700">

Press **/** to search for a program. Use the page arrows to see its controls. Click a value to type it, or drag a reflection on the display. The plug-in also provides tempo sync, input and output trim, ducking, headroom metering and selectable sample-rate conversion quality.

| Family | Presets | DSP graphs | Example source |
|---|---:|---:|---|
| 224X | 13 | 13 | [Concert Hall](engine/presets/224X/224-01.hpp) |
| PCM70 | 59 | 7 | [Spim Echoes](engine/presets/PCM70/70-2-05.hpp) |
| 480L | 126 | 11 | [Large+Stage](engine/presets/480L/480-2.hpp) |
| 300L | 101 | 9 | [Large Hall](engine/presets/300L/300-0.hpp) |

## Editing values

Click a value to select the number. Click again to place the cursor. Drag or hold Shift while using the arrow keys to select text. Home and End move within the field. Use Option on macOS or Ctrl on Windows to move by word. Standard select, copy, cut, paste, undo and redo shortcuts work inside the field. Windows also supports Ctrl+Y for redo.

Press Enter to apply an edit or Esc to cancel. Tab and Shift+Tab apply the value and move between fields. The editor accepts decimal points or commas, units appropriate to the parameter and a raw fader position prefixed with `#`. The single-line fields accept Latin text. Pasted text can include a typographic minus, an infinity symbol or a nonbreaking space. The editor rejects the entire paste if it is too long or contains unsupported characters.

### Instrument faders

The 224X, PCM70, 480L and 300L faders share the same readouts in the editor and in hosts that request AU or VST3 parameter strings. Enter a time such as `510 ms` or `0.51 s`, a frequency such as `2.862 kHz`, or a level such as `-12 dB`. Use the displayed names for switches and modes. PCM70 pitch accepts both `Db4` and `C#4`. Bare numbers use the editing scale, with frequencies in Hz.

When Sync controls predelay, its readout and fader marker turn amber. The readout includes any extra delay beyond the fader's range. Move the fader or enter a new delay to switch Sync off and continue in manual mode. Turning Sync off directly restores the stored value. Host automation continues to address the manual setting.

The editor selects the nearest available setting. Several fader positions may share a readout. Re-entering that readout preserves the current setting. Reverb time and spread can depend on size and link mode. Controls with a unitless scale on the device keep that scale. The position stored in a project or automation lane stays the same.

## Build from source

Use CMake 3.25 or newer, Ninja and a C++23 toolchain. The repository includes the required SDK sources and generated kernels. The [VERSION](VERSION) file sets the plug-in version.

### macOS 13 or later · Apple Silicon · AU and VST3

Install Xcode Command Line Tools, then run the following from the repository root.

```sh
cmake --preset mac
cmake --build --preset mac
ctest --preset mac
```

Find the ad hoc signed bundles in `build-mac/plugins`. To create ZIPs, run `bash packaging/mac.sh`. The optional `bash packaging/install-mac.sh` backs up existing user copies and installs the local build. Close your DAW before installation. The full host tests in `bash tests/mac.sh` require those installed bundles.

### Windows x64 · VST3

To cross-compile on macOS, put the MinGW-w64 x86_64 toolchain on PATH, including GCC, G++ and windres.

```sh
cmake --preset win
cmake --build --preset win
```

Copy the entire `build-win/plugins/Lexodrom.vst3` directory to the Windows VST3 folder. For an unsigned installer and ZIP, run `bash packaging/windows.sh` with NSIS 3, zip and unzip on PATH. The optional `bash tests/wine.sh` checks both packages in a separate Wine prefix.

## Explore the code

- [Preset index](docs/PRESETS.md) links each program to its signal tree, controls, modulation data and shared algorithm.
- [DSP graphs](engine/algorithms) implement the fixed-point audio processing. [Controllers](engine/controllers) update parameters and modulation. [Factory recall](engine/controllers/factory.cpp) calculates the starting state.
- [Editor](editor), [plug-in wrappers](plugin) and [tests](tests) cover the interface, host integration and regression checks.
- After editing a [`.dsp` graph](engine/algorithms/README.md), run `python3 tools/generate.py` and `python3 tools/generate.py --check` with Python 3.9 or newer. The build itself does not require Python.

See the [developer guide](docs/DEVELOPMENT.md) for the source map, control updates, session compatibility and host tests. The [factory recall guide](docs/FACTORY.md) explains how presets get their initial DSP state.

## License and origins

Lexodrom is free software under the [GNU General Public License, version 3 only](LICENSE) (SPDX `GPL-3.0-only`). Third-party components retain their [separate licenses](NOTICE.md). See [how the effects were reconstructed](docs/PROVENANCE.md).

Lexodrom is an independent project. Lexicon and HARMAN have no affiliation with the project and do not sponsor or endorse it. Product names identify the hardware studied.
