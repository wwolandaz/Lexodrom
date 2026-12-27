#pragma once
// 300L · 300-44 · 5.5 LIVING ROOM
// Preset definition. Shared DSP code in algorithms/300L/studio0_1_1.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_1_1(Dsp &,uint32_t,int,int);
namespace p300_44 {

static constexpr Patch dsp{kernel_300L_studio0_1_1, "300L/studio0_1_1", R"DSP(300L · 5.5 LIVING ROOM
48000 Hz · 2 inputs · 2 outputs · 333 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER tap rotation
Codes SIZE 16, SPIN 38, WANDER 55.
RT · gains300::ambienceRT sets feedback in p[252] and p[258] with opposite signs.

Key    Range         Default  Panel label             Handler
   2       0 … 63        40   RT REVERB TIME          Graph
   3       0 … 25        17   RVL REVERB LEVEL        Graph
   0       0 … 63        16   SIZ SIZE                Graph · Geometry300
   4       0 … 15         7   ROL HF ROLLOFF          Graph
   7       0 … 99        62   DIF DIFFUSION           Graph
   8       0 … 1199      73   PDLY PRE DELAY          Graph · Geometry300
   5       0 … 48        38   SPN SPIN                Graph · Rate
   6       0 … 255       55   WAN WANDER              Graph · Depth
   9       0 … 1199       0   DDLY DRY DELAY          Graph

Signal tree at factory settings · from outputs to sources
Single machine. Early reflections and ambience.
Memory writes · A = 10, B = 10. Delays are in samples.
Output L
└─ tap p[275] · 0 ← B8 · p[262] · sum
   ├─ tap p[188] · 7085 ← A10 · p[307] · sum
   │  ├─ tap p[254] · 8511 ← B10 · p[314] · sum
   │  │  ├─ tap p[247] · 8511 ← ↩ A10
   │  │  ├─ tap p[282] · 2262 ← B7 · p[204] · sum
   │  │  │  ├─ tap p[108] · 4605 ← A5 · p[62] · sum
   │  │  │  │  ├─ tap p[40] · 198 ← see A4
   │  │  │  │  ├─ tap p[22] · 126 ← see A3
   │  │  │  │  └─ tap p[12] · 293 ← see A1
   │  │  │  ├─ tap p[104] · 3386 ← see A5
   │  │  │  ├─ tap p[100] · 3217 ← see A5
   │  │  │  ├─ tap p[96] · 2934 ← see A5
   │  │  │  ├─ tap p[92] · 2756 ← see A5
   │  │  │  ├─ tap p[88] · 2691 ← see A5
   │  │  │  ├─ tap p[82] · 771 ← see A5
   │  │  │  ├─ tap p[76] · 599 ← see A5
   │  │  │  ├─ tap p[70] · 500 ← see A5
   │  │  │  ├─ tap p[60] · 494 ← see A5
   │  │  │  ├─ tap p[157] · 4283 ← B5 · p[66] · sum
   │  │  │  │  ├─ tap p[41] · 240 ← see B4
   │  │  │  │  ├─ tap p[23] · 146 ← see B3
   │  │  │  │  └─ tap p[13] · 293 ← see B1
   │  │  │  ├─ tap p[154] · 4218 ← see B5
   │  │  │  ├─ tap p[150] · 4095 ← see B5
   │  │  │  ├─ tap p[146] · 3896 ← see B5
   │  │  │  ├─ tap p[142] · 3523 ← see B5
   │  │  │  ├─ tap p[138] · 3305 ← see B5
   │  │  │  ├─ tap p[131] · 636 ← see B5
   │  │  │  ├─ tap p[125] · 561 ← see B5
   │  │  │  ├─ tap p[119] · 375 ← see B5
   │  │  │  ├─ tap p[113] · 351 ← see B5
   │  │  │  └─ tap p[163] · 1 ← B6 · p[200] · sum
   │  │  │     ├─ tap p[108] · 4605 ← see A5
   │  │  │     ├─ tap p[104] · 3386 ← see A5
   │  │  │     ├─ tap p[100] · 3217 ← see A5
   │  │  │     ├─ tap p[96] · 2934 ← see A5
   │  │  │     ├─ tap p[92] · 2756 ← see A5
   │  │  │     ├─ tap p[88] · 2691 ← see A5
   │  │  │     ├─ tap p[82] · 771 ← see A5
   │  │  │     ├─ tap p[76] · 599 ← see A5
   │  │  │     ├─ tap p[70] · 500 ← see A5
   │  │  │     ├─ tap p[60] · 494 ← see A5
   │  │  │     ├─ tap p[157] · 4283 ← see B5
   │  │  │     ├─ tap p[154] · 4218 ← see B5
   │  │  │     ├─ tap p[150] · 4095 ← see B5
   │  │  │     ├─ tap p[146] · 3896 ← see B5
   │  │  │     ├─ tap p[142] · 3523 ← see B5
   │  │  │     ├─ tap p[138] · 3305 ← see B5
   │  │  │     ├─ tap p[131] · 636 ← see B5
   │  │  │     ├─ tap p[125] · 561 ← see B5
   │  │  │     ├─ tap p[119] · 375 ← see B5
   │  │  │     ├─ tap p[113] · 351 ← see B5
   │  │  │     └─ tap p[163] · 1 ← ↩ B6
   │  │  └─ tap p[299] · 1 ← B9 · p[310] · sum
   │  │     ├─ tap p[247] · 8511 ← ↩ A10
   │  │     ├─ tap p[282] · 2262 ← see B7
   │  │     └─ tap p[299] · 1 ← ↩ B9
   │  ├─ tap p[276] · 2262 ← A7 · p[197] · sum
   │  │  ├─ tap p[110] · 3331 ← see B5
   │  │  ├─ tap p[106] · 3159 ← see B5
   │  │  ├─ tap p[102] · 2798 ← see B5
   │  │  ├─ tap p[98] · 2609 ← see B5
   │  │  ├─ tap p[94] · 2544 ← see B5
   │  │  ├─ tap p[90] · 2447 ← see B5
   │  │  ├─ tap p[83] · 719 ← see B5
   │  │  ├─ tap p[77] · 543 ← see B5
   │  │  ├─ tap p[71] · 460 ← see B5
   │  │  ├─ tap p[61] · 430 ← see B5
   │  │  ├─ tap p[152] · 4153 ← see A5
   │  │  ├─ tap p[148] · 4023 ← see A5
   │  │  ├─ tap p[144] · 3877 ← see A5
   │  │  ├─ tap p[140] · 3828 ← see A5
   │  │  ├─ tap p[136] · 3448 ← see A5
   │  │  ├─ tap p[130] · 993 ← see A5
   │  │  ├─ tap p[124] · 529 ← see A5
   │  │  ├─ tap p[118] · 350 ← see A5
   │  │  ├─ tap p[112] · 340 ← see A5
   │  │  └─ tap p[159] · 1 ← A6 · p[192] · sum
   │  │     ├─ tap p[110] · 3331 ← see B5
   │  │     ├─ tap p[106] · 3159 ← see B5
   │  │     ├─ tap p[102] · 2798 ← see B5
   │  │     ├─ tap p[98] · 2609 ← see B5
   │  │     ├─ tap p[94] · 2544 ← see B5
   │  │     ├─ tap p[90] · 2447 ← see B5
   │  │     ├─ tap p[83] · 719 ← see B5
   │  │     ├─ tap p[77] · 543 ← see B5
   │  │     ├─ tap p[71] · 460 ← see B5
   │  │     ├─ tap p[61] · 430 ← see B5
   │  │     ├─ tap p[152] · 4153 ← see A5
   │  │     ├─ tap p[148] · 4023 ← see A5
   │  │     ├─ tap p[144] · 3877 ← see A5
   │  │     ├─ tap p[140] · 3828 ← see A5
   │  │     ├─ tap p[136] · 3448 ← see A5
   │  │     ├─ tap p[130] · 993 ← see A5
   │  │     ├─ tap p[124] · 529 ← see A5
   │  │     ├─ tap p[118] · 350 ← see A5
   │  │     ├─ tap p[112] · 340 ← see A5
   │  │     └─ tap p[159] · 1 ← ↩ A6
   │  └─ tap p[294] · 1 ← A9 · p[303] · sum
   │     ├─ tap p[254] · 8511 ← see B10
   │     ├─ tap p[276] · 2262 ← see A7
   │     └─ tap p[294] · 1 ← ↩ A9
   ├─ tap p[184] · 6545 ← see A10
   ├─ tap p[180] · 5365 ← see A10
   ├─ tap p[176] · 4283 ← see A10
   ├─ tap p[172] · 2938 ← see A10
   ├─ tap p[168] · 2086 ← see A10
   ├─ tap p[165] · 737 ← see A10
   ├─ tap p[239] · 8060 ← see B10
   ├─ tap p[236] · 7049 ← see B10
   ├─ tap p[232] · 6116 ← see B10
   ├─ tap p[228] · 4728 ← see B10
   ├─ tap p[224] · 3532 ← see B10
   ├─ tap p[220] · 2333 ← see B10
   ├─ tap p[216] · 1384 ← see B10
   ├─ tap p[212] · 250 ← see B10
   └─ tap p[248] · 0 ← see B6
Output R
└─ tap p[270] · 0 ← A8 · p[255] · sum
   ├─ tap p[195] · 7712 ← see B10
   ├─ tap p[190] · 6652 ← see B10
   ├─ tap p[186] · 5430 ← see B10
   ├─ tap p[182] · 4364 ← see B10
   ├─ tap p[178] · 3146 ← see B10
   ├─ tap p[174] · 1937 ← see B10
   ├─ tap p[170] · 828 ← see B10
   ├─ tap p[234] · 8427 ← see A10
   ├─ tap p[230] · 7023 ← see A10
   ├─ tap p[226] · 5768 ← see A10
   ├─ tap p[222] · 4800 ← see A10
   ├─ tap p[218] · 3809 ← see A10
   ├─ tap p[214] · 2694 ← see A10
   ├─ tap p[210] · 1465 ← see A10
   ├─ tap p[207] · 243 ← see A10
   └─ tap p[244] · 0 ← see A6
Branch A4 · p[46]
├─ tap p[40] · 198 ← ↩ A4
├─ tap p[22] · 126 ← A3 · p[32] · sum
│  ├─ tap p[22] · 126 ← ↩ A3
│  └─ tap p[12] · 293 ← A1 · p[14]
│     └─ input R
└─ tap p[12] · 293 ← see A1
Branch B4 · p[50]
├─ tap p[41] · 240 ← ↩ B4
├─ tap p[23] · 146 ← B3 · p[36] · sum
│  ├─ tap p[23] · 146 ← ↩ B3
│  └─ tap p[13] · 293 ← B1 · p[18]
│     └─ input L
└─ tap p[13] · 293 ← see B1
)DSP"};

// Modulation sources and their initial states.
// Four rotating pairs per channel. SIZE, SPIN and WANDER at recall.
static constexpr Spin300Spec motion={false,16,38,55};
static constexpr Model movement={"300-44",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,nullptr,nullptr,&motion};

// Geometry300 uses src/control/room300.cpp and the current panel positions.
// Each remaining control owns its graph edges and calibration points.
// Key, minimum, maximum, initial, label, mapped, role.
// Each edge lists its law and (panel position, coefficient) pairs.

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,40,"RT REVERB TIME"), Graph, Normal, {
        {252, AmbienceRT, {}, -1},
        {258, AmbienceRT, {}, 1},
    }},
    {dial(3,0,25,17,"RVL REVERB LEVEL"), Graph, Normal, {}}, // Spin300::volume
    {dial(0,0,63,16,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(4,0,15,7,"ROL HF ROLLOFF"), Graph, Normal, {
        {160, TrebleHistory300, {}},
        {162, TrebleInput300, {}},
        {164, TrebleHistory300, {}},
        {167, TrebleInput300, {}},
    }},
    {dial(7,0,99,62,"DIF DIFFUSION"), Graph, Normal, {
        {26, DiffuseHalf, {}},
        {30, DiffuseHalf, {}},
        {34, DiffuseFull, {}},
        {38, DiffuseFull, {}},
        {42, DiffuseHalf, {}},
        {44, DiffuseHalf, {}},
        {48, DiffuseFull, {}},
        {52, DiffuseFull, {}},
    }},
    {dial(8,0,1199,73,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(5,0,48,38,"SPN SPIN"), Graph, Rate, {}},
    {dial(6,0,255,55,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"DDLY DRY DELAY"), Graph, Normal, {
        {264, AmbienceDry300, {}},
        {269, AmbienceDry300, {}},
    }},
};

static constexpr PanelSpec panel={"300-44",9,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-44","5.5 LIVING ROOM",300,48000,2,333,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_1_1, factory::layout300L_studio0_1_1Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
