#pragma once
// 224X · 224-24 · 224X 24
// Preset definition. Shared DSP code in algorithms/224X/vintage24.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage24(Dsp &,uint32_t,int,int);
namespace p224_24 {

static constexpr Patch dsp{kernel_224X_vintage24, "224X/vintage24", R"DSP(224X · 224X 24
33139 Hz · 1 input · 2 outputs · 12 coefficients and addresses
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
Program 24. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 28, B = 0. Delays are in samples.
Output L
├─ tap 32538 · 1 ← A28 · 32537 · sum
│  ├─ tap 32523 · 1 ← A27 · 32522 · sum
│  │  ├─ tap 32523 · 1 ← ↩ A27
│  │  └─ tap 32521 · 1 ← A26 · 32520 · sum
│  │     ├─ tap 32521 · 1 ← ↩ A26
│  │     └─ tap 20393 · 19637 ← A7 · 756
│  │        └─ tap 756 · 503 ← A6 · 253
│  │           └─ tap 253 · 2 ← see A5
│  ├─ tap 32521 · 1 ← see A26
│  └─ tap 20393 · 19637 ← see A7
├─ tap 32536 · 1 ← A25 · 32535 · sum
│  ├─ tap 32519 · 1 ← A24 · 32518 · sum
│  │  ├─ tap 32519 · 1 ← ↩ A24
│  │  └─ tap 32517 · 1 ← A23 · 32516 · sum
│  │     ├─ tap 32517 · 1 ← ↩ A23
│  │     └─ tap 18209 · 17453 ← see A7
│  ├─ tap 32517 · 1 ← see A23
│  └─ tap 18209 · 17453 ← see A7
├─ tap 32534 · 1 ← A22 · 32533 · sum
│  ├─ tap 32515 · 1 ← A21 · 32514 · sum
│  │  ├─ tap 32515 · 1 ← ↩ A21
│  │  └─ tap 32513 · 1 ← A20 · 32512 · sum
│  │     ├─ tap 32513 · 1 ← ↩ A20
│  │     └─ tap 16024 · 15268 ← see A7
│  ├─ tap 32513 · 1 ← see A20
│  └─ tap 16024 · 15268 ← see A7
├─ tap 32532 · 0 ← A18 · 32532 · sum
│  ├─ tap 32511 · 1 ← A17 · 32510 · sum
│  │  ├─ tap 32511 · 1 ← ↩ A17
│  │  └─ tap 32509 · 1 ← A16 · 32508 · sum
│  │     ├─ tap 32509 · 1 ← ↩ A16
│  │     └─ tap 13840 · 13084 ← see A7
│  ├─ tap 32509 · 1 ← see A16
│  └─ tap 13840 · 13084 ← see A7
├─ tap 32531 · 0 ← A15 · 32531 · sum
│  ├─ tap 32507 · 1 ← A14 · 32506 · sum
│  │  ├─ tap 32507 · 1 ← ↩ A14
│  │  └─ tap 32505 · 1 ← A13 · 32504 · sum
│  │     ├─ tap 32505 · 1 ← ↩ A13
│  │     └─ tap 11658 · 10902 ← see A7
│  ├─ tap 32505 · 1 ← see A13
│  └─ tap 11658 · 10902 ← see A7
└─ tap 32530 · 0 ← A12 · 32530 · sum
   ├─ tap 32603 · 1 ← A11 · 32602 · sum
   │  ├─ tap 32603 · 1 ← ↩ A11
   │  └─ tap 32503 · 1 ← A10 · 32502 · sum
   │     ├─ tap 32503 · 1 ← ↩ A10
   │     └─ tap 32501 · 1 ← A9 · 32500 · sum
   │        ├─ tap 32501 · 1 ← ↩ A9
   │        └─ tap 32601 · 1 ← A8 · 32600 · sum
   │           ├─ tap 32601 · 1 ← ↩ A8
   │           └─ tap 9479 · 8723 ← see A7
   ├─ tap 32503 · 1 ← see A10
   └─ tap 32501 · 1 ← see A9
Output R
├─ tap 32538 · 1 ← see A28
├─ tap 32536 · 1 ← see A25
├─ tap 32534 · 1 ← see A22
├─ tap 32532 · 0 ← see A18
├─ tap 32531 · 0 ← see A15
└─ tap 32530 · 0 ← see A12
Branch A5 · 251
└─ tap 251 · 188 ← A4 · 63
   └─ tap 63 · 2 ← A3 · 61
      └─ tap 61 · 59 ← A2 · 2
         └─ tap 2 · 1 ← A1 · 1 · sum
            ├─ tap 32532 · 1 ← see A15
            ├─ tap 32531 · 1 ← see A12
            ├─ tap 1 · 1 ← A19 · 0
            │  └─ input L
            └─ input L
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-24",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr VintageProfile pickup={"224-24",99,244,256,2384,568,128,128,{7172,2045,2045,3904},2,{},0,{}, {},nullptr,0,nullptr,0,
    {MidRoute::Level,{{0,216,1},{2,270,1},{4,324,1},{6,495,1},{8,549,1},{10,603,1}}}};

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

static constexpr PanelSpec panel={"224-24",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-24","224X 24",224,33139,1,12,2},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::editable<12>, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
