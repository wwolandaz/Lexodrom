#pragma once
// 224X · 224-20 · 224X 20
// Preset definition. Shared DSP code in algorithms/224X/vintage20.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage20(Dsp &,uint32_t,int,int);
namespace p224_20 {

static constexpr Patch dsp{kernel_224X_vintage20, "224X/vintage20", R"DSP(224X · 224X 20
33139 Hz · 1 input · 4 outputs · 44 coefficients and addresses
Mono → delay network → L/R and Aux L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 5, update 2468, display 5289. Codes BASS 132, MID 95.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · Bass
   1       0 … 255       97   F2                      Graph · MidFader
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 20. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap 9215 · 550 ← A7 · 8665 · sum
│  ├─ tap 4776 · 346 ← A5 · 4430 · sum
│  │  ├─ tap 1703 · 1063 ← A15 · 640 · sum
│  │  │  ├─ tap 245 · 4 ← A13 · 241 · sum
│  │  │  │  ├─ tap 4 · 2 ← A36 · 2 · sum
│  │  │  │  │  ├─ tap 19153 · 1 ← see A35
│  │  │  │  │  ├─ tap p[37] · 2 ← see A1
│  │  │  │  │  └─ tap 19156 · 1 ← see A34
│  │  │  │  └─ tap 241 · 237 ← A12 · 4 · sum
│  │  │  │     ├─ tap 241 · 237 ← ↩ A12
│  │  │  │     └─ tap 4 · 2 ← see A36
│  │  │  └─ tap 635 · 390 ← A14 · 245 · sum
│  │  │     ├─ tap 635 · 390 ← ↩ A14
│  │  │     └─ tap 245 · 4 ← see A13
│  │  └─ tap 4430 · 609 ← A3 · 3821 · sum
│  │     ├─ tap 1875 · 172 ← A4 · 1703 · sum
│  │     │  ├─ tap 4430 · 609 ← ↩ A3
│  │     │  └─ tap 1703 · 1063 ← see A15
│  │     └─ tap 3821 · 1946 ← A2 · 1875 · sum
│  │        ├─ tap 3821 · 1946 ← ↩ A2
│  │        └─ tap 1875 · 172 ← see A4
│  └─ tap 8665 · 1322 ← A9 · 7343 · sum
│     ├─ tap 4945 · 169 ← A6 · 4776 · sum
│     │  ├─ tap 8665 · 1322 ← ↩ A9
│     │  └─ tap 4776 · 346 ← see A5
│     └─ tap 7343 · 760 ← A11 · 6583 · sum
│        ├─ tap 5115 · 170 ← A8 · 4945 · sum
│        │  ├─ tap 7343 · 760 ← ↩ A11
│        │  └─ tap 4945 · 169 ← see A6
│        └─ tap p[6] · 1248 ← A10 · 5115 · sum
│           ├─ tap p[6] · 1248 ← ↩ A10
│           └─ tap 5115 · 170 ← see A8
├─ tap 14742 · 196 ← A23 · 14546 · sum
│  ├─ tap 11974 · 1151 ← A33 · 10823 · sum
│  │  ├─ tap 10483 · 7 ← A31 · 10476 · sum
│  │  │  ├─ tap 10273 · 3 ← A18 · 10270 · sum
│  │  │  │  ├─ tap 19150 · 1 ← A17 · 19149 · sum
│  │  │  │  │  ├─ tap 19150 · 1 ← ↩ A17
│  │  │  │  │  └─ tap 19146 · 1 ← see A16
│  │  │  │  ├─ tap p[15] · 2 ← A19 · 19158 · sum
│  │  │  │  │  ├─ tap 19159 · 1 ← ↩ A19
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap 19146 · 1 ← A16 · 19145 · sum
│  │  │  │     ├─ tap 19146 · 1 ← ↩ A16
│  │  │  │     └─ tap 10235 · 1570 ← see A7
│  │  │  └─ tap 10476 · 203 ← A30 · 10273 · sum
│  │  │     ├─ tap 10476 · 203 ← ↩ A30
│  │  │     └─ tap 10273 · 3 ← see A18
│  │  └─ tap 10811 · 328 ← A32 · 10483 · sum
│  │     ├─ tap 10811 · 328 ← ↩ A32
│  │     └─ tap 10483 · 7 ← see A31
│  └─ tap 14546 · 364 ← A21 · 14182 · sum
│     ├─ tap 12146 · 172 ← A22 · 11974 · sum
│     │  ├─ tap 14546 · 364 ← ↩ A21
│     │  └─ tap 11974 · 1151 ← see A33
│     └─ tap 14182 · 2036 ← A20 · 12146 · sum
│        ├─ tap 14182 · 2036 ← ↩ A20
│        └─ tap 12146 · 172 ← see A22
├─ tap 4471 · 41 ← see A5
└─ tap 665 · 25 ← see A15
Output R
├─ tap 8698 · 33 ← see A7
└─ tap 14570 · 24 ← see A23
Output Aux L
├─ tap 19139 · 14 ← A25 · 19125 · sum
│  ├─ tap 15048 · 502 ← see A23
│  └─ tap 19125 · 1337 ← A27 · 17788 · sum
│     ├─ tap 15219 · 171 ← A24 · 15048 · sum
│     │  ├─ tap 19125 · 1337 ← ↩ A27
│     │  └─ tap 15048 · 502 ← see A23
│     └─ tap 17788 · 690 ← A29 · 17098 · sum
│        ├─ tap 15388 · 169 ← A26 · 15219 · sum
│        │  ├─ tap 17788 · 690 ← ↩ A29
│        │  └─ tap 15219 · 171 ← see A24
│        └─ tap p[28] · 1490 ← A28 · 15388 · sum
│           ├─ tap p[28] · 1490 ← ↩ A28
│           └─ tap 15388 · 169 ← see A26
└─ tap 4707 · 277 ← see A5
Output Aux R
├─ tap 19138 · 13 ← see A25
├─ tap 4744 · 314 ← see A5
├─ tap 15017 · 471 ← see A23
└─ tap 10912 · 89 ← see A33
Branch A35 · 19152
├─ tap 19153 · 1 ← ↩ A35
└─ tap 19156 · 1 ← A34 · 19155 · sum
   ├─ tap 19156 · 1 ← ↩ A34
   └─ tap 19142 · 17 ← see A25
Branch A1 · 25963
├─ tap 25964 · 1 ← ↩ A1
└─ input L
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-20",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr BassStep bass[]={
{0,21243,13075,3373,{10152,10878,11604,12330}},
{1,21243,13085,3373,{10162,10888,11614,12340}},
{8,21243,13076,3364,{10153,10879,11605,12331}},
{17,21243,13000,3364,{10077,10803,11529,12255}},
{32,21278,13000,3364,{10077,10803,11529,12255}},
{33,21278,12926,3364,{10003,10729,11455,12181}},
{49,21278,13076,3364,{10153,10879,11605,12331}},
{65,21278,13066,3364,{10143,10869,11595,12321}},
{81,21278,13076,3364,{10153,10879,11605,12331}},
{88,21313,13060,3348,{10137,10863,11589,12315}},
{97,21313,13070,3348,{10147,10873,11599,12325}},
{113,21313,13040,3348,{10117,10843,11569,12295}},
{128,21348,13040,3348,{10117,10843,11569,12295}},
{129,21348,12979,3348,{10056,10782,11508,12234}},
{145,21348,12951,3348,{10028,10754,11480,12206}},
{152,21383,12951,3348,{10028,10754,11480,12206}},
{161,21383,12895,3348,{9972,10698,11424,12150}},
{168,21418,12895,3348,{9972,10698,11424,12150}},
{177,21418,13035,3348,{10112,10838,11564,12290}},
{184,21453,13035,3348,{10112,10838,11564,12290}},
{192,21488,13035,3348,{10112,10838,11564,12290}},
{200,21523,13035,3348,{10112,10838,11564,12290}},
{208,21860,13035,3348,{10112,10838,11564,12290}},
{209,21860,13063,3348,{10140,10866,11592,12318}},
{225,21860,13035,3348,{10112,10838,11564,12290}},
{232,21895,13035,3348,{10112,10838,11564,12290}},
{240,21926,13035,3348,{10112,10838,11564,12290}},
{241,21926,12979,3348,{10056,10782,11508,12234}},
{248,22071,12979,3348,{10056,10782,11508,12234}}
};

// F2 pickup threshold, scan, coefficient update and display costs.
static constexpr MidBand midRates[]={
{98,21490,13696,0},
{110,21490,13668,0},
{126,21490,13612,35},
{130,21525,13612,35},
{138,21525,13628,35},
{142,21525,13768,35},
{154,21560,13768,35},
{170,21595,13768,35},
{174,21595,13796,70},
{186,21630,13796,70},
{190,21630,13768,70},
{194,21665,13768,70},
{202,21700,13768,70},
{206,21700,13712,105},
{210,22037,13712,105},
{222,22037,13740,105},
{234,22072,13740,105},
{238,22072,13712,140},
{242,22103,13712,140},
{250,22248,13712,140},
{254,22248,13740,175},
};
static constexpr VintageProfile pickup={"224-20",103,3,5,2468,5289,132,95,{7322,5140,9268,8685},14,{{17,378},{39,846},{0,63},{1,72},{2,81},{3,99},{4,108},{5,117},{22,522},{23,531},{24,540},{25,558},{26,567},{27,576}},2,{{6,162},{7,162},{8,171},{9,171},{28,621},{29,621},{30,630},{31,630}},{0,1},bass,29,midRates,std::size(midRates),
    {MidRoute::Direct,{{14,360,1},{36,828,1}}},
    {16,16,16,16}};  // Diffusion limits for the four all-pass sections.

static constexpr Options options=[] {
    Options opts{};
    opts.fader={195,9170,6623};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={32,false, 5509,15509,{
    {12,tone224::Direct}, {13,tone224::Complement}, {34,tone224::Direct}, {35,tone224::Complement}
}};
static constexpr tone224::Route toneF4={182,false, 5566,15434,{
    {10,tone224::Direct,-1}, {11,tone224::Complement}, {32,tone224::Direct}, {33,tone224::Complement}
}};
static constexpr tone224::Route toneF5={85,true, 5644,19665,{
    {18,tone224::F}, {19,tone224::G}, {20,tone224::G,-1}, {21,tone224::E}, {40,tone224::F}, {41,tone224::G}, {42,tone224::G,-1}, {43,tone224::E}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Bass, {}},
    {dial(1,0,255,97,"F2"), Graph, MidFader, {}},
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-20",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-20","224X 20",224,33139,1,44,4},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<44>, {}, {
    {6, 6363}, {8, 6365}, {15, 19160}, {16, 16}, {28, 16878}, {30, 16880},
    {37, 25965}, {38, 16},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
