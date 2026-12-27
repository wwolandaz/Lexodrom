#pragma once
// 224X · 224-01 · 224X 01
// Preset definition. Shared DSP code in algorithms/224X/vintage01.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage01(Dsp &,uint32_t,int,int);
namespace p224_01 {

static constexpr Patch dsp{kernel_224X_vintage01, "224X/vintage01", R"DSP(224X · 224X 01
33139 Hz · 1 input · 4 outputs · 44 coefficients and addresses
Mono → delay network → L/R and Aux L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 3, update 2468, display 4554. Codes BASS 132, MID 95.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · Bass
   1       0 … 255       97   F2                      Graph · MidFader
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 01. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 34, B = 0. Delays are in samples.
Output L
├─ tap 9215 · 546 ← A7 · 8669 · sum
│  ├─ tap 4778 · 345 ← A5 · 4433 · sum
│  │  ├─ tap 1707 · 1069 ← A15 · 638 · sum
│  │  │  ├─ tap 246 · 2 ← A13 · 244 · sum
│  │  │  │  ├─ tap 5 · 3 ← A34 · 2 · sum
│  │  │  │  │  ├─ tap p[36] · 1 ← see A1
│  │  │  │  │  ├─ tap 19159 · 1 ← see A33
│  │  │  │  │  ├─ tap 19147 · 17 ← see A24
│  │  │  │  │  └─ tap 3 · 1 ← ↩ A34
│  │  │  │  └─ tap 244 · 239 ← A12 · 5 · sum
│  │  │  │     ├─ tap 244 · 239 ← ↩ A12
│  │  │  │     └─ tap 5 · 3 ← see A34
│  │  │  └─ tap 638 · 392 ← A14 · 246 · sum
│  │  │     ├─ tap 638 · 392 ← ↩ A14
│  │  │     └─ tap 246 · 2 ← see A13
│  │  └─ tap 4433 · 611 ← A3 · 3822 · sum
│  │     ├─ tap 1877 · 170 ← A4 · 1707 · sum
│  │     │  ├─ tap 4433 · 611 ← ↩ A3
│  │     │  └─ tap 1707 · 1069 ← see A15
│  │     └─ tap 3822 · 1945 ← A2 · 1877 · sum
│  │        ├─ tap 3822 · 1945 ← ↩ A2
│  │        └─ tap 1877 · 170 ← see A4
│  └─ tap 8669 · 1263 ← A9 · 7406 · sum
│     ├─ tap 4949 · 171 ← A6 · 4778 · sum
│     │  ├─ tap 8669 · 1263 ← ↩ A9
│     │  └─ tap 4778 · 345 ← see A5
│     └─ tap 7406 · 819 ← A11 · 6587 · sum
│        ├─ tap 5120 · 171 ← A8 · 4949 · sum
│        │  ├─ tap 7406 · 819 ← ↩ A11
│        │  └─ tap 4949 · 171 ← see A6
│        └─ tap p[6] · 1211 ← A10 · 5120 · sum
│           ├─ tap p[6] · 1211 ← ↩ A10
│           └─ tap 5120 · 171 ← see A8
├─ tap 14742 · 192 ← A22 · 14550 · sum
│  ├─ tap 11980 · 1166 ← A32 · 10814 · sum
│  │  ├─ tap 10485 · 2 ← A30 · 10483 · sum
│  │  │  ├─ tap 10278 · 5 ← A17 · 10273 · sum
│  │  │  │  ├─ tap p[14] · 2 ← A18 · 25966 · sum
│  │  │  │  │  ├─ tap 25967 · 1 ← ↩ A18
│  │  │  │  │  └─ input L
│  │  │  │  ├─ tap 19162 · 1 ← A16 · 19161 · sum
│  │  │  │  │  ├─ tap 19162 · 1 ← ↩ A16
│  │  │  │  │  └─ tap 10239 · 1570 ← see A7
│  │  │  │  ├─ tap 10239 · 1570 ← see A7
│  │  │  │  └─ tap 10274 · 1 ← ↩ A17
│  │  │  └─ tap 10483 · 205 ← A29 · 10278 · sum
│  │  │     ├─ tap 10483 · 205 ← ↩ A29
│  │  │     └─ tap 10278 · 5 ← see A17
│  │  └─ tap 10814 · 329 ← A31 · 10485 · sum
│  │     ├─ tap 10814 · 329 ← ↩ A31
│  │     └─ tap 10485 · 2 ← see A30
│  └─ tap 14550 · 366 ← A20 · 14184 · sum
│     ├─ tap 12150 · 170 ← A21 · 11980 · sum
│     │  ├─ tap 14550 · 366 ← ↩ A20
│     │  └─ tap 11980 · 1166 ← see A32
│     └─ tap 14184 · 2034 ← A19 · 12150 · sum
│        ├─ tap 14184 · 2034 ← ↩ A19
│        └─ tap 12150 · 170 ← see A21
├─ tap 4471 · 38 ← see A5
└─ tap 653 · 15 ← see A15
Output R
├─ tap 8703 · 34 ← see A7
└─ tap 14574 · 24 ← see A22
Output Aux L
└─ tap 4710 · 277 ← see A5
Output Aux R
├─ tap 19138 · 8 ← A24 · 19130 · sum
│  ├─ tap 15051 · 501 ← see A22
│  └─ tap 19130 · 1338 ← A26 · 17792 · sum
│     ├─ tap 15222 · 171 ← A23 · 15051 · sum
│     │  ├─ tap 19130 · 1338 ← ↩ A26
│     │  └─ tap 15051 · 501 ← see A22
│     └─ tap 17792 · 689 ← A28 · 17103 · sum
│        ├─ tap 15393 · 171 ← A25 · 15222 · sum
│        │  ├─ tap 17792 · 689 ← ↩ A28
│        │  └─ tap 15222 · 171 ← see A23
│        └─ tap p[28] · 1454 ← A27 · 15393 · sum
│           ├─ tap p[28] · 1454 ← ↩ A27
│           └─ tap 15393 · 171 ← see A25
├─ tap 4746 · 313 ← see A5
├─ tap 15017 · 467 ← see A22
└─ tap 11143 · 329 ← see A32
Branch A1 · 19164
├─ tap 19165 · 1 ← ↩ A1
└─ input L
Branch A33 · 19158
├─ tap 19159 · 1 ← ↩ A33
└─ tap 19147 · 17 ← see A24
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-01",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr BassStep bass[]={
{0,19773,13075,3373,{10152,10878,11604,12330}},
{1,19773,13085,3373,{10162,10888,11614,12340}},
{8,19773,13076,3364,{10153,10879,11605,12331}},
{17,19773,13000,3364,{10077,10803,11529,12255}},
{32,19808,13000,3364,{10077,10803,11529,12255}},
{33,19808,12926,3364,{10003,10729,11455,12181}},
{49,19808,13076,3364,{10153,10879,11605,12331}},
{65,19808,13066,3364,{10143,10869,11595,12321}},
{81,19808,13076,3364,{10153,10879,11605,12331}},
{88,19843,13060,3348,{10137,10863,11589,12315}},
{97,19843,13070,3348,{10147,10873,11599,12325}},
{113,19843,13040,3348,{10117,10843,11569,12295}},
{128,19878,13040,3348,{10117,10843,11569,12295}},
{129,19878,12979,3348,{10056,10782,11508,12234}},
{145,19878,12951,3348,{10028,10754,11480,12206}},
{152,19913,12951,3348,{10028,10754,11480,12206}},
{161,19913,12895,3348,{9972,10698,11424,12150}},
{168,19948,12895,3348,{9972,10698,11424,12150}},
{177,19948,13035,3348,{10112,10838,11564,12290}},
{184,19983,13035,3348,{10112,10838,11564,12290}},
{192,20018,13035,3348,{10112,10838,11564,12290}},
{200,20053,13035,3348,{10112,10838,11564,12290}},
{208,20390,13035,3348,{10112,10838,11564,12290}},
{209,20390,13063,3348,{10140,10866,11592,12318}},
{225,20390,13035,3348,{10112,10838,11564,12290}},
{232,20425,13035,3348,{10112,10838,11564,12290}},
{240,20456,13035,3348,{10112,10838,11564,12290}},
{241,20456,12979,3348,{10056,10782,11508,12234}},
{248,20601,12979,3348,{10056,10782,11508,12234}}
};

// F2 pickup threshold, scan, coefficient update and display costs.
static constexpr MidBand midRates[]={
{98,20020,13696,0},
{110,20020,13668,0},
{126,20020,13612,35},
{130,20055,13612,35},
{138,20055,13628,35},
{142,20055,13768,35},
{154,20090,13768,35},
{170,20125,13768,35},
{174,20125,13796,70},
{186,20160,13796,70},
{190,20160,13768,70},
{194,20195,13768,70},
{202,20230,13768,70},
{206,20230,13712,105},
{210,20567,13712,105},
{222,20567,13740,105},
{234,20602,13740,105},
{238,20602,13712,140},
{242,20633,13712,140},
{250,20778,13712,140},
{254,20778,13740,175},
};
static constexpr VintageProfile pickup={"224-01",103,3,3,2468,4554,132,95,{5852,5140,9268,8685},14,{{13,351},{35,819},{0,63},{1,72},{2,81},{3,99},{4,108},{5,117},{22,522},{23,531},{24,540},{25,558},{26,567},{27,576}},2,{{6,162},{7,162},{8,171},{9,171},{28,621},{29,621},{30,630},{31,630}},{0,1},bass,29,midRates,std::size(midRates),
    {MidRoute::Direct,{{12,342,-1},{34,810,1}}},
    {16,16,16,16}};  // Diffusion limits for the four all-pass sections.

static constexpr Options options=[] {
    Options opts{};
    opts.fader={195,7700,6623};
    opts.mirror=true;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={32,false, 4774,15509,{
    {10,tone224::Direct,-1}, {11,tone224::Complement}, {32,tone224::Direct}, {33,tone224::Complement}
}};
static constexpr tone224::Route toneF4={182,false, 4831,15434,{
    {16,tone224::Complement}, {17,tone224::Direct}, {38,tone224::Complement}, {39,tone224::Direct}
}};
static constexpr tone224::Route toneF5={85,true, 4909,19665,{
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

static constexpr PanelSpec panel={"224-01",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-01","224X 01",224,33139,1,44,4},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<44>, {}, {
    {6, 6331}, {8, 6332}, {14, 25968}, {15, 16}, {28, 16847}, {30, 16848},
    {36, 19165}, {37, 16},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
