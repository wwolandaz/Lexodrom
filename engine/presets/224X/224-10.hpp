#pragma once
// 224X · 224-10 · 224X 10
// Preset definition. Shared DSP code in algorithms/224X/vintage10.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage10(Dsp &,uint32_t,int,int);
namespace p224_10 {

static constexpr Patch dsp{kernel_224X_vintage10, "224X/vintage10", R"DSP(224X · 224X 10
33139 Hz · 1 input · 2 outputs · 62 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Group scanner → tap phases and offsets
Delay heads · 8.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph
   1       0 … 255       97   F2                      Graph
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 10. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 27, B = 0. Delays are in samples.
Output L
├─ tap 3686 · 2927 ← A10 · 759 · sum
│  ├─ tap 758 · 2 ← A7 · 756 · sum
│  │  ├─ tap 253 · 2 ← A5 · 251 · sum
│  │  │  ├─ tap 63 · 2 ← A3 · 61 · sum
│  │  │  │  ├─ tap p[0] · 2 ← A1 · 16082 · sum
│  │  │  │  │  ├─ tap 16083 · 1 ← ↩ A1
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap 61 · 59 ← A2 · 2 · sum
│  │  │  │     ├─ tap 61 · 59 ← ↩ A2
│  │  │  │     └─ tap p[0] · 2 ← see A1
│  │  │  └─ tap 251 · 188 ← A4 · 63 · sum
│  │  │     ├─ tap 251 · 188 ← ↩ A4
│  │  │     └─ tap 63 · 2 ← see A3
│  │  └─ tap 756 · 503 ← A6 · 253 · sum
│  │     ├─ tap 756 · 503 ← ↩ A6
│  │     └─ tap 253 · 2 ← see A5
│  └─ tap 16081 · 1 ← A8 · 16080 · sum
│     ├─ tap 16081 · 1 ← ↩ A8
│     └─ tap 3686 · 2927 ← ↩ A10
├─ tap p[25] · 2473 ← see A10
├─ tap p[21] · 1931 ← see A10
├─ tap 1611 · 852 ← see A10
├─ tap 15530 · 550 ← A27 · 14980 · sum
│  ├─ tap p[49] · 3131 ← A16 · 7015 · sum
│  │  ├─ tap 16064 · 1 ← A26 · 16063 · sum
│  │  │  ├─ tap 15706 · 1 ← A24 · 15705 · sum
│  │  │  │  ├─ tap 15574 · 1 ← A22 · 15573 · sum
│  │  │  │  │  ├─ tap p[35] · 2 ← see A17
│  │  │  │  │  └─ tap 15573 · 41 ← see A21
│  │  │  │  └─ tap 15705 · 131 ← A23 · 15574 · sum
│  │  │  │     ├─ tap 15705 · 131 ← ↩ A23
│  │  │  │     └─ tap 15574 · 1 ← see A22
│  │  │  └─ tap 16063 · 357 ← A25 · 15706 · sum
│  │  │     ├─ tap 16063 · 357 ← ↩ A25
│  │  │     └─ tap 15706 · 1 ← see A24
│  │  └─ tap 16073 · 1 ← A14 · 16072 · sum
│  │     ├─ tap 16073 · 1 ← ↩ A14
│  │     └─ tap 10686 · 3671 ← ↩ A16
│  ├─ tap 9591 · 2576 ← see A16
│  ├─ tap 8815 · 1800 ← see A16
│  ├─ tap p[45] · 1006 ← see A16
│  ├─ tap p[41] · 2789 ← A13 · 3689 · sum
│  │  ├─ tap 758 · 2 ← see A7
│  │  └─ tap 16069 · 1 ← A11 · 16068 · sum
│  │     ├─ tap 16069 · 1 ← ↩ A11
│  │     └─ tap 7012 · 3323 ← ↩ A13
│  ├─ tap 5873 · 2184 ← see A13
│  ├─ tap p[37] · 1009 ← see A13
│  └─ tap 4164 · 475 ← see A13
└─ tap 757 · 1 ← see A7
Output R
├─ tap 14954 · 4265 ← A20 · 10689 · sum
│  ├─ tap 16064 · 1 ← see A26
│  └─ tap 16077 · 1 ← A18 · 16076 · sum
│     ├─ tap 16077 · 1 ← ↩ A18
│     └─ tap 14661 · 3972 ← ↩ A20
├─ tap 14272 · 3583 ← see A20
├─ tap p[58] · 2388 ← see A20
├─ tap p[54] · 1424 ← see A20
├─ tap 14981 · 1 ← see A27
└─ tap 16064 · 1 ← see A26
Branch A17 · 24424
├─ tap 24425 · 1 ← ↩ A17
└─ input L
Branch A21 · 15532
├─ tap 15573 · 41 ← ↩ A21
└─ tap p[35] · 2 ← see A17
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.
// Clock costs for an isolated fader movement from recall.
// Lower bound, poll, update, next poll, refresh and display.
static constexpr FaderBand fader1[]={
    {0,23304,19772,1925,2524,5494},
    {8,23304,19727,1925,2524,5494},
    {27,23304,19671,1925,2468,5494},
    {32,23339,19671,1925,2468,5494},
    {43,23339,19587,1925,2384,5494},
    {59,23339,19727,1925,2524,5494},
    {64,23339,19717,1925,2524,5494},
    {72,23339,19653,1925,2524,5494},
    {80,23339,19637,1925,2524,5494},
    {85,23258,9317,1925,2524,5494},
    {86,9195,6603,1925,2524,5494},
    {132,1925,3466,1925,2524,5494},
    {133,1957,3466,1957,2524,5494},
    {134,1979,3466,1979,2524,5494},
    {135,9256,6603,1979,2524,5494},
};
static constexpr FaderBand fader2[]={
    {0,23323,19698,1925,2524,5494},
    {8,23323,19680,1925,2524,5494},
    {27,23323,19624,1925,2468,5494},
    {32,23358,19624,1925,2468,5494},
    {43,23358,19540,1925,2384,5494},
    {59,23358,19680,1925,2524,5494},
    {64,23358,19670,1925,2524,5494},
    {85,23277,9317,1925,2524,5494},
    {86,9214,6603,1925,2524,5494},
    {95,1925,3466,1925,2524,5494},
    {96,1957,3466,1957,2524,5494},
    {97,1979,3466,1979,2524,5494},
    {98,9275,6603,1979,2524,5494},
};
// Primary fader after pickup, indexed by the current latched code.
static constexpr TravelBand travel[]={
    {0,23192,19772,2524,5494},
    {8,23192,19727,2524,5494},
    {27,23192,19671,2468,5494},
    {32,23227,19671,2468,5494},
    {43,23227,19587,2384,5494},
    {59,23227,19727,2524,5494},
    {64,23227,19717,2524,5494},
    {72,23227,19653,2524,5494},
    {80,23227,19637,2524,5494},
    {88,23262,19637,2524,5494},
    {91,23262,19637,2524,5529},
    {128,23297,19607,2524,5529},
    {139,23297,19551,2468,5529},
    {152,23332,19551,2468,5529},
    {155,23332,19523,2440,5529},
    {168,23367,19523,2440,5529},
    {171,23367,19467,2384,5564},
    {184,23402,19467,2384,5564},
    {187,23402,19607,2524,5564},
    {192,23437,19607,2524,5564},
    {200,23472,19607,2524,5564},
    {208,23809,19607,2524,5564},
    {219,23809,19635,2552,5599},
    {232,23844,19635,2552,5599},
    {235,23844,19607,2524,5599},
    {240,23875,19607,2524,5599},
    {248,24020,19607,2524,5599},
    {251,24020,19551,2468,5634},
};
// Decay feedback by detent, one row per distinct loop.
static constexpr int levels[][32]={
    {-9,-9,-8,-7,-6,-5,-3,-2,-1,0,0,1,2,2,3,3,4,4,5,5,6,6,6,7,7,7,8,8,8,8,9,9},
    {-10,-10,-8,-7,-6,-5,-3,-2,-1,0,0,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,8,8,9,9,9,10},
    {-10,-10,-9,-8,-6,-5,-4,-2,-1,0,0,1,2,2,3,4,5,5,6,6,7,7,8,8,9,9,9,9,10,10,10,11},
};
// Graph edge, latch position, signed gain sum, initial phase.
static constexpr GroupHead heads[]={
    {21,42,13,0},
    {25,44,12,4},
    {37,76,-13,8},
    {41,79,11,12},
    {45,81,-14,8},
    {49,85,11,4},
    {54,90,14,0},
    {58,92,13,4},
};
static constexpr GroupSpec group={
    101,244,256,2524,5494,heads,
    {{0,fader1,std::size(fader1)},{1,fader2,std::size(fader2)}},
    travel,std::size(travel),85,85,levels
};
static constexpr Model movement={"224-10",nullptr,0,nullptr,0,nullptr,0,&group,std::size(heads),0,{}};

static constexpr Options options=[] {
    Options opts{};
    opts.fader={243,9464,2714};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={43,true, 5772,16319,{
    {4,tone224::Direct}, {5,tone224::Complement}, {10,tone224::Direct}, {11,tone224::Complement}, {16,tone224::Direct}, {17,tone224::Complement}, {31,tone224::Direct}, {32,tone224::Complement}
}};
static constexpr tone224::Route toneF4={246,true, 5889,16067,{
    {2,tone224::Direct}, {3,tone224::Complement}, {8,tone224::Direct}, {9,tone224::Complement}, {14,tone224::Direct}, {15,tone224::Complement}, {29,tone224::Direct}, {30,tone224::Complement}
}};
static constexpr tone224::Route toneF5={85,true, 5884,18319,{
    {20,tone224::F}, {53,tone224::F}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Normal, {}}, // Group224
    {dial(1,0,255,97,"F2"), Graph, Normal, {}}, // Group224
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-10",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-10","224X 10",224,33139,1,62,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<62>, {}, {
    {0, 16084}, {1, 16}, {6, 22}, {7, 0}, {12, 21}, {13, 0},
    {18, 20}, {19, 0}, {21, 2690}, {23, 2691}, {25, 3232}, {27, 3233},
    {33, 20}, {34, 0}, {35, 24426}, {36, 16}, {37, 4698}, {39, 4699},
    {41, 6478}, {43, 6479}, {45, 8021}, {47, 8022}, {49, 10146}, {51, 10147},
    {54, 12113}, {56, 12114}, {58, 13077}, {60, 13078},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
