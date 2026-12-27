#pragma once
// 224X · 224-40 · 224X 40
// Preset definition. Shared DSP code in algorithms/224X/vintage40.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage40(Dsp &,uint32_t,int,int);
namespace p224_40 {

static constexpr Patch dsp{kernel_224X_vintage40, "224X/vintage40", R"DSP(224X · 224X 40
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
Program 40. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 38, B = 0. Delays are in samples.
Output L
├─ tap 3072 · 80 ← A7 · 2992 · sum
│  ├─ tap 1789 · 251 ← A5 · 1538 · sum
│  │  ├─ tap 656 · 143 ← A38 · 513 · sum
│  │  │  ├─ tap 513 · 1 ← A16 · 512 · sum
│  │  │  │  ├─ tap 250 · 1 ← A14 · 249 · sum
│  │  │  │  │  ├─ tap p[14] · 2 ← see A1
│  │  │  │  │  └─ tap 249 · 159 ← see A13
│  │  │  │  └─ tap 512 · 262 ← A15 · 250 · sum
│  │  │  │     ├─ tap 512 · 262 ← ↩ A15
│  │  │  │     └─ tap 250 · 1 ← see A14
│  │  │  └─ tap 6640 · 1 ← A36 · 6639 · sum
│  │  │     ├─ tap 6640 · 1 ← ↩ A36
│  │  │     └─ tap 6635 · 7 ← A26 · 6628 · sum
│  │  │        ├─ tap 5373 · 251 ← see A24
│  │  │        └─ tap 6628 · 416 ← see A29
│  │  └─ tap 1538 · 1 ← A3 · 1537 · sum
│  │     ├─ tap 871 · 215 ← A4 · 656 · sum
│  │     │  ├─ tap 1538 · 1 ← ↩ A3
│  │     │  └─ tap 656 · 143 ← see A38
│  │     └─ tap p[0] · 663 ← A2 · 871 · sum
│  │        ├─ tap p[0] · 663 ← ↩ A2
│  │        └─ tap 871 · 215 ← see A4
│  └─ tap 2992 · 412 ← A10 · 2580 · sum
│     ├─ tap 1790 · 1 ← A6 · 1789 · sum
│     │  ├─ tap 2992 · 412 ← ↩ A10
│     │  └─ tap 1789 · 251 ← see A5
│     └─ tap 2580 · 255 ← A12 · 2325 · sum
│        ├─ tap 1791 · 1 ← A9 · 1790 · sum
│        │  ├─ tap 2580 · 255 ← ↩ A12
│        │  └─ tap 1790 · 1 ← see A6
│        └─ tap 2325 · 277 ← A8 · 2048
│           └─ tap p[10] · 2 ← A11 · 1791 · sum
│              ├─ tap 2325 · 277 ← ↩ A8
│              └─ tap 1791 · 1 ← see A9
├─ tap 5123 · 1 ← A24 · 5122 · sum
│  ├─ tap 4284 · 336 ← A19 · 3948 · sum
│  │  ├─ tap 3948 · 1 ← A35 · 3947 · sum
│  │  │  ├─ tap 3728 · 1 ← A33 · 3727 · sum
│  │  │  │  ├─ tap p[40] · 2 ← A20 · 19693 · sum
│  │  │  │  │  ├─ tap 19694 · 1 ← ↩ A20
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap 3727 · 137 ← A32 · 3590 · sum
│  │  │  │     ├─ tap 3727 · 137 ← ↩ A32
│  │  │  │     └─ tap p[40] · 2 ← see A20
│  │  │  └─ tap 3947 · 219 ← A34 · 3728 · sum
│  │  │     ├─ tap 3947 · 219 ← ↩ A34
│  │  │     └─ tap 3728 · 1 ← see A33
│  │  └─ tap 6644 · 1 ← A17 · 6643 · sum
│  │     ├─ tap 6644 · 1 ← ↩ A17
│  │     └─ tap 3172 · 180 ← see A7
│  └─ tap 5122 · 1 ← A22 · 5121 · sum
│     ├─ tap 4431 · 147 ← A23 · 4284 · sum
│     │  ├─ tap 5122 · 1 ← ↩ A22
│     │  └─ tap 4284 · 336 ← see A19
│     └─ tap p[26] · 687 ← A21 · 4431 · sum
│        ├─ tap p[26] · 687 ← ↩ A21
│        └─ tap 4431 · 147 ← see A23
├─ tap 1539 · 1 ← see A5
└─ tap 591 · 78 ← see A38
Output R
├─ tap 6630 · 2 ← see A26
├─ tap 1788 · 250 ← see A5
├─ tap 5372 · 250 ← see A24
└─ tap 4038 · 90 ← see A19
Branch A1 · 6650
├─ tap 6651 · 1 ← ↩ A1
└─ input L
Branch A13 · 90
├─ tap 249 · 159 ← ↩ A13
└─ tap p[14] · 2 ← see A1
Branch A29 · 6212
├─ tap 5374 · 1 ← A25 · 5373 · sum
│  ├─ tap 6628 · 416 ← ↩ A29
│  └─ tap 5373 · 251 ← see A24
└─ tap 6212 · 237 ← A31 · 5975 · sum
   ├─ tap 5375 · 1 ← A28 · 5374 · sum
   │  ├─ tap 6212 · 237 ← ↩ A31
   │  └─ tap 5374 · 1 ← see A25
   └─ tap 5975 · 344 ← A27 · 5631
      └─ tap p[36] · 2 ← A30 · 5375 · sum
         ├─ tap 5975 · 344 ← ↩ A27
         └─ tap 5375 · 1 ← see A28
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.
// Clock costs for an isolated fader movement from recall.
// Lower bound, poll, update, next poll, refresh and display.
static constexpr FaderBand fader1[]={
    {0,23307,15586,1925,2524,5471},
    {8,23307,15577,1925,2524,5471},
    {16,23307,15531,1925,2468,5476},
    {32,23307,15437,1925,2384,5476},
    {48,23302,15577,1925,2524,5476},
    {56,23307,15577,1925,2524,5476},
    {64,23307,15597,1925,2524,5476},
    {80,23307,15577,1925,2524,5476},
    {96,23221,14414,1925,2524,5471},
    {97,9164,6603,1925,2524,5471},
    {132,1925,3466,1925,2524,5471},
    {133,1957,3466,1957,2524,5471},
    {134,1979,3466,1979,2524,5471},
    {135,9225,6603,1979,2524,5471},
};
static constexpr FaderBand fader2[]={
    {0,9206,6603,1925,2524,5471},
    {95,1925,3466,1925,2524,5471},
    {96,1957,3466,1957,2524,5471},
    {97,1979,3466,1979,2524,5471},
    {98,23301,14414,1979,2524,5471},
    {99,23367,16288,1979,2524,5471},
    {106,23372,16304,1979,2524,5471},
    {114,23372,16304,1979,2524,5476},
    {122,23367,16304,1979,2524,5476},
    {130,23407,16258,1979,2468,5476},
    {138,23402,16258,1979,2468,5476},
    {146,23402,16240,1979,2440,5471},
    {154,23407,16240,1979,2440,5471},
    {162,23402,16154,1979,2384,5511},
    {178,23407,16294,1979,2524,5506},
    {186,23437,16294,1979,2524,5506},
    {194,23442,16314,1979,2524,5506},
    {210,23477,16342,1979,2552,5511},
    {218,23472,16342,1979,2552,5511},
    {226,23547,16309,1979,2524,5506},
    {234,23612,16309,1979,2524,5506},
    {242,24006,16253,1979,2468,5506},
    {250,24041,16253,1979,2468,5506},
};
// Primary fader after pickup, indexed by the current latched code.
static constexpr TravelBand travel[]={
    {0,23195,15586,2524,5471},
    {8,23195,15577,2524,5471},
    {16,23195,15531,2468,5476},
    {32,23195,15437,2384,5476},
    {48,23190,15577,2524,5476},
    {56,23195,15577,2524,5476},
    {64,23195,15597,2524,5476},
    {80,23195,15577,2524,5476},
    {96,23190,15571,2524,5471},
    {104,23195,15571,2524,5471},
    {112,23195,15571,2524,5476},
    {120,23190,15571,2524,5476},
    {128,23230,15525,2468,5476},
    {136,23225,15525,2468,5476},
    {144,23225,15507,2440,5471},
    {152,23230,15507,2440,5471},
    {160,23225,15421,2384,5511},
    {176,23230,15561,2524,5506},
    {184,23260,15561,2524,5506},
    {192,23265,15581,2524,5506},
    {208,23300,15609,2552,5511},
    {216,23295,15609,2552,5511},
    {224,23370,15576,2524,5506},
    {232,23435,15576,2524,5506},
    {240,23829,15520,2468,5506},
    {248,23864,15520,2468,5506},
};
// Graph edge, latch position, signed gain sum, initial phase.
static constexpr GroupHead heads[]={
    {0,2,32,0},
    {10,17,32,0},
    {26,53,32,16},
    {36,68,32,16},
};
static constexpr GroupSpec group={
    104,2,7,2524,5471,heads,
    {{0,fader1,std::size(fader1)},{1,fader2,std::size(fader2)}},
    travel,std::size(travel),96,96
};
static constexpr Model movement={"224-40",nullptr,0,nullptr,0,nullptr,0,&group,std::size(heads),0,{}};

static constexpr Options options=[] {
    Options opts{};
    opts.fader={171,9638,7752};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={43,true, 5764,15437,{
    {18,tone224::Direct}, {19,tone224::Complement}, {44,tone224::Direct}, {45,tone224::Complement}
}};
static constexpr tone224::Route toneF4={224,true, 5741,15410,{
    {16,tone224::Direct}, {17,tone224::Complement}, {42,tone224::Direct}, {43,tone224::Complement}
}};
static constexpr tone224::Route toneF5={87,true, 5876,19649,{
    {22,tone224::F}, {23,tone224::G}, {24,tone224::K}, {25,tone224::E}, {48,tone224::F}, {49,tone224::G}, {50,tone224::K}, {51,tone224::E}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Normal, {}}, // Group224
    {dial(1,0,255,97,"F2"), Graph, Normal, {}}, // Group224
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-40",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-40","224X 40",224,33139,1,52,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<52>, {}, {
    {0, 1534}, {2, 1535}, {4, 9}, {5, 30}, {6, -9}, {7, 9},
    {8, 30}, {9, -9}, {10, 1793}, {12, 1794}, {14, 6652}, {15, 32},
    {20, 12}, {21, 0}, {26, 5118}, {28, 5119}, {30, 6}, {31, 31},
    {32, -6}, {33, 6}, {34, 31}, {35, -6}, {36, 5377}, {38, 5378},
    {40, 19695}, {41, 32}, {46, 12}, {47, 0},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
