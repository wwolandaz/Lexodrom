#pragma once
// 300L · 300-42 · 5.3 CAR INTERIOR
// Preset definition. Shared DSP code in algorithms/300L/studio0_1_1.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_1_1(Dsp &,uint32_t,int,int);
namespace p300_42 {

static constexpr Patch dsp{kernel_300L_studio0_1_1, "300L/studio0_1_1", R"DSP(300L · 5.3 CAR INTERIOR
48000 Hz · 2 inputs · 2 outputs · 333 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER tap rotation
Codes SIZE 1, SPIN 20, WANDER 56.
RT · gains300::ambienceRT sets feedback in p[252] and p[258] with opposite signs.

Key    Range         Default  Panel label             Handler
   2       0 … 63         0   RT REVERB TIME          Graph
   3       0 … 25        13   RVL REVERB LEVEL        Graph
   0       0 … 63         1   SIZ SIZE                Graph · Geometry300
   4       0 … 15        15   ROL HF ROLLOFF          Graph
   7       0 … 99         0   DIF DIFFUSION           Graph
   8       0 … 1199       0   PDLY PRE DELAY          Graph · Geometry300
   5       0 … 48        20   SPN SPIN                Graph · Rate
   6       0 … 255       56   WAN WANDER              Graph · Depth
   9       0 … 1199       0   DDLY DRY DELAY          Graph

Signal tree at factory settings · from outputs to sources
Single machine. Early reflections and ambience.
Memory writes · A = 10, B = 10. Delays are in samples.
Output L
└─ tap p[275] · 0 ← B8 · p[262] · sum
   ├─ tap p[188] · 2452 ← A10 · p[307] · sum
   │  ├─ tap p[276] · 783 ← A7 · p[197] · sum
   │  │  ├─ tap p[110] · 1153 ← B5 · p[66]
   │  │  │  └─ tap p[41] · 83 ← B4 · p[50]
   │  │  │     └─ tap p[23] · 50 ← see B3
   │  │  ├─ tap p[106] · 1093 ← see B5
   │  │  ├─ tap p[102] · 968 ← see B5
   │  │  ├─ tap p[98] · 903 ← see B5
   │  │  ├─ tap p[94] · 880 ← see B5
   │  │  ├─ tap p[90] · 847 ← see B5
   │  │  ├─ tap p[83] · 719 ← see B5
   │  │  ├─ tap p[77] · 543 ← see B5
   │  │  ├─ tap p[71] · 460 ← see B5
   │  │  ├─ tap p[61] · 430 ← see B5
   │  │  ├─ tap p[152] · 1437 ← A5 · p[62]
   │  │  │  └─ tap p[40] · 68 ← A4 · p[46]
   │  │  │     └─ tap p[22] · 43 ← see A3
   │  │  ├─ tap p[148] · 1392 ← see A5
   │  │  ├─ tap p[144] · 1342 ← see A5
   │  │  ├─ tap p[140] · 1325 ← see A5
   │  │  ├─ tap p[136] · 1193 ← see A5
   │  │  ├─ tap p[130] · 993 ← see A5
   │  │  ├─ tap p[124] · 529 ← see A5
   │  │  ├─ tap p[118] · 350 ← see A5
   │  │  └─ tap p[112] · 340 ← see A5
   │  └─ tap p[294] · 1 ← A9 · p[303] · sum
   │     ├─ tap p[276] · 783 ← see A7
   │     └─ tap p[294] · 1 ← ↩ A9
   ├─ tap p[184] · 2265 ← see A10
   ├─ tap p[180] · 1857 ← see A10
   ├─ tap p[176] · 1482 ← see A10
   ├─ tap p[172] · 1017 ← see A10
   ├─ tap p[168] · 722 ← see A10
   ├─ tap p[165] · 255 ← see A10
   ├─ tap p[239] · 2790 ← B10 · p[314] · sum
   │  ├─ tap p[282] · 783 ← B7 · p[204] · sum
   │  │  ├─ tap p[108] · 1594 ← see A5
   │  │  ├─ tap p[104] · 1172 ← see A5
   │  │  ├─ tap p[100] · 1113 ← see A5
   │  │  ├─ tap p[96] · 1015 ← see A5
   │  │  ├─ tap p[92] · 954 ← see A5
   │  │  ├─ tap p[88] · 931 ← see A5
   │  │  ├─ tap p[82] · 771 ← see A5
   │  │  ├─ tap p[76] · 599 ← see A5
   │  │  ├─ tap p[70] · 500 ← see A5
   │  │  ├─ tap p[60] · 494 ← see A5
   │  │  ├─ tap p[157] · 1482 ← see B5
   │  │  ├─ tap p[154] · 1460 ← see B5
   │  │  ├─ tap p[150] · 1417 ← see B5
   │  │  ├─ tap p[146] · 1348 ← see B5
   │  │  ├─ tap p[142] · 1219 ← see B5
   │  │  ├─ tap p[138] · 1144 ← see B5
   │  │  ├─ tap p[131] · 636 ← see B5
   │  │  ├─ tap p[125] · 561 ← see B5
   │  │  ├─ tap p[119] · 375 ← see B5
   │  │  └─ tap p[113] · 351 ← see B5
   │  └─ tap p[299] · 1 ← B9 · p[310] · sum
   │     ├─ tap p[282] · 783 ← see B7
   │     └─ tap p[299] · 1 ← ↩ B9
   ├─ tap p[236] · 2440 ← see B10
   ├─ tap p[232] · 2117 ← see B10
   ├─ tap p[228] · 1636 ← see B10
   ├─ tap p[224] · 1222 ← see B10
   ├─ tap p[220] · 807 ← see B10
   ├─ tap p[216] · 479 ← see B10
   ├─ tap p[212] · 86 ← see B10
   └─ tap p[248] · 0 ← B6 · p[200] · sum
      ├─ tap p[108] · 1594 ← see A5
      ├─ tap p[104] · 1172 ← see A5
      ├─ tap p[100] · 1113 ← see A5
      ├─ tap p[96] · 1015 ← see A5
      ├─ tap p[92] · 954 ← see A5
      ├─ tap p[88] · 931 ← see A5
      ├─ tap p[82] · 771 ← see A5
      ├─ tap p[76] · 599 ← see A5
      ├─ tap p[70] · 500 ← see A5
      ├─ tap p[60] · 494 ← see A5
      ├─ tap p[157] · 1482 ← see B5
      ├─ tap p[154] · 1460 ← see B5
      ├─ tap p[150] · 1417 ← see B5
      ├─ tap p[146] · 1348 ← see B5
      ├─ tap p[142] · 1219 ← see B5
      ├─ tap p[138] · 1144 ← see B5
      ├─ tap p[131] · 636 ← see B5
      ├─ tap p[125] · 561 ← see B5
      ├─ tap p[119] · 375 ← see B5
      └─ tap p[113] · 351 ← see B5
Output R
└─ tap p[270] · 0 ← A8 · p[255] · sum
   ├─ tap p[195] · 2669 ← see B10
   ├─ tap p[190] · 2302 ← see B10
   ├─ tap p[186] · 1879 ← see B10
   ├─ tap p[182] · 1510 ← see B10
   ├─ tap p[178] · 1089 ← see B10
   ├─ tap p[174] · 670 ← see B10
   ├─ tap p[170] · 286 ← see B10
   ├─ tap p[234] · 2917 ← see A10
   ├─ tap p[230] · 2431 ← see A10
   ├─ tap p[226] · 1996 ← see A10
   ├─ tap p[222] · 1661 ← see A10
   ├─ tap p[218] · 1318 ← see A10
   ├─ tap p[214] · 932 ← see A10
   ├─ tap p[210] · 507 ← see A10
   ├─ tap p[207] · 84 ← see A10
   └─ tap p[244] · 0 ← A6 · p[192] · sum
      ├─ tap p[110] · 1153 ← see B5
      ├─ tap p[106] · 1093 ← see B5
      ├─ tap p[102] · 968 ← see B5
      ├─ tap p[98] · 903 ← see B5
      ├─ tap p[94] · 880 ← see B5
      ├─ tap p[90] · 847 ← see B5
      ├─ tap p[83] · 719 ← see B5
      ├─ tap p[77] · 543 ← see B5
      ├─ tap p[71] · 460 ← see B5
      ├─ tap p[61] · 430 ← see B5
      ├─ tap p[152] · 1437 ← see A5
      ├─ tap p[148] · 1392 ← see A5
      ├─ tap p[144] · 1342 ← see A5
      ├─ tap p[140] · 1325 ← see A5
      ├─ tap p[136] · 1193 ← see A5
      ├─ tap p[130] · 993 ← see A5
      ├─ tap p[124] · 529 ← see A5
      ├─ tap p[118] · 350 ← see A5
      └─ tap p[112] · 340 ← see A5
Branch B3 · p[36]
└─ tap p[13] · 1 ← B1 · p[18]
   └─ input L
Branch A3 · p[32]
└─ tap p[12] · 1 ← A1 · p[14]
   └─ input R
)DSP"};

// Modulation sources and their initial states.
// Four rotating pairs per channel. SIZE, SPIN and WANDER at recall.
static constexpr Spin300Spec motion={false,1,20,56};
static constexpr Model movement={"300-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,nullptr,nullptr,&motion};

// Geometry300 uses src/control/room300.cpp and the current panel positions.
// Each remaining control owns its graph edges and calibration points.
// Key, minimum, maximum, initial, label, mapped, role.
// Each edge lists its law and (panel position, coefficient) pairs.

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,0,"RT REVERB TIME"), Graph, Normal, {
        {252, AmbienceRT, {}, -1},
        {258, AmbienceRT, {}, 1},
    }},
    {dial(3,0,25,13,"RVL REVERB LEVEL"), Graph, Normal, {}}, // Spin300::volume
    {dial(0,0,63,1,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(4,0,15,15,"ROL HF ROLLOFF"), Graph, Normal, {
        {160, TrebleHistory300, {}},
        {162, TrebleInput300, {}},
        {164, TrebleHistory300, {}},
        {167, TrebleInput300, {}},
    }},
    {dial(7,0,99,0,"DIF DIFFUSION"), Graph, Normal, {
        {26, DiffuseHalf, {}},
        {30, DiffuseHalf, {}},
        {34, DiffuseFull, {}},
        {38, DiffuseFull, {}},
        {42, DiffuseHalf, {}},
        {44, DiffuseHalf, {}},
        {48, DiffuseFull, {}},
        {52, DiffuseFull, {}},
    }},
    {dial(8,0,1199,0,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(5,0,48,20,"SPN SPIN"), Graph, Rate, {}},
    {dial(6,0,255,56,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"DDLY DRY DELAY"), Graph, Normal, {
        {264, AmbienceDry300, {}},
        {269, AmbienceDry300, {}},
    }},
};

static constexpr PanelSpec panel={"300-42",9,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-42","5.3 CAR INTERIOR",300,48000,2,333,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_1_1, factory::layout300L_studio0_1_1Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
