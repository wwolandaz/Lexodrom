#pragma once
// 224X · 224-05 · 224X 05
// Preset definition. Shared DSP code in algorithms/224X/vintage05.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage05(Dsp &,uint32_t,int,int);
namespace p224_05 {

static constexpr Patch dsp{kernel_224X_vintage05, "224X/vintage05", R"DSP(224X · 224X 05
33139 Hz · 1 input · 2 outputs · 52 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Group scanner → tap phases and offsets
Delay heads · 4.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph
   1       0 … 255       97   F2                      Graph
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 05. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 38, B = 0. Delays are in samples.
Output L
├─ tap 9215 · 464 ← A7 · 8751 · sum
│  ├─ tap 4860 · 249 ← A5 · 4611 · sum
│  │  ├─ tap 1885 · 1247 ← A16 · 638 · sum
│  │  │  ├─ tap 246 · 2 ← A14 · 244 · sum
│  │  │  │  ├─ tap 5 · 3 ← A38 · 2 · sum
│  │  │  │  │  ├─ tap p[46] · 2 ← see A1
│  │  │  │  │  ├─ tap 22116 · 1 ← see A37
│  │  │  │  │  └─ tap 22114 · 1 ← see A36
│  │  │  │  └─ tap 244 · 239 ← A13 · 5 · sum
│  │  │  │     ├─ tap 244 · 239 ← ↩ A13
│  │  │  │     └─ tap 5 · 3 ← see A38
│  │  │  └─ tap 638 · 392 ← A15 · 246 · sum
│  │  │     ├─ tap 638 · 392 ← ↩ A15
│  │  │     └─ tap 246 · 2 ← see A14
│  │  └─ tap 4611 · 1 ← A3 · 4610 · sum
│  │     ├─ tap 2665 · 780 ← A4 · 1885 · sum
│  │     │  ├─ tap 4611 · 1 ← ↩ A3
│  │     │  └─ tap 1885 · 1247 ← see A16
│  │     └─ tap p[0] · 1941 ← A2 · 2665 · sum
│  │        ├─ tap p[0] · 1941 ← ↩ A2
│  │        └─ tap 2665 · 780 ← see A4
│  └─ tap 8751 · 1433 ← A10 · 7318 · sum
│     ├─ tap 4861 · 1 ← A6 · 4860 · sum
│     │  ├─ tap 8751 · 1433 ← ↩ A10
│     │  └─ tap 4860 · 249 ← see A5
│     └─ tap 7318 · 971 ← A12 · 6347 · sum
│        ├─ tap 4862 · 1 ← A9 · 4861 · sum
│        │  ├─ tap 7318 · 971 ← ↩ A12
│        │  └─ tap 4861 · 1 ← see A6
│        └─ tap 6347 · 1226 ← A8 · 5121
│           └─ tap p[10] · 3 ← A11 · 4862 · sum
│              ├─ tap 6347 · 1226 ← ↩ A8
│              └─ tap 4862 · 1 ← see A9
├─ tap 15108 · 2 ← A25 · 15106 · sum
│  ├─ tap 12536 · 1501 ← A35 · 11035 · sum
│  │  ├─ tap 10687 · 1 ← A33 · 10686 · sum
│  │  │  ├─ tap 10481 · 2 ← A19 · 10479 · sum
│  │  │  │  ├─ tap p[20] · 2 ← A20 · 27443 · sum
│  │  │  │  │  ├─ tap 27444 · 1 ← ↩ A20
│  │  │  │  │  └─ input L
│  │  │  │  ├─ tap 22112 · 1 ← A18 · 22111 · sum
│  │  │  │  │  ├─ tap 22112 · 1 ← ↩ A18
│  │  │  │  │  └─ tap 22110 · 1 ← see A17
│  │  │  │  └─ tap 22110 · 1 ← A17 · 22109 · sum
│  │  │  │     ├─ tap 22110 · 1 ← ↩ A17
│  │  │  │     └─ tap 10381 · 1630 ← see A7
│  │  │  └─ tap 10686 · 205 ← A32 · 10481 · sum
│  │  │     ├─ tap 10686 · 205 ← ↩ A32
│  │  │     └─ tap 10481 · 2 ← see A19
│  │  └─ tap 11017 · 330 ← A34 · 10687 · sum
│  │     ├─ tap 11017 · 330 ← ↩ A34
│  │     └─ tap 10687 · 1 ← see A33
│  └─ tap 15106 · 1 ← A22 · 15105 · sum
│     ├─ tap 13071 · 535 ← A24 · 12536 · sum
│     │  ├─ tap 15106 · 1 ← ↩ A22
│     │  └─ tap 12536 · 1501 ← see A35
│     └─ tap p[26] · 2031 ← A21 · 13071 · sum
│        ├─ tap p[26] · 2031 ← ↩ A21
│        └─ tap 13071 · 535 ← see A24
├─ tap 4613 · 2 ← see A5
└─ tap 653 · 15 ← see A16
Output R
├─ tap 19738 · 305 ← A27 · 19433 · sum
│  ├─ tap 15354 · 248 ← see A25
│  └─ tap 19433 · 1508 ← A29 · 17925 · sum
│     ├─ tap 15355 · 1 ← A26 · 15354 · sum
│     │  ├─ tap 19433 · 1508 ← ↩ A29
│     │  └─ tap 15354 · 248 ← see A25
│     └─ tap 17925 · 859 ← A31 · 17066 · sum
│        ├─ tap 15356 · 1 ← A28 · 15355 · sum
│        │  ├─ tap 17925 · 859 ← ↩ A31
│        │  └─ tap 15355 · 1 ← see A26
│        └─ tap 17066 · 1449 ← A23 · 15617
│           └─ tap p[30] · 7 ← A30 · 15356 · sum
│              ├─ tap 17066 · 1449 ← ↩ A23
│              └─ tap 15356 · 1 ← see A28
├─ tap 4886 · 24 ← see A11
├─ tap 15381 · 25 ← see A30
└─ tap 11499 · 464 ← see A35
Branch A1 · 22118
├─ tap 22119 · 1 ← ↩ A1
└─ input L
Branch A37 · 22115
├─ tap 22116 · 1 ← ↩ A37
└─ tap 22114 · 1 ← A36 · 22113 · sum
   ├─ tap 22114 · 1 ← ↩ A36
   └─ tap 19740 · 307 ← see A27
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.
// Clock costs for an isolated fader movement from recall.
// Lower bound, poll, update, next poll, refresh and display.
static constexpr FaderBand fader1[]={
    {0,22494,14538,1925,2524,5092},
    {1,22494,14548,1925,2524,5092},
    {8,22494,14539,1925,2524,5092},
    {17,22494,14463,1925,2468,5092},
    {32,22529,14463,1925,2468,5092},
    {33,22529,14389,1925,2384,5092},
    {49,22529,14539,1925,2524,5092},
    {65,22529,14529,1925,2524,5092},
    {81,22529,14539,1925,2524,5127},
    {88,22564,14523,1925,2524,5127},
    {97,22564,14533,1925,2524,5127},
    {113,22564,14503,1925,2524,5127},
    {128,22599,14503,1925,2524,5127},
    {129,22599,14442,1925,2468,5127},
    {132,1925,3466,1925,2468,5127},
    {133,1957,3466,1957,2468,5127},
    {134,1979,3466,1979,2468,5127},
    {135,8522,6603,1979,2468,5127},
};
static constexpr FaderBand fader2[]={
    {0,8468,6603,1925,2468,5127},
    {95,1925,3466,1925,2468,5127},
    {96,1957,3466,1957,2468,5127},
    {97,1979,3466,1979,2468,5127},
    {98,22629,15159,1979,2468,5127},
    {110,22629,15131,1979,2440,5127},
    {126,22629,15075,1979,2384,5162},
    {130,22664,15075,1979,2384,5162},
    {138,22664,15091,1979,2384,5162},
    {142,22664,15231,1979,2524,5162},
    {154,22699,15231,1979,2524,5162},
    {170,22734,15231,1979,2524,5162},
    {174,22734,15259,1979,2552,5197},
    {186,22769,15259,1979,2552,5197},
    {190,22769,15231,1979,2524,5197},
    {194,22804,15231,1979,2524,5197},
    {202,22839,15231,1979,2524,5197},
    {206,22839,15175,1979,2468,5232},
    {210,23176,15175,1979,2468,5232},
    {222,23176,15203,1979,2496,5232},
    {234,23211,15203,1979,2496,5232},
    {238,23211,15175,1979,2468,5267},
    {242,23242,15175,1979,2468,5267},
    {250,23387,15175,1979,2468,5267},
    {254,23387,15203,1979,2496,5302},
};
// Primary fader after pickup, indexed by the current latched code.
static constexpr TravelBand travel[]={
    {0,22382,14538,2524,5092},
    {1,22382,14548,2524,5092},
    {8,22382,14539,2524,5092},
    {17,22382,14463,2468,5092},
    {32,22417,14463,2468,5092},
    {33,22417,14389,2384,5092},
    {49,22417,14539,2524,5092},
    {65,22417,14529,2524,5092},
    {81,22417,14539,2524,5127},
    {88,22452,14523,2524,5127},
    {97,22452,14533,2524,5127},
    {113,22452,14503,2524,5127},
    {128,22487,14503,2524,5127},
    {129,22487,14442,2468,5127},
    {145,22487,14414,2440,5127},
    {152,22522,14414,2440,5127},
    {161,22522,14358,2384,5162},
    {168,22557,14358,2384,5162},
    {177,22557,14498,2524,5162},
    {184,22592,14498,2524,5162},
    {192,22627,14498,2524,5162},
    {200,22662,14498,2524,5162},
    {208,22999,14498,2524,5162},
    {209,22999,14526,2552,5197},
    {225,22999,14498,2524,5197},
    {232,23034,14498,2524,5197},
    {240,23065,14498,2524,5197},
    {241,23065,14442,2468,5232},
    {248,23210,14442,2468,5232},
};
// Graph edge, latch position, signed gain sum, initial phase.
static constexpr GroupHead heads[]={
    {0,2,32,0},
    {10,17,32,0},
    {26,53,32,16},
    {30,60,32,16},
};
static constexpr GroupSpec group={
    103,3,5,2468,5127,heads,
    {{0,fader1,std::size(fader1)},{1,fader2,std::size(fader2)}},
    travel,std::size(travel),132,95
};
static constexpr Model movement={"224-05",nullptr,0,nullptr,0,nullptr,0,&group,std::size(heads),0,{}};

static constexpr Options options=[] {
    Options opts{};
    opts.fader={155,8846,6623};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={32,false, 5347,15509,{
    {16,tone224::Direct}, {17,tone224::Complement}, {42,tone224::Direct}, {43,tone224::Complement}
}};
static constexpr tone224::Route toneF4={208,true, 5322,15404,{
    {14,tone224::Direct}, {15,tone224::Complement}, {40,tone224::Direct}, {41,tone224::Complement}
}};
static constexpr tone224::Route toneF5={85,true, 5482,19665,{
    {22,tone224::F}, {23,tone224::G}, {24,tone224::G,-1}, {25,tone224::E}, {48,tone224::F}, {49,tone224::G}, {50,tone224::G,-1}, {51,tone224::E}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Normal, {}}, // Group224
    {dial(1,0,255,97,"F2"), Graph, Normal, {}}, // Group224
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-05",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-05","224X 05",224,33139,1,52,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<52>, {}, {
    {0, 4606}, {2, 4605}, {4, 16}, {5, 24}, {6, -16}, {7, 16},
    {8, 24}, {9, -16}, {10, 4865}, {12, 4866}, {18, 11}, {19, 5},
    {20, 27445}, {21, 16}, {26, 15102}, {28, 15103}, {30, 15363}, {32, 15364},
    {34, 16}, {35, 24}, {36, -16}, {37, 16}, {38, 24}, {39, -16},
    {44, 11}, {45, 5}, {46, 22120}, {47, 16},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
