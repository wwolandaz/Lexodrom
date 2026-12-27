#pragma once
// 224X · 224-03 · 224X 03
// Preset definition. Shared DSP code in algorithms/224X/vintage03.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage03(Dsp &,uint32_t,int,int);
namespace p224_03 {

static constexpr Patch dsp{kernel_224X_vintage03, "224X/vintage03", R"DSP(224X · 224X 03
33139 Hz · 1 input · 2 outputs · 44 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 7, update 2440, display 5903. Codes BASS 120, MID 120.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · Bass
   1       0 … 255       97   F2                      Graph · MidFader
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 03. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap 6416 · 52 ← A13 · 6364 · sum
│  ├─ tap 3300 · 99 ← A17 · 3201 · sum
│  │  ├─ tap 444 · 1 ← A7 · 443 · sum
│  │  │  ├─ tap 148 · 1 ← A5 · 147 · sum
│  │  │  │  ├─ tap 37 · 1 ← A3 · 36 · sum
│  │  │  │  │  ├─ tap p[0] · 2 ← see A1
│  │  │  │  │  ├─ tap 36 · 35 ← see A2
│  │  │  │  │  └─ tap 37 · 1 ← ↩ A3
│  │  │  │  └─ tap 147 · 110 ← A4 · 37 · sum
│  │  │  │     ├─ tap 147 · 110 ← ↩ A4
│  │  │  │     ├─ tap p[0] · 2 ← see A1
│  │  │  │     ├─ tap 36 · 35 ← see A2
│  │  │  │     └─ tap 37 · 1 ← see A3
│  │  │  └─ tap 443 · 295 ← A6 · 148 · sum
│  │  │     ├─ tap 443 · 295 ← ↩ A6
│  │  │     └─ tap 148 · 1 ← see A5
│  │  └─ tap 3111 · 445 ← A9 · 2666 · sum
│  │     ├─ tap 2002 · 1 ← A16 · 2001 · sum
│  │     │  ├─ tap 444 · 1 ← see A7
│  │     │  └─ tap 12066 · 1 ← A14 · 12065 · sum
│  │     │     ├─ tap 12066 · 1 ← ↩ A14
│  │     │     └─ tap 12056 · 654 ← see A31
│  │     └─ tap 2666 · 664 ← A8 · 2002 · sum
│  │        ├─ tap 2666 · 664 ← ↩ A8
│  │        └─ tap 2002 · 1 ← see A16
│  └─ tap 6364 · 1563 ← A18 · 4801 · sum
│     ├─ tap 444 · 1 ← see A7
│     └─ tap p[15] · 462 ← A11 · 4216 · sum
│        ├─ tap 3400 · 100 ← A12 · 3300 · sum
│        │  ├─ tap 6364 · 1563 ← ↩ A18
│        │  └─ tap 3300 · 99 ← see A17
│        └─ tap 4216 · 816 ← A10 · 3400 · sum
│           ├─ tap 4216 · 816 ← ↩ A10
│           └─ tap 3400 · 100 ← see A12
├─ tap 4271 · 55 ← see A11
├─ tap 2671 · 5 ← see A9
└─ tap 444 · 1 ← see A7
Output R
├─ tap 11616 · 214 ← A31 · 11402 · sum
│  ├─ tap 8500 · 99 ← A35 · 8401 · sum
│  │  ├─ tap 1314 · 1 ← A25 · 1313 · sum
│  │  │  ├─ tap 1104 · 1 ← A23 · 1103 · sum
│  │  │  │  ├─ tap 1026 · 1 ← A21 · 1025 · sum
│  │  │  │  │  ├─ tap p[24] · 2 ← see A19
│  │  │  │  │  ├─ tap 1025 · 24 ← see A20
│  │  │  │  │  └─ tap 1026 · 1 ← ↩ A21
│  │  │  │  └─ tap 1103 · 77 ← A22 · 1026 · sum
│  │  │  │     ├─ tap 1103 · 77 ← ↩ A22
│  │  │  │     ├─ tap p[24] · 2 ← see A19
│  │  │  │     ├─ tap 1025 · 24 ← see A20
│  │  │  │     └─ tap 1026 · 1 ← see A21
│  │  │  └─ tap 1313 · 209 ← A24 · 1104 · sum
│  │  │     ├─ tap 1313 · 209 ← ↩ A24
│  │  │     └─ tap 1104 · 1 ← see A23
│  │  └─ tap 8231 · 493 ← A27 · 7738 · sum
│  │     ├─ tap 7002 · 1 ← A34 · 7001 · sum
│  │     │  ├─ tap 1314 · 1 ← see A25
│  │     │  └─ tap 12062 · 1 ← A32 · 12061 · sum
│  │     │     ├─ tap 12062 · 1 ← ↩ A32
│  │     │     └─ tap 6856 · 492 ← see A13
│  │     └─ tap 7738 · 736 ← A26 · 7002 · sum
│  │        ├─ tap 7738 · 736 ← ↩ A26
│  │        └─ tap 7002 · 1 ← see A34
│  └─ tap 11402 · 1201 ← A36 · 10201 · sum
│     ├─ tap 1314 · 1 ← see A25
│     └─ tap 10075 · 570 ← A29 · 9505 · sum
│        ├─ tap 8600 · 100 ← A30 · 8500 · sum
│        │  ├─ tap 11402 · 1201 ← ↩ A36
│        │  └─ tap 8500 · 99 ← see A35
│        └─ tap 9505 · 905 ← A28 · 8600 · sum
│           ├─ tap 9505 · 905 ← ↩ A28
│           └─ tap 8600 · 100 ← see A30
├─ tap 9635 · 130 ← see A29
├─ tap 7791 · 53 ← see A27
└─ tap 1314 · 1 ← see A25
Branch A1 · 22419
└─ input L
Branch A2 · 1
├─ tap 36 · 35 ← ↩ A2
└─ tap p[0] · 2 ← see A1
Branch A19 · 12070
└─ input L
Branch A20 · 1001
├─ tap 1025 · 24 ← ↩ A20
└─ tap p[24] · 2 ← see A19
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-03",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr BassStep bass[]={
{0,22526,16203,3373,{10086,11880,13664,15458}},
{8,22526,16130,3364,{10003,11797,13591,15385}},
{16,22521,16130,3364,{10003,11797,13591,15385}},
{24,22526,16310,3364,{10153,11957,13761,15565}},
{40,22526,16310,3364,{10143,11957,13751,15565}},
{48,22521,16310,3364,{10143,11957,13751,15565}},
{56,22526,16270,3364,{10153,11937,13741,15525}},
{64,22521,16270,3364,{10153,11937,13741,15525}},
{72,22561,16310,3364,{10163,11957,13771,15565}},
{80,22556,16310,3364,{10163,11957,13771,15565}},
{88,22561,16270,3364,{10133,11937,13721,15525}},
{104,22556,16194,3364,{10072,11871,13650,15449}},
{120,22561,16150,3348,{10028,11827,13606,15405}},
{136,22591,16094,3348,{9972,11771,13550,15349}},
{144,22596,16094,3348,{9972,11771,13550,15349}},
{152,22591,16234,3348,{10112,11911,13690,15489}},
{160,22596,16234,3348,{10112,11911,13690,15489}},
{168,22631,16234,3348,{10112,11911,13690,15489}},
{184,22666,16262,3348,{10140,11939,13718,15517}},
{200,22696,16234,3348,{10112,11911,13690,15489}},
{208,22736,16234,3348,{10112,11911,13690,15489}},
{216,22766,16178,3348,{10056,11855,13634,15433}},
{224,23138,16178,3348,{10056,11855,13634,15433}},
{232,23143,16206,3348,{10084,11883,13662,15461}},
{240,23195,16206,3348,{10084,11883,13662,15461}},
{248,23244,16178,3348,{10056,11855,13634,15433}}
};

// F2 pickup threshold, scan, coefficient update and display costs.
static constexpr MidBand midRates[]={
{122,22672,14993,0},
{123,22738,22883,0},
{130,22738,22889,0},
{138,22768,22833,0},
{146,22773,22833,0},
{154,22768,22973,30},
{162,22773,22973,30},
{170,22808,22973,35},
{186,22843,23001,30},
{194,22843,22991,30},
{202,22873,22963,35},
{210,22913,22963,35},
{218,22943,22907,70},
{226,23315,22907,70},
{234,23320,22935,70},
{242,23372,22935,70},
{250,23421,22907,105},
};
static constexpr VintageProfile pickup={"224-03",99,2,7,2440,5903,120,120,{8535,5140,12467,11856},14,{{13,288},{37,747},{2,171},{3,180},{4,189},{5,207},{6,216},{7,225},{26,630},{27,639},{28,648},{29,666},{30,675},{31,684}},1,{{15,324},{16,324},{17,333},{18,333}},{0,1},bass,26,midRates,std::size(midRates),
    {MidRoute::Extended,{{12,270,1},{14,297,1},{19,351,-1},{36,729,1},{38,756,1},{39,783,1}}},
    {16,19,16,19}};  // Diffusion limits for the four all-pass sections.

static constexpr Options options=[] {
    Options opts{};
    opts.fader={155,10330,9794};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={49,true, 6142,15463,{
    {10,tone224::Direct}, {11,tone224::Complement}, {34,tone224::Direct}, {35,tone224::Complement}
}};
static constexpr tone224::Route toneF4={246,true, 6283,15291,{
    {8,tone224::Direct}, {9,tone224::Complement}, {32,tone224::Direct}, {33,tone224::Complement}
}};
static constexpr tone224::Route toneF5={0,false, 6120,14057,{
    {20,tone224::H,-1}, {21,tone224::I,-1}, {23,tone224::J}, {40,tone224::H}, {41,tone224::I,-1}, {43,tone224::J}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Bass, {}},
    {dial(1,0,255,97,"F2"), Graph, MidFader, {}},
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-03",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-03","224X 03",224,33139,1,44,2},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<44>, {}, {
    {0, 22421}, {1, 32}, {15, 4678}, {17, 4679}, {22, 16}, {24, 12072},
    {25, 32}, {42, 16},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
