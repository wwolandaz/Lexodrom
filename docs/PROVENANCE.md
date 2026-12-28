# How the effects were reconstructed

Lexodrom grew out of work on Relex. Reconstruction used published circuit diagrams, impulse responses, listening tests, comparisons with an emulator, analysis of firmware and examination of DSP microprograms. The contribution of each method varies by family.

| Family | Evidence used in development |
|---|---|
| 224X | Circuit diagrams informed the fixed-point arithmetic and saturation. Traces of loaded microprograms exposed the dependencies between delay reads, feedback paths and writes. |
| PCM70 | Impulse responses helped test arithmetic and timing hypotheses. Analysis of writable control store (WCS) snapshots revealed signal routing and the DSP operation sequence. |
| 480L | Observing paired DSP operations and controller updates in Relex helped recover the delay networks, envelope timing and moving taps. |
| 300L | WCS analysis across the factory programs helped identify shared topologies, mixer routing and two-machine configurations. |

The C++ implementation groups arithmetic into [shared graphs](../engine/algorithms). It preserves the order of dependent memory accesses, including reads and writes that may address the same location. The [optimized kernels](../engine/optimized) specialize these graphs using fixed operands and checks on editable positions. The generator takes [signal descriptions](../engine/algorithms/README.md) and [layouts](../tools/layouts) as input and emits both C++ implementations.

Each [preset description](PRESETS.md) contains the controls, signal tree and modulation settings for one program. [Factory recall](../engine/controllers/factory.cpp) uses controller formulas, curves, graph constants, shared starting values and individual calibrations. The bank includes settings derived from the earlier program analysis. The [factory recall notes](FACTORY.md) give a breakdown.

The repository contains no firmware images or raw WCS dumps. Neither building nor running the plug-in requires Relex. This work used reverse engineering and makes no claim of a formal clean-room process. Regression tests compare software builds and host formats. Agreement in those tests does not establish that every setting is identical to a physical unit.
