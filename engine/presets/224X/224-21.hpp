#pragma once
// 224X · 224-21 · 224X 21
// Preset definition. Shared DSP code in algorithms/224X/vintage21.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage21(Dsp &,uint32_t,int,int);
namespace p224_21 {

static constexpr Patch dsp{kernel_224X_vintage21, "224X/vintage21", R"DSP(224X · 224X 21
33139 Hz · 1 input · 2 outputs · 67 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Group scanner → tap phases and offsets
Delay heads · 9.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph
   1       0 … 255       97   F2                      Graph
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 21. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap 22966 · 1226 ← A19 · 21740
│  └─ input L
├─ tap 17873 · 2348 ← A1 · 15525
│  └─ input L
├─ tap 16071 · 546 ← see A1
├─ tap 1276 · 450 ← A8 · 826 · sum
│  ├─ tap 308 · 2 ← A6 · 306 · sum
│  │  ├─ tap 113 · 1 ← A4 · 112 · sum
│  │  │  ├─ tap 13546 · 1 ← A21 · 13545
│  │  │  │  └─ tap p[62] · 2 ← see A19
│  │  │  ├─ tap 12111 · 1 ← A18 · 12110
│  │  │  │  └─ tap p[21] · 2 ← see A1
│  │  │  ├─ tap 112 · 79 ← A3 · 33 · sum
│  │  │  │  ├─ tap 112 · 79 ← ↩ A3
│  │  │  │  ├─ tap 13546 · 1 ← see A21
│  │  │  │  └─ tap 12111 · 1 ← see A18
│  │  │  └─ tap 113 · 1 ← ↩ A4
│  │  └─ tap 306 · 193 ← A5 · 113 · sum
│  │     ├─ tap 306 · 193 ← ↩ A5
│  │     ├─ tap 13546 · 1 ← see A21
│  │     ├─ tap 12111 · 1 ← see A18
│  │     ├─ tap 112 · 79 ← see A3
│  │     └─ tap 113 · 1 ← see A4
│  └─ tap 826 · 518 ← A7 · 308 · sum
│     ├─ tap 826 · 518 ← ↩ A7
│     └─ tap 308 · 2 ← see A6
├─ tap 15243 · 401 ← A20 · 14842 · sum
│  ├─ tap p[55] · 988 ← A24 · 10908
│  │  └─ tap 10908 · 2718 ← A17 · 8190 · sum
│  │     ├─ tap 1009 · 183 ← see A8
│  │     └─ tap 14 · 1 ← A15 · 13 · sum
│  │        ├─ tap 14 · 1 ← ↩ A15
│  │        └─ tap 11859 · 951 ← ↩ A24
│  ├─ tap p[51] · 441 ← see A24
│  ├─ tap 10568 · 2378 ← see A17
│  ├─ tap p[47] · 1586 ← see A17
│  ├─ tap p[43] · 2195 ← A23 · 5780
│  │  └─ tap 5780 · 1175 ← A14 · 4605 · sum
│  │     ├─ tap 1009 · 183 ← see A8
│  │     └─ tap 7 · 1 ← A12 · 6 · sum
│  │        ├─ tap 7 · 1 ← ↩ A12
│  │        └─ tap 7930 · 2150 ← ↩ A23
│  ├─ tap p[39] · 1572 ← see A23
│  ├─ tap p[35] · 685 ← see A23
│  ├─ tap 5659 · 1054 ← see A14
│  ├─ tap 4290 · 657 ← A22 · 3633
│  │  └─ tap 3633 · 2269 ← A11 · 1364 · sum
│  │     ├─ tap 1009 · 183 ← see A8
│  │     └─ tap 1 · 1 ← A9 · 0 · sum
│  │        ├─ tap 1 · 1 ← ↩ A9
│  │        └─ tap 4290 · 657 ← ↩ A22
│  ├─ tap p[31] · 211 ← see A22
│  ├─ tap p[27] · 1926 ← see A11
│  └─ tap p[23] · 852 ← see A11
├─ tap 13511 · 1401 ← see A18
├─ tap 13136 · 1026 ← see A18
└─ tap 12521 · 411 ← see A18
Output R
├─ tap 17159 · 1634 ← see A1
├─ tap 23612 · 1872 ← see A19
├─ tap 22558 · 818 ← see A19
├─ tap 1009 · 183 ← see A8
├─ tap 14843 · 1 ← see A20
├─ tap 14742 · 1197 ← see A21
├─ tap 14270 · 725 ← see A21
└─ tap 13675 · 130 ← see A21
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.
// Clock costs for an isolated fader movement from recall.
// Lower bound, poll, update, next poll, refresh and display.
static constexpr FaderBand fader1[]={
    {0,24022,20494,1925,2524,5853},
    {8,24022,20458,1925,2524,5853},
    {27,24022,20402,1925,2468,5853},
    {32,24057,20402,1925,2468,5853},
    {43,24057,20318,1925,2384,5853},
    {59,24057,20458,1925,2524,5853},
    {64,24057,20438,1925,2524,5853},
    {72,24057,20406,1925,2524,5853},
    {80,24057,20374,1925,2524,5853},
    {85,23976,9317,1925,2524,5853},
    {86,9913,6603,1925,2524,5853},
    {132,1925,3466,1925,2524,5853},
    {133,1957,3466,1957,2524,5853},
    {134,1979,3466,1979,2524,5853},
    {135,9974,6603,1979,2524,5853},
};
static constexpr FaderBand fader2[]={
    {0,24041,20505,1925,2524,5853},
    {8,24041,20487,1925,2524,5853},
    {27,24041,20431,1925,2468,5853},
    {32,24076,20431,1925,2468,5853},
    {43,24076,20347,1925,2384,5853},
    {59,24076,20487,1925,2524,5853},
    {64,24076,20407,1925,2524,5853},
    {85,23995,9317,1925,2524,5853},
    {86,9932,6603,1925,2524,5853},
    {95,1925,3466,1925,2524,5853},
    {96,1957,3466,1957,2524,5853},
    {97,1979,3466,1979,2524,5853},
    {98,9993,6603,1979,2524,5853},
};
// Primary fader after pickup, indexed by the current latched code.
static constexpr TravelBand travel[]={
    {0,23910,20494,2524,5853},
    {8,23910,20458,2524,5853},
    {27,23910,20402,2468,5853},
    {32,23945,20402,2468,5853},
    {43,23945,20318,2384,5853},
    {59,23945,20458,2524,5853},
    {64,23945,20438,2524,5853},
    {72,23945,20406,2524,5853},
    {80,23945,20374,2524,5853},
    {88,23980,20374,2524,5853},
    {91,23980,20374,2524,5888},
    {128,24015,20364,2524,5888},
    {139,24015,20308,2468,5888},
    {152,24050,20308,2468,5888},
    {155,24050,20280,2440,5888},
    {168,24085,20280,2440,5888},
    {171,24085,20224,2384,5923},
    {184,24120,20224,2384,5923},
    {187,24120,20364,2524,5923},
    {192,24155,20374,2524,5923},
    {200,24190,20374,2524,5923},
    {208,24527,20374,2524,5923},
    {219,24527,20402,2552,5958},
    {232,24562,20402,2552,5958},
    {235,24562,20374,2524,5958},
    {240,24593,20374,2524,5958},
    {248,24738,20374,2524,5958},
    {251,24738,20318,2468,5993},
};
// Decay feedback by detent, one row per distinct loop.
static constexpr int levels[][32]={
    {-6,-6,-5,-5,-4,-3,-3,-2,-1,-1,0,0,1,2,2,3,4,4,4,4,5,5,5,5,6,6,6,6,6,6,7,7},
    {-9,-9,-8,-7,-6,-5,-3,-2,-1,0,0,1,1,2,2,3,3,3,4,4,4,4,5,5,5,5,6,6,6,6,7,7},
    {-8,-8,-7,-6,-5,-4,-3,-2,-1,0,0,1,2,2,3,3,4,4,5,5,5,6,6,6,7,7,7,7,8,8,8,9},
};
// Graph edge, latch position, signed gain sum, initial phase.
static constexpr GroupHead heads[]={
    {23,51,14,0},
    {27,53,14,4},
    {31,55,14,8},
    {35,59,-14,12},
    {39,61,-14,8},
    {43,63,14,4},
    {47,65,-14,0},
    {51,68,14,4},
    {55,70,14,8},
};
static constexpr GroupSpec group={
    99,244,256,2524,5853,heads,
    {{0,fader1,std::size(fader1)},{1,fader2,std::size(fader2)}},
    travel,std::size(travel),85,85,levels
};
static constexpr Model movement={"224-21",nullptr,0,nullptr,0,nullptr,0,&group,std::size(heads),0,{}};

static constexpr Options options=[] {
    Options opts{};
    opts.fader={179,10221,2714};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={49,true, 6107,15907,{
    {2,tone224::Direct}, {3,tone224::Complement}, {8,tone224::Direct}, {9,tone224::Complement}, {14,tone224::Direct}, {15,tone224::Complement}
}};
static constexpr tone224::Route toneF4={246,true, 6248,15682,{
    {0,tone224::Direct,-1}, {1,tone224::Complement}, {6,tone224::Direct,-1}, {7,tone224::Complement}, {12,tone224::Direct,-1}, {13,tone224::Complement}
}};
static constexpr tone224::Route toneF5={32,false, 6130,18904,{
    {18,tone224::E}, {19,tone224::E,-1}, {20,tone224::E}, {59,tone224::E}, {60,tone224::E}, {61,tone224::E,-1}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Normal, {}}, // Group224
    {dial(1,0,255,97,"F2"), Graph, Normal, {}}, // Group224
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-21",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-21","224X 21",224,33139,1,67,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<67>, {}, {
    {4, 25}, {5, 0}, {10, 25}, {11, 0}, {16, 23}, {17, 0},
    {21, 15527}, {22, 32}, {23, 2216}, {25, 2217}, {27, 3290}, {29, 3291},
    {31, 3844}, {33, 3845}, {35, 6465}, {37, 6466}, {39, 7352}, {41, 7353},
    {43, 7975}, {45, 7976}, {47, 9776}, {49, 9777}, {51, 11349}, {53, 11350},
    {55, 11896}, {57, 11897}, {62, 21742}, {63, 32}, {64, 28}, {65, 28},
    {66, 28},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
