#pragma once
// 224X · 224-02 · 224X 02
// Preset definition. Shared DSP code in algorithms/224X/vintage02.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage02(Dsp &,uint32_t,int,int);
namespace p224_02 {

static constexpr Patch dsp{kernel_224X_vintage02, "224X/vintage02", R"DSP(224X · 224X 02
33139 Hz · 1 input · 2 outputs · 44 coefficients and addresses
Mono → delay network → L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 7, update 2524, display 4741. Codes BASS 85, MID 85.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · Bass
   1       0 … 255       97   F2                      Graph · MidFader
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 02. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap 10949 · 83 ← A13 · 10866 · sum
│  ├─ tap 5631 · 169 ← A17 · 5462 · sum
│  │  ├─ tap 758 · 2 ← A7 · 756 · sum
│  │  │  ├─ tap 253 · 2 ← A5 · 251 · sum
│  │  │  │  ├─ tap 62 · 1 ← A3 · 61 · sum
│  │  │  │  │  ├─ tap p[0] · 2 ← see A1
│  │  │  │  │  ├─ tap 61 · 59 ← see A2
│  │  │  │  │  └─ tap 62 · 1 ← ↩ A3
│  │  │  │  └─ tap 251 · 188 ← A4 · 63 · sum
│  │  │  │     ├─ tap 251 · 188 ← ↩ A4
│  │  │  │     ├─ tap p[0] · 2 ← see A1
│  │  │  │     ├─ tap 61 · 59 ← see A2
│  │  │  │     └─ tap 62 · 1 ← see A3
│  │  │  └─ tap 756 · 503 ← A6 · 253 · sum
│  │  │     ├─ tap 756 · 503 ← ↩ A6
│  │  │     └─ tap 253 · 2 ← see A5
│  │  └─ tap 5309 · 759 ← A9 · 4550 · sum
│  │     ├─ tap 3416 · 2 ← A16 · 3414 · sum
│  │     │  ├─ tap 758 · 2 ← see A7
│  │     │  └─ tap 20591 · 1 ← A14 · 20590 · sum
│  │     │     ├─ tap 20591 · 1 ← ↩ A14
│  │     │     └─ tap 20574 · 1116 ← see A31
│  │     └─ tap 4550 · 1134 ← A8 · 3416 · sum
│  │        ├─ tap 4550 · 1134 ← ↩ A8
│  │        └─ tap 3416 · 2 ← see A16
│  └─ tap 10866 · 2674 ← A18 · 8192 · sum
│     ├─ tap 758 · 2 ← see A7
│     └─ tap 8039 · 844 ← A11 · 7195 · sum
│        ├─ tap 5803 · 172 ← A12 · 5631 · sum
│        │  ├─ tap 10866 · 2674 ← ↩ A18
│        │  └─ tap 5631 · 169 ← see A17
│        └─ tap p[2] · 1363 ← A10 · 5803 · sum
│           ├─ tap p[2] · 1363 ← ↩ A10
│           └─ tap 5803 · 172 ← see A12
├─ tap 16442 · 222 ← A29 · 16220 · sum
│  ├─ tap 14676 · 171 ← A30 · 14505 · sum
│  │  ├─ tap 19458 · 2051 ← A36 · 17407 · sum
│  │  │  ├─ tap 2242 · 1 ← A25 · 2241 · sum
│  │  │  │  ├─ tap 1884 · 2 ← A23 · 1882 · sum
│  │  │  │  │  ├─ tap 1750 · 1 ← see A21
│  │  │  │  │  └─ tap 1882 · 131 ← see A22
│  │  │  │  └─ tap 2241 · 357 ← A24 · 1884 · sum
│  │  │  │     ├─ tap 2241 · 357 ← ↩ A24
│  │  │  │     └─ tap 1884 · 2 ← see A23
│  │  │  └─ tap 17193 · 973 ← ↩ A29
│  │  └─ tap 14505 · 169 ← A35 · 14336 · sum
│  │     ├─ tap 2242 · 1 ← see A25
│  │     └─ tap 14046 · 841 ← A27 · 13205 · sum
│  │        ├─ tap 11949 · 2 ← A34 · 11947 · sum
│  │        │  ├─ tap 2242 · 1 ← see A25
│  │        │  └─ tap 20584 · 1 ← see A32
│  │        └─ tap 13205 · 1256 ← A26 · 11949 · sum
│  │           ├─ tap 13205 · 1256 ← ↩ A26
│  │           └─ tap 11949 · 2 ← see A34
│  └─ tap 16220 · 1544 ← A28 · 14676 · sum
│     ├─ tap 16220 · 1544 ← ↩ A28
│     └─ tap 14676 · 171 ← see A30
├─ tap 4558 · 8 ← see A9
└─ tap 939 · 183 ← see A7
Output R
├─ tap 19823 · 365 ← A31 · 19458 · sum
│  ├─ tap 14505 · 169 ← see A35
│  └─ tap 19458 · 2051 ← see A36
├─ tap 7288 · 93 ← see A11
├─ tap 13295 · 90 ← see A27
└─ tap 2242 · 1 ← see A25
Branch A1 · 26681
└─ input L
Branch A2 · 2
├─ tap 61 · 59 ← ↩ A2
└─ tap p[0] · 2 ← see A1
Branch A21 · 1749
├─ tap p[24] · 2 ← A19 · 20594
│  └─ input L
├─ tap 1749 · 41 ← A20 · 1708 · sum
│  ├─ tap 1749 · 41 ← ↩ A20
│  └─ tap p[24] · 2 ← see A19
└─ tap 1750 · 1 ← ↩ A21
Branch A22 · 1751
├─ tap 1882 · 131 ← ↩ A22
├─ tap p[24] · 2 ← see A19
├─ tap 1749 · 41 ← see A20
└─ tap 1750 · 1 ← see A21
Branch A32 · 20583
├─ tap 20584 · 1 ← ↩ A32
└─ tap 11700 · 834 ← see A13
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-02",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr BassStep bass[]={
{0,20217,14153,3373,{10152,10878,12682,13408}},
{8,20217,14144,3364,{10143,10869,12673,13399}},
{11,20217,14144,3364,{10153,10879,12673,13399}},
{27,20217,14068,3364,{10077,10803,12597,13323}},
{32,20252,14068,3364,{10077,10803,12597,13323}},
{43,20252,13994,3364,{10003,10729,12523,13249}},
{59,20252,14154,3364,{10153,10879,12683,13409}},
{75,20252,14154,3364,{10143,10869,12683,13409}},
{80,20252,14138,3348,{10127,10853,12667,13393}},
{88,20287,14138,3348,{10127,10853,12667,13393}},
{91,20287,14118,3348,{10137,10863,12647,13373}},
{107,20287,14138,3348,{10147,10873,12667,13393}},
{123,20287,14118,3348,{10117,10843,12647,13373}},
{128,20322,14118,3348,{10117,10843,12647,13373}},
{139,20322,14052,3348,{10056,10782,12581,13307}},
{152,20357,14052,3348,{10056,10782,12581,13307}},
{155,20357,14024,3348,{10028,10754,12553,13279}},
{168,20392,14024,3348,{10028,10754,12553,13279}},
{171,20392,13968,3348,{9972,10698,12497,13223}},
{184,20427,13968,3348,{9972,10698,12497,13223}},
{187,20427,14108,3348,{10112,10838,12637,13363}},
{192,20462,14108,3348,{10112,10838,12637,13363}},
{200,20497,14108,3348,{10112,10838,12637,13363}},
{208,20834,14108,3348,{10112,10838,12637,13363}},
{219,20834,14136,3348,{10140,10866,12665,13391}},
{232,20869,14136,3348,{10140,10866,12665,13391}},
{235,20869,14108,3348,{10112,10838,12637,13363}},
{240,20900,14108,3348,{10112,10838,12637,13363}},
{248,21045,14108,3348,{10112,10838,12637,13363}},
{251,21045,14052,3348,{10056,10782,12581,13307}}
};

// F2 pickup threshold, scan, coefficient update and display costs.
static constexpr MidBand midRates[]={
{0,20348,20899,0},
{8,20348,20881,0},
{27,20348,20805,0},
{32,20383,20805,0},
{43,20383,20731,0},
{59,20383,20891,0},
{64,20383,20871,0},
{85,20302,12981,0},
};
static constexpr VintageProfile pickup={"224-02",99,2,7,2524,4741,85,85,{6226,5140,10371,9844},14,{{17,306},{37,738},{6,198},{7,207},{8,216},{26,630},{27,639},{28,648},{9,234},{10,243},{11,252},{29,666},{30,675},{31,684}},1,{{2,162},{3,162},{4,171},{5,171}},{0,1},bass,30,midRates,std::size(midRates),
    {MidRoute::Short,{{16,297,1},{18,324,1},{19,342,-1},{36,729,1},{38,756,1},{39,783,1}}},
    {16,16,19,19}};  // Diffusion limits for the four all-pass sections.

static constexpr Options options=[] {
    Options opts{};
    opts.fader={179,7997,7782};
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={49,true, 4995,15463,{
    {14,tone224::Direct}, {15,tone224::Complement}, {34,tone224::Direct}, {35,tone224::Complement}
}};
static constexpr tone224::Route toneF4={246,true, 5136,15291,{
    {12,tone224::Direct}, {13,tone224::Complement}, {32,tone224::Direct}, {33,tone224::Complement}
}};
static constexpr tone224::Route toneF5={0,false, 4973,14057,{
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

static constexpr PanelSpec panel={"224-02",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-02","224X 02",224,33139,1,44,2},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<44>, {}, {
    {0, 26683}, {1, 32}, {2, 7166}, {4, 7167}, {22, 16}, {24, 20596},
    {25, 32}, {42, 16},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
