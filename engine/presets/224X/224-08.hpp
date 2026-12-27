#pragma once
// 224X · 224-08 · 224X 08
// Preset definition. Shared DSP code in algorithms/224X/vintage08.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage08(Dsp &,uint32_t,int,int);
namespace p224_08 {

static constexpr Patch dsp{kernel_224X_vintage08, "224X/vintage08", R"DSP(224X · 224X 08
33139 Hz · 1 input · 4 outputs · 42 coefficients and addresses
Mono → delay network → L/R and Aux L/R · 16-bit output

Modulation and controllers
└─ Fader, BASS and MID scans → deferred writes
Polling · period 5, update 2524, display 5076. Codes BASS 120, MID 98.

Key    Range         Default  Panel label             Handler
   0       0 … 255      134   F1                      Graph · Bass
   1       0 … 255       97   F2                      Graph · MidFader
   2       0 … 255       34   F3                      Graph · Pickup224
   3       0 … 255      184   F4                      Graph · Pickup224
   4       0 … 255       87   F5                      Graph · Pickup224
   5       0 … 255        2   F6                      Controller

Signal tree at factory settings · from outputs to sources
Program 08. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
Memory writes · A = 38, B = 0. Delays are in samples.
Output L
├─ tap 20944 · 1 ← A1 · 20943
│  └─ frame −1 ← Z0 · sum
│     ├─ tap 11156 · 79 ← A14 · 11077 · sum
│     │  ├─ tap 7029 · 787 ← A23 · 6242 · sum
│     │  │  ├─ tap 3616 · 683 ← A28 · 2933 · sum
│     │  │  │  ├─ tap 20951 · 1 ← see A27
│     │  │  │  ├─ tap 2932 · 3 ← see A6
│     │  │  │  └─ tap 20954 · 1 ← see A26
│     │  │  └─ tap 6242 · 410 ← A8 · 5832 · sum
│     │  │     ├─ tap 3785 · 169 ← see A22
│     │  │     └─ tap 5832 · 648 ← see A10
│     │  └─ tap 11077 · 860 ← A16 · 10217 · sum
│     │     ├─ tap 7370 · 341 ← A13 · 7029 · sum
│     │     │  ├─ tap 11077 · 860 ← ↩ A16
│     │     │  └─ tap 7029 · 787 ← see A23
│     │     └─ tap 10217 · 2847 ← A15 · 7370 · sum
│     │        ├─ tap 10217 · 2847 ← ↩ A15
│     │        └─ tap 7370 · 341 ← see A13
│     ├─ tap 19892 · 560 ← A36 · 19332 · sum
│     │  ├─ tap 15748 · 939 ← A25 · 14809 · sum
│     │  │  ├─ tap 11737 · 68 ← A19 · 11669 · sum
│     │  │  │  ├─ tap 20957 · 1 ← see A18
│     │  │  │  ├─ tap 2932 · 3 ← see A6
│     │  │  │  └─ tap 20960 · 1 ← see A17
│     │  │  └─ tap 14809 · 563 ← A30 · 14246 · sum
│     │  │     ├─ tap 11822 · 85 ← see A24
│     │  │     └─ tap 14246 · 855 ← see A32
│     │  └─ tap 19332 · 889 ← A38 · 18443 · sum
│     │     ├─ tap 16089 · 341 ← A35 · 15748 · sum
│     │     │  ├─ tap 19332 · 889 ← ↩ A38
│     │     │  └─ tap 15748 · 939 ← see A25
│     │     └─ tap 18443 · 2354 ← A37 · 16089 · sum
│     │        ├─ tap 18443 · 2354 ← ↩ A37
│     │        └─ tap 16089 · 341 ← see A35
│     ├─ tap 6995 · 753 ← see A23
│     └─ tap 15731 · 922 ← see A25
└─ tap 20947 · 1 ← A20 · 20946 · sum
   ├─ tap 20337 · 1005 ← see A36
   ├─ tap 11601 · 524 ← see A14
   ├─ tap 15081 · 272 ← see A25
   └─ tap 6345 · 103 ← see A23
Output R
├─ tap 20944 · 1 ← see A1
└─ tap 20947 · 1 ← see A20
Output Aux L
├─ tap 20337 · 1005 ← see A36
├─ tap 11601 · 524 ← see A14
├─ tap 15081 · 272 ← see A25
└─ tap 6345 · 103 ← see A23
Output Aux R
├─ tap 11156 · 79 ← see A14
├─ tap 19892 · 560 ← see A36
├─ tap 6995 · 753 ← see A23
└─ tap 15731 · 922 ← see A25
Branch A27 · 20950
├─ tap 20951 · 1 ← ↩ A27
└─ tap 20954 · 1 ← A26 · 20953 · sum
   ├─ tap 20954 · 1 ← ↩ A26
   └─ tap p[25] · 846 ← see A36
Branch A6 · 2929
├─ tap 2286 · 1 ← A4 · 2285 · sum
│  ├─ tap p[0] · 2 ← A21 · 20971 · sum
│  │  ├─ tap 20940 · 0 ← A2 · 20940
│  │  │  └─ input L
│  │  └─ input L
│  ├─ tap 2284 · 237 ← A3 · 2047 · sum
│  │  ├─ tap 2284 · 237 ← ↩ A3
│  │  └─ tap p[0] · 2 ← see A21
│  └─ tap 2286 · 1 ← ↩ A4
└─ tap 2929 · 643 ← A5 · 2286 · sum
   ├─ tap 2929 · 643 ← ↩ A5
   ├─ tap p[0] · 2 ← see A21
   ├─ tap 2284 · 237 ← see A3
   └─ tap 2286 · 1 ← see A4
Branch A22 · 3616
├─ tap 6242 · 410 ← see A8
└─ tap 3616 · 683 ← see A28
Branch A10 · 5184
├─ tap 3957 · 172 ← A7 · 3785 · sum
│  ├─ tap 5832 · 648 ← ↩ A10
│  └─ tap 3785 · 169 ← see A22
└─ tap 5184 · 272 ← A12 · 4912 · sum
   ├─ tap 4126 · 169 ← A9 · 3957 · sum
   │  ├─ tap 5184 · 272 ← ↩ A12
   │  └─ tap 3957 · 172 ← see A7
   └─ tap 4912 · 786 ← A11 · 4126 · sum
      ├─ tap 4912 · 786 ← ↩ A11
      └─ tap 4126 · 169 ← see A9
Branch A18 · 20956
├─ tap 20957 · 1 ← ↩ A18
└─ tap 20960 · 1 ← A17 · 20959 · sum
   ├─ tap 20960 · 1 ← ↩ A17
   └─ tap p[5] · 364 ← see A14
Branch A24 · 11737
├─ tap 14809 · 563 ← see A30
└─ tap 11737 · 68 ← see A19
Branch A32 · 13391
├─ tap 11991 · 169 ← A29 · 11822 · sum
│  ├─ tap 14246 · 855 ← ↩ A32
│  └─ tap 11822 · 85 ← see A24
└─ tap 13391 · 853 ← A34 · 12538 · sum
   ├─ tap 12162 · 171 ← A31 · 11991 · sum
   │  ├─ tap 13391 · 853 ← ↩ A34
   │  └─ tap 11991 · 169 ← see A29
   └─ tap 12538 · 376 ← A33 · 12162 · sum
      ├─ tap 12538 · 376 ← ↩ A33
      └─ tap 12162 · 171 ← see A31
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-08",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr BassStep bass[]={
{0,14113,15224,3356,{10145,11949,12675,14479}},
{8,14113,15215,3347,{10136,11940,12666,14470}},
{14,14113,15099,3347,{10060,11844,12570,14354}},
{30,14113,15045,3347,{9986,11780,12506,14300}},
{32,14148,15045,3347,{9986,11780,12506,14300}},
{46,14148,15200,3347,{10136,11925,12651,14455}},
{62,14148,15190,3347,{10131,11920,12646,14445}},
{88,14183,15190,3347,{10131,11920,12646,14445}},
{96,14183,15174,3331,{10115,11904,12630,14429}},
{126,14183,15118,3331,{10059,11848,12574,14373}},
{128,14218,15118,3331,{10059,11848,12574,14373}},
{142,14218,15090,3331,{10031,11820,12546,14345}},
{152,14253,15090,3331,{10031,11820,12546,14345}},
{158,14253,15034,3331,{9975,11764,12490,14289}},
{168,14288,15034,3331,{9975,11764,12490,14289}},
{174,14288,15174,3331,{10115,11904,12630,14429}},
{184,14323,15174,3331,{10115,11904,12630,14429}},
{192,14358,15174,3331,{10115,11904,12630,14429}},
{200,14393,15174,3331,{10115,11904,12630,14429}},
{206,14393,15202,3331,{10143,11932,12658,14457}},
{208,14730,15202,3331,{10143,11932,12658,14457}},
{222,14730,15174,3331,{10115,11904,12630,14429}},
{232,14765,15174,3331,{10115,11904,12630,14429}},
{238,14765,15118,3331,{10059,11848,12574,14373}},
{240,14796,15118,3331,{10059,11848,12574,14373}},
{248,14941,15118,3331,{10059,11848,12574,14373}}
};

// F2 pickup threshold, scan, coefficient update and display costs.
static constexpr MidBand midRates[]={
{100,14294,14017,0},
{101,14360,15891,0},
{106,14360,15835,0},
{122,14360,15807,0},
{130,14395,15823,0},
{138,14395,15767,35},
{154,14430,15907,35},
{170,14465,15907,35},
{186,14500,15935,70},
{194,14535,15935,70},
{202,14570,15907,70},
{210,14907,15907,70},
{218,14907,15851,105},
{234,14942,15879,105},
{242,14973,15879,105},
{250,15118,15851,140},
};
static constexpr VintageProfile pickup={"224-08",99,3,5,2524,5076,120,98,{6861,5123,11407,10897},14,{{14,396},{34,648},{2,252},{3,261},{4,270},{19,495},{20,504},{21,513},{22,531},{23,540},{24,549},{35,774},{36,783},{37,792}},2,{{5,315},{6,315},{7,324},{8,324},{25,558},{26,558},{27,567},{28,567}},{2,2},bass,26,midRates,std::size(midRates),
    {MidRoute::Direct,{{13,378,1},{33,630,1}}},
    {11,10,10,11}};  // Diffusion limits for the four all-pass sections.

static constexpr Options options=[] {
    Options opts{};
    opts.fader={227,8744,8835,3120};
    opts.rising=true;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr tone224::Route toneF3={49,true, 5295,8759,{
    {11,tone224::Direct}, {12,tone224::Complement}, {31,tone224::Direct}, {32,tone224::Complement}
}};
static constexpr tone224::Route toneF4={224,true, 5296,8706,{
    {9,tone224::Direct}, {10,tone224::Complement}, {29,tone224::Direct}, {30,tone224::Complement}
}};
static constexpr tone224::Route toneF5={0,false, 5273,7353,{
    {15,tone224::A}, {16,tone224::B,-1}, {17,tone224::C}, {18,tone224::D,-1}, {38,tone224::A}, {39,tone224::B,-1}, {40,tone224::C}, {41,tone224::D,-1}
}};

static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, Bass, {}},
    {dial(1,0,255,97,"F2"), Graph, MidFader, {}},
    slider224(2,34,"F3",toneF3),
    slider224(3,184,"F4",toneF4),
    slider224(4,87,"F5",toneF5),
    {dial(5,0,255,2,"F6"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"224-08",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-08","224X 08",224,33139,1,42,4},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::editable<42>, {}, {
    {0, 20973}, {1, 32}, {5, 11441}, {7, 11443}, {25, 20178}, {27, 20180},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
