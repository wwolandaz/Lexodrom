#pragma once
// 224X · 224-0C · 224X 0C
// Preset definition. Shared DSP code in algorithms/224X/vintage0C.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage0C(Dsp &,uint32_t,int,int);
namespace p224_0C {

static constexpr Patch dsp{kernel_224X_vintage0C, "224X/vintage0C", R"DSP(224X · 224X 0C
33139 Hz · 1 input · 2 outputs · 46 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Group scanner → tap phases and offsets
Delay heads · 6.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph
   1       0 … 255       97   F2                      Graph
   2       0 … 255       34   F3                      Graph
   3       0 … 255      184   F4                      Graph
   4       0 … 255       87   F5                      Graph
   5       0 … 255        2   F6                      Graph

Signal tree at factory settings · from outputs to sources
Program 0C. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 33, B = 0. Delays are in samples.
Output L
├─ tap 1434 · 1 ← A33 · 1433
│  └─ tap 1422 · 1 ← A14 · 1421
│     └─ tap p[22] · 1 ← A8 · 2816
│        └─ tap 22751 · 4830 ← A21 · 17921 · sum
│           ├─ tap 971 · 1 ← A19 · 970 · sum
│           │  ├─ tap 811 · 1 ← see A17
│           │  └─ tap 970 · 159 ← see A18
│           ├─ tap 1379 · 408 ← A20 · 971 · sum
│           │  ├─ tap 1379 · 408 ← ↩ A20
│           │  └─ tap 971 · 1 ← see A19
│           └─ tap 17922 · 1 ← ↩ A21
├─ tap 1432 · 1 ← A32 · 1431
│  └─ tap 1420 · 1 ← A13 · 1419
│     └─ tap p[18] · 1 ← A7 · 2560
│        └─ tap 22071 · 4150 ← see A21
├─ tap 1430 · 1 ← A31 · 1429
│  └─ tap 1418 · 1 ← A12 · 1417
│     └─ tap p[14] · 1 ← A6 · 2304
│        └─ tap 20983 · 3062 ← see A21
├─ tap 1428 · 1 ← A30 · 1427
│  └─ tap 1416 · 1 ← A11 · 1415
│     └─ tap p[10] · 1 ← A5 · 2048
│        └─ tap 5932 · 2858 ← A2 · 3074 · sum
│           ├─ tap 755 · 1 ← A27 · 754 · sum
│           │  ├─ tap 251 · 1 ← see A25
│           │  └─ tap 754 · 503 ← see A26
│           └─ tap 3075 · 1 ← ↩ A2
├─ tap 1426 · 1 ← A29 · 1425
│  └─ tap 1414 · 1 ← A10 · 1413
│     └─ tap p[6] · 1 ← A4 · 1792
│        └─ tap 3892 · 818 ← see A2
└─ tap 1424 · 1 ← A28 · 1423
   └─ tap 1412 · 1 ← A9 · 1411
      └─ tap p[2] · 1 ← A3 · 1536
         └─ tap 4300 · 1226 ← see A2
Output R
├─ tap 1434 · 1 ← see A33
├─ tap 1432 · 1 ← see A32
├─ tap 1430 · 1 ← see A31
├─ tap 1428 · 1 ← see A30
├─ tap 1426 · 1 ← see A29
└─ tap 1424 · 1 ← see A28
Branch A17 · 810
├─ tap 760 · 1 ← A15 · 759
│  └─ input L
└─ tap 810 · 50 ← A16 · 760 · sum
   ├─ tap 810 · 50 ← ↩ A16
   └─ tap 760 · 1 ← see A15
Branch A18 · 811
├─ tap 970 · 159 ← ↩ A18
└─ tap 811 · 1 ← see A17
Branch A25 · 250
├─ tap 62 · 1 ← A23 · 61 · sum
│  ├─ tap 2 · 2 ← A1 · 0
│  │  └─ input L
│  └─ tap 61 · 59 ← A22 · 2 · sum
│     ├─ tap 61 · 59 ← ↩ A22
│     └─ tap 2 · 2 ← see A1
└─ tap 250 · 188 ← A24 · 62 · sum
   ├─ tap 250 · 188 ← ↩ A24
   └─ tap 62 · 1 ← see A23
Branch A26 · 251
├─ tap 754 · 503 ← ↩ A26
└─ tap 251 · 1 ← see A25
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.
// Clock costs for an isolated fader movement from recall.
// Lower bound, poll, update, next poll, refresh and display.
static constexpr FaderBand fader5[]={
    {0,35372,3508,1925,2384,568},
    {4,35382,3508,1925,2384,568},
    {8,35422,3508,1925,2384,568},
    {12,35452,3508,1925,2384,568},
    {16,35462,3508,1925,2384,568},
    {20,35492,3508,1925,2384,568},
    {24,24219,3508,1925,2384,568},
    {25,8651,3508,1925,2384,568},
    {85,1925,2983,1925,2384,568},
    {86,1957,2983,1957,2384,568},
    {87,1979,2983,1979,2384,568},
    {88,8712,3508,1979,2384,568},
};
static constexpr FaderBand fader4[]={
    {0,8934,3508,1925,2384,568},
    {182,1925,2983,1925,2384,568},
    {183,1957,2983,1957,2384,568},
    {184,1979,2983,1979,2384,568},
    {185,8995,3508,1979,2384,568},
    {254,24540,3508,1979,2384,568},
    {255,25857,3508,1979,2384,568},
};
// Primary fader after pickup, indexed by the current latched code.
static constexpr TravelBand travel[]={
    {0,35260,3508},
    {4,35270,3508},
    {8,35310,3508},
    {12,35340,3508},
    {16,35350,3508},
    {20,35380,3508},
    {24,35360,3508},
    {28,35405,3508},
    {32,35425,3508},
    {36,35435,3508},
    {40,35455,3508},
    {44,35405,3508},
    {48,35435,3508},
    {52,35440,3508},
    {56,35460,3508},
    {60,35510,3508},
    {64,35460,3508},
    {68,35470,3508},
    {72,35510,3508},
    {76,35540,3508},
    {80,35565,3508},
    {84,35595,3508},
    {88,35495,3508},
    {92,35525,3508},
    {96,35545,3508},
    {100,35555,3508},
    {104,35550,3508},
    {108,35540,3508},
    {112,35570,3508},
    {116,35580,3508},
    {120,35600,3508},
    {124,35650,3508},
    {128,35565,3508},
    {132,35575,3508},
    {136,35615,3508},
    {140,35645,3508},
    {144,35625,3508},
    {148,35655,3508},
    {156,35660,3508},
    {160,35680,3508},
    {164,35690,3508},
    {172,35640,3508},
    {176,35620,3508},
    {180,35665,3508},
    {184,35685,3508},
    {188,35695,3508},
    {192,35665,3508},
    {196,35675,3508},
    {204,35740,3508},
    {208,35730,3508},
    {212,35740,3508},
    {216,35720,3508},
    {220,35730,3508},
    {228,35740,3508},
    {232,35775,3508},
    {236,35785,3508},
    {240,35775,3508},
    {244,35785,3508},
    {248,35805,3508},
    {252,35815,3508},
};
// Graph edge, latch position, signed gain sum, initial phase.
static constexpr GroupHead heads[]={
    {2,20,32,0},
    {6,23,32,4},
    {10,26,32,8},
    {14,29,32,12},
    {18,32,32,16},
    {22,35,32,12},
};
static constexpr GroupSpec group={
    99,244,256,2384,568,heads,
    {{4,fader5,std::size(fader5)},{3,fader4,std::size(fader4)}},
    travel,std::size(travel),24,252
};
static constexpr Model movement={"224-0C",nullptr,0,nullptr,0,nullptr,0,&group,std::size(heads),0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Normal, {}},
    {dial(1,0,255,97,"F2"), Graph, Normal, {}},
    {dial(2,0,255,34,"F3"), Graph, Normal, {}},
    {dial(3,0,255,184,"F4"), Graph, Normal, {}}, // Group224
    {dial(4,0,255,87,"F5"), Graph, Normal, {}}, // Group224
    {dial(5,0,255,2,"F6"), Graph, Normal, {}},
};

static constexpr PanelSpec panel={"224-0C",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-0C","224X 0C",224,33139,1,46,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<46>, {}, {
    {0, 1}, {1, 31}, {2, 1537}, {4, 1538}, {6, 1793}, {8, 1794},
    {10, 2049}, {12, 2050}, {14, 2305}, {16, 2306}, {18, 2561}, {20, 2562},
    {22, 2817}, {24, 2818}, {26, 4}, {27, 32}, {28, -4}, {29, 3},
    {30, 32}, {31, -3}, {32, 2}, {33, 32}, {34, -2}, {35, 1},
    {36, 31}, {37, 4}, {38, 32}, {39, -4}, {40, 3}, {41, 32},
    {42, -3}, {43, 2}, {44, 32}, {45, -2},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
