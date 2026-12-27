#pragma once
// 224X · 224-04 · 224X 04
// Preset definition. Shared DSP code in algorithms/224X/vintage04.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage04(Dsp &,uint32_t,int,int);
namespace p224_04 {

static constexpr Patch dsp{kernel_224X_vintage04, "224X/vintage04", R"DSP(224X · 224X 04
33139 Hz · 1 input · 4 outputs · 44 coefficients and addresses
Mono → delay network → L/R and Aux L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 4, update 2440, display 5117. Codes BASS 120, MID 120.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · Bass
   1       0 … 255       97   F2                      Graph · MidFader
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 04. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap 5058 · 447 ← A7 · 4611 · sum
│  ├─ tap 2665 · 277 ← A5 · 2388 · sum
│  │  ├─ tap 1024 · 385 ← A36 · 639 · sum
│  │  │  ├─ tap 639 · 1 ← A15 · 638 · sum
│  │  │  │  ├─ tap 245 · 1 ← A13 · 244 · sum
│  │  │  │  │  ├─ tap p[10] · 2 ← see A1
│  │  │  │  │  └─ tap 244 · 239 ← see A12
│  │  │  │  └─ tap 638 · 393 ← A14 · 245 · sum
│  │  │  │     ├─ tap 638 · 393 ← ↩ A14
│  │  │  │     └─ tap 245 · 1 ← see A13
│  │  │  └─ tap 9890 · 1 ← A34 · 9889 · sum
│  │  │     ├─ tap 9890 · 1 ← ↩ A34
│  │  │     └─ tap 9866 · 6 ← A25 · 9860 · sum
│  │  │        ├─ tap 7820 · 611 ← see A23
│  │  │        └─ tap 9860 · 722 ← see A27
│  │  └─ tap 2388 · 305 ← A3 · 2083 · sum
│  │     ├─ tap 1110 · 86 ← A4 · 1024 · sum
│  │     │  ├─ tap 2388 · 305 ← ↩ A3
│  │     │  └─ tap 1024 · 385 ← see A36
│  │     └─ tap 2083 · 973 ← A2 · 1110 · sum
│  │        ├─ tap 2083 · 973 ← ↩ A2
│  │        └─ tap 1110 · 86 ← see A4
│  └─ tap 4611 · 681 ← A9 · 3930 · sum
│     ├─ tap 2731 · 66 ← A6 · 2665 · sum
│     │  ├─ tap 4611 · 681 ← ↩ A9
│     │  └─ tap 2665 · 277 ← see A5
│     └─ tap 3930 · 379 ← A11 · 3551 · sum
│        ├─ tap 2817 · 86 ← A8 · 2731 · sum
│        │  ├─ tap 3930 · 379 ← ↩ A11
│        │  └─ tap 2731 · 66 ← see A6
│        └─ tap p[6] · 606 ← A10 · 2817 · sum
│           ├─ tap p[6] · 606 ← ↩ A10
│           └─ tap 2817 · 86 ← see A8
├─ tap 7545 · 336 ← A23 · 7209 · sum
│  ├─ tap 5923 · 227 ← A18 · 5696 · sum
│  │  ├─ tap 5696 · 1 ← A33 · 5695 · sum
│  │  │  ├─ tap 5366 · 1 ← A31 · 5365 · sum
│  │  │  │  ├─ tap p[32] · 2 ← A19 · 21332 · sum
│  │  │  │  │  ├─ tap 21333 · 1 ← ↩ A19
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap 5365 · 205 ← A30 · 5160 · sum
│  │  │  │     ├─ tap 5365 · 205 ← ↩ A30
│  │  │  │     └─ tap p[32] · 2 ← see A19
│  │  │  └─ tap 5695 · 329 ← A32 · 5366 · sum
│  │  │     ├─ tap 5695 · 329 ← ↩ A32
│  │  │     └─ tap 5366 · 1 ← see A31
│  │  └─ tap 9884 · 1 ← A16 · 9883 · sum
│  │     ├─ tap 9884 · 1 ← ↩ A16
│  │     └─ tap 5121 · 510 ← see A7
│  └─ tap 7209 · 183 ← A21 · 7026 · sum
│     ├─ tap 6009 · 86 ← A22 · 5923 · sum
│     │  ├─ tap 7209 · 183 ← ↩ A21
│     │  └─ tap 5923 · 227 ← see A18
│     └─ tap 7026 · 1017 ← A20 · 6009 · sum
│        ├─ tap 7026 · 1017 ← ↩ A20
│        └─ tap 6009 · 86 ← see A22
├─ tap 2390 · 2 ← see A5
└─ tap 776 · 137 ← see A36
Output R
├─ tap 2530 · 142 ← see A5
└─ tap 670 · 31 ← see A36
Output Aux L
├─ tap 7210 · 1 ← see A23
└─ tap 5744 · 48 ← see A18
Output Aux R
├─ tap 9863 · 3 ← see A25
├─ tap 2663 · 275 ← see A5
├─ tap 7818 · 609 ← see A23
└─ tap 5741 · 45 ← see A18
Branch A1 · 9896
├─ tap 9897 · 1 ← ↩ A1
└─ input L
Branch A12 · 5
├─ tap 244 · 239 ← ↩ A12
└─ tap p[10] · 2 ← see A1
Branch A27 · 9138
├─ tap 7852 · 32 ← A24 · 7820 · sum
│  ├─ tap 9860 · 722 ← ↩ A27
│  └─ tap 7820 · 611 ← see A23
└─ tap 9138 · 345 ← A29 · 8793 · sum
   ├─ tap 7938 · 86 ← A26 · 7852 · sum
   │  ├─ tap 9138 · 345 ← ↩ A29
   │  └─ tap 7852 · 32 ← see A24
   └─ tap p[28] · 727 ← A28 · 7938 · sum
      ├─ tap p[28] · 727 ← ↩ A28
      └─ tap 7938 · 86 ← see A26
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-04",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr BassStep bass[]={
{0,20969,13009,3373,{10086,10812,11538,12264}},
{8,20969,12926,3364,{10003,10729,11455,12181}},
{24,20974,13076,3364,{10153,10879,11605,12331}},
{40,20969,13066,3364,{10143,10869,11595,12321}},
{48,20974,13066,3364,{10143,10869,11595,12321}},
{56,20969,13076,3364,{10153,10879,11605,12331}},
{64,20974,13076,3364,{10153,10879,11605,12331}},
{72,20974,13071,3364,{10148,10874,11600,12326}},
{80,20969,13071,3364,{10148,10874,11600,12326}},
{88,21004,13071,3364,{10148,10874,11600,12326}},
{104,21004,13015,3364,{10092,10818,11544,12270}},
{120,21004,12971,3348,{10048,10774,11500,12226}},
{136,21004,12915,3348,{9992,10718,11444,12170}},
{152,21039,13055,3348,{10132,10858,11584,12310}},
{176,21044,13055,3348,{10132,10858,11584,12310}},
{184,21079,13083,3348,{10160,10886,11612,12338}},
{200,21114,13055,3348,{10132,10858,11584,12310}},
{208,21144,13055,3348,{10132,10858,11584,12310}},
{216,21179,12999,3348,{10076,10802,11528,12254}},
{224,21249,12999,3348,{10076,10802,11528,12254}},
{232,21586,13027,3348,{10104,10830,11556,12282}},
{240,21603,13027,3348,{10104,10830,11556,12282}},
{248,21652,12999,3348,{10076,10802,11528,12254}}
};

// F2 pickup threshold, scan, coefficient update and display costs.
static constexpr MidBand midRates[]={
{122,21115,11814,0},
{123,21181,13688,0},
{130,21181,13704,0},
{138,21181,13648,0},
{154,21216,13788,0},
{178,21221,13788,0},
{186,21256,13816,35},
{202,21291,13788,35},
{210,21321,13788,35},
{218,21356,13732,35},
{226,21426,13732,35},
{234,21763,13760,40},
{242,21780,13760,40},
{250,21829,13732,75},
};
static constexpr VintageProfile pickup={"224-04",103,4,4,2440,5117,120,120,{6978,5140,9288,8677},14,{{17,369},{39,837},{0,63},{1,72},{2,81},{3,99},{4,108},{5,117},{22,522},{23,531},{24,540},{25,558},{26,567},{27,576}},2,{{6,162},{7,162},{8,171},{9,171},{28,621},{29,621},{30,630},{31,630}},{0,1},bass,23,midRates,std::size(midRates),
    {MidRoute::Direct,{{16,360,1},{38,828,1}}},
    {14,14,14,14}};  // Diffusion limits for the four all-pass sections.

static constexpr Options options=[] {
    Options opts{};
    opts.fader={171,8935,6615};
    opts.fast=true;
    opts.mirror=true;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={43,true, 5395,15437,{
    {14,tone224::Direct}, {15,tone224::Complement}, {36,tone224::Direct}, {37,tone224::Complement}
}};
static constexpr tone224::Route toneF4={198,true, 5522,15236,{
    {12,tone224::Direct}, {13,tone224::Complement}, {34,tone224::Direct}, {35,tone224::Complement}
}};
static constexpr tone224::Route toneF5={87,true, 5507,19633,{
    {18,tone224::F}, {19,tone224::G}, {20,tone224::G,-1}, {21,tone224::E}, {40,tone224::F}, {41,tone224::G}, {42,tone224::G}, {43,tone224::E}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Bass, {}},
    {dial(1,0,255,97,"F2"), Graph, MidFader, {}},
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-04",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-04","224X 04",224,33139,1,44,4},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<44>, {}, {
    {6, 3423}, {8, 3424}, {10, 9898}, {11, 32}, {28, 8665}, {30, 8666},
    {32, 21334}, {33, 32},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
