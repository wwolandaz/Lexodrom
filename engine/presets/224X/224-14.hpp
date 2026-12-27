#pragma once
// 224X · 224-14 · 224X 14
// Preset definition. Shared DSP code in algorithms/224X/vintage14.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage14(Dsp &,uint32_t,int,int);
namespace p224_14 {

static constexpr Patch dsp{kernel_224X_vintage14, "224X/vintage14", R"DSP(224X · 224X 14
33139 Hz · 1 input · 2 outputs · 6 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 256, update 2384, display 568. Codes BASS 128, MID 128.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · MixerFader
   1       0 … 255       97   F2                      Graph · MixerFader
   2       0 … 255       34   F3                      Graph · MixerFader
   3       0 … 255      184   F4                      Graph · MixerFader
   4       0 … 255       87   F5                      Graph · MixerFader
   5       0 … 255        2   F6                      Graph · MixerFader

Signal tree at factory settings · from outputs to sources
Program 14. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 8, B = 0. Delays are in samples.
Output L
├─ tap 5441 · 1 ← A8 · 5440 · sum
│  ├─ tap 5441 · 1 ← ↩ A8
│  ├─ tap 5997 · 557 ← ↩ A8
│  └─ tap 28218 · 8570 ← A5 · 19648 · sum
│     ├─ tap 28218 · 8570 ← ↩ A5
│     ├─ tap 13330 · 6802 ← A1 · 6528 · sum
│     │  ├─ tap 13330 · 6802 ← ↩ A1
│     │  ├─ tap 28218 · 8570 ← ↩ A5
│     │  └─ input L
│     └─ input L
├─ tap 4353 · 1 ← A7 · 4352 · sum
│  ├─ tap 4353 · 1 ← ↩ A7
│  ├─ tap 4726 · 374 ← ↩ A7
│  └─ tap 22982 · 3334 ← see A5
├─ tap 3265 · 1 ← A6 · 3264 · sum
│  ├─ tap 3265 · 1 ← ↩ A6
│  ├─ tap 3546 · 282 ← ↩ A6
│  └─ tap 24750 · 5102 ← see A5
├─ tap 2177 · 1 ← A4 · 2176 · sum
│  ├─ tap 2177 · 1 ← ↩ A4
│  ├─ tap 2401 · 225 ← ↩ A4
│  └─ tap 13330 · 6802 ← see A1
├─ tap 1089 · 1 ← A3 · 1088 · sum
│  ├─ tap 1089 · 1 ← ↩ A3
│  ├─ tap 1278 · 190 ← ↩ A3
│  └─ tap 8230 · 1702 ← see A1
└─ tap 1 · 1 ← A2 · 0 · sum
   ├─ tap 1 · 1 ← ↩ A2
   ├─ tap 143 · 143 ← ↩ A2
   └─ tap 6666 · 138 ← see A1
Output R
├─ tap 5441 · 1 ← see A8
├─ tap 4353 · 1 ← see A7
├─ tap 3265 · 1 ← see A6
├─ tap 2177 · 1 ← see A4
├─ tap 1089 · 1 ← see A3
└─ tap 1 · 1 ← see A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-14",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr VintageProfile pickup={"224-14",99,244,256,2384,568,128,128,{7181,2045,2045,3904},1,{},0,{}, {},nullptr,0,nullptr,0,
    {MidRoute::Level,{{0,27,1},{1,72,1},{2,117,1},{3,477,1},{4,522,1},{5,567,1}}}};

// Each fader drives one return or an adjacent pair in pickup.route.

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, MixerFader, {}},
    {dial(1,0,255,97,"F2"), Graph, MixerFader, {}},
    {dial(2,0,255,34,"F3"), Graph, MixerFader, {}},
    {dial(3,0,255,184,"F4"), Graph, MixerFader, {}},
    {dial(4,0,255,87,"F5"), Graph, MixerFader, {}},
    {dial(5,0,255,2,"F6"), Graph, MixerFader, {}},
};

static constexpr PanelSpec panel={"224-14",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-14","224X 14",224,33139,1,6,2},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::editable<6>, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
