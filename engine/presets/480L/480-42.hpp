#pragma once
// 480L · 480-42 · 5.2 SURFIN
// Preset definition. Shared DSP code in algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_42 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.2 SURFIN
48000 Hz · 2 inputs · 2 outputs · 171 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
├─ NUMBER sets pairs per channel. SLOPE sets pair levels.
├─ SIGNS sets the polarity of the second tap in each pair
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 44, WANDER 26.

Key    Range         Default  Panel label             Handler
   5       0 … 48        44   SPN SPIN RATE           Controller
   2       0 … 255      247   SLP SLOPE               Controller
   3       0 … 255        0   LNG LENGTH MSEC         Graph
   4       0 … 255       26   WAN WANDER              Graph · Depth
   1       0 … 9          9   NUM NUMBER              Controller
   0       0 … 127       10   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26         0   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        0   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        64   DIF DIFFUSION           Graph · Network480
  11       0 … 255        0   IND INPUT DELAY MS      Graph · MultiFilter480
   9       0 … 255      255   MIX WET/DRY MIX         Graph · MultiFilter480
  12       0 … 63         0   HPL HIGH PASS L HZ      Graph · MultiFilter480
  13       0 … 63         0   HPR HIGH PASS R HZ      Graph · MultiFilter480
  14       0 … 1          0   SGN SIGNS 1=POS         Controller

Signal tree at factory settings · from outputs to sources
Multi-tap delay. Each preset specifies the tap positions and read weights.
Memory writes · A = 8, B = 10. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[61] · 1 ← A1 · p[68] · sum
      ├─ tap p[55] · 1019 ← A8 · p[147] · sum
      │  ├─ tap p[125] · 503 ← A7 · p[133] · sum
      │  │  ├─ tap p[125] · 503 ← ↩ A7
      │  │  ├─ tap p[115] · 188 ← A6 · p[120] · sum
      │  │  │  ├─ tap p[115] · 188 ← ↩ A6
      │  │  │  ├─ tap p[104] · 59 ← see A5
      │  │  │  ├─ input R
      │  │  │  ├─ input L
      │  │  │  ├─ tap p[80] · 1 ← see A3
      │  │  │  └─ tap p[92] · 1 ← see A4
      │  │  ├─ tap p[104] · 59 ← A5 · p[110] · sum
      │  │  │  ├─ tap p[104] · 59 ← ↩ A5
      │  │  │  ├─ input R
      │  │  │  ├─ input L
      │  │  │  ├─ tap p[80] · 1 ← see A3
      │  │  │  └─ tap p[92] · 1 ← see A4
      │  │  ├─ input R
      │  │  ├─ input L
      │  │  ├─ tap p[80] · 1 ← A3 · p[86]
      │  │  │  └─ tap p[80] · 1 ← ↩ A3
      │  │  └─ tap p[92] · 1 ← A4 · p[99]
      │  │     └─ tap p[92] · 1 ← ↩ A4
      │  ├─ tap p[115] · 188 ← see A6
      │  ├─ tap p[104] · 59 ← see A5
      │  ├─ input R
      │  ├─ input L
      │  ├─ tap p[80] · 1 ← see A3
      │  └─ tap p[92] · 1 ← see A4
      ├─ tap p[51] · 1080 ← see A8
      ├─ tap p[47] · 1019 ← see A8
      ├─ tap p[43] · 1019 ← see A8
      ├─ tap p[39] · 1019 ← see A8
      ├─ tap p[35] · 1019 ← see A8
      ├─ tap p[31] · 1019 ← see A8
      ├─ tap p[27] · 1019 ← see A8
      ├─ tap p[23] · 102 ← see A8
      ├─ tap p[19] · 102 ← see A8
      ├─ tap p[15] · 102 ← see A8
      ├─ tap p[11] · 102 ← see A8
      ├─ tap p[7] · 102 ← see A8
      ├─ tap p[3] · 102 ← see A8
      ├─ frame −1 ← Z1
      │  └─ tap p[170] · 101 ← see A8
      └─ frame −1 ← Z0 · sum
         ├─ tap p[166] · 101 ← see A8
         ├─ tap p[162] · 101 ← see A8
         ├─ tap p[156] · 101 ← see A8
         ├─ tap p[152] · 101 ← see A8
         └─ tap p[144] · 101 ← see A8
Output R
└─ frame −1 ← Z5
   └─ tap p[60] · 1 ← B1 · p[72] · sum
      ├─ tap p[63] · 1018 ← B10 · p[157] · sum
      │  ├─ tap p[136] · 357 ← B9 · p[145] · sum
      │  │  ├─ tap p[136] · 357 ← ↩ B9
      │  │  └─ tap p[139] · 58 ← B8 · p[141] · sum
      │  │     ├─ tap p[123] · 131 ← see B7
      │  │     └─ tap p[126] · 19 ← see B6
      │  └─ tap p[139] · 58 ← see B8
      ├─ tap p[57] · 1079 ← see B10
      ├─ tap p[53] · 1018 ← see B10
      ├─ tap p[49] · 1018 ← see B10
      ├─ tap p[45] · 1018 ← see B10
      ├─ tap p[41] · 1018 ← see B10
      ├─ tap p[37] · 1018 ← see B10
      ├─ tap p[33] · 1018 ← see B10
      ├─ tap p[29] · 101 ← see B10
      ├─ tap p[25] · 101 ← see B10
      ├─ tap p[21] · 101 ← see B10
      ├─ tap p[17] · 101 ← see B10
      ├─ tap p[13] · 101 ← see B10
      ├─ tap p[9] · 101 ← see B10
      ├─ tap p[5] · 101 ← see B10
      ├─ tap p[1] · 101 ← see B10
      ├─ frame −1 ← Z3
      │  └─ tap p[168] · 100 ← see B10
      └─ frame −1 ← Z2 · sum
         ├─ tap p[164] · 100 ← see B10
         ├─ tap p[160] · 100 ← see B10
         └─ tap p[154] · 100 ← see B10
Branch B7 · p[131]
├─ tap p[123] · 131 ← ↩ B7
└─ tap p[126] · 19 ← B6 · p[128] · sum
   ├─ tap p[113] · 41 ← B5 · p[118] · sum
   │  ├─ tap p[113] · 41 ← ↩ B5
   │  ├─ input R
   │  ├─ input L
   │  ├─ tap p[85] · 1 ← B3 · p[97]
   │  │  └─ tap p[85] · 1 ← ↩ B3
   │  └─ tap p[102] · 1 ← B4 · p[108]
   │     └─ tap p[102] · 1 ← ↩ B4
   ├─ input R
   ├─ input L
   ├─ tap p[85] · 1 ← see B3
   └─ tap p[102] · 1 ← see B4
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and ring offset from the computed center.
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{5536,3522}, {5513,3522}, {5513,3522}, {5513,3544}, {339,-1886}, {339,-1875}, {335,-1868}},
    {{123,-2118}, {339,-1875}, {4258,1046}, {191,-2058}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2660555,2660359,2660270,2660339,2664089,2660062,2660110,2660150},
    {2658341,2658146,2658027,2658097,2660857,2657823,2657857,2657937}
}};
static constexpr Spin480Spec spin={44,26,-1,true,{
    {10,1,181,0,false,{
        {8,28927,10448,-1,{{152,92,144,0},{-156,90,152,0}}},
        {12,60688,14428,-1,{{162,88,156,0},{-166,86,162,0}}},
        {18,54355,21002,-1,{{170,84,166,0},{-3,82,170,-1}}},
        {26,35739,9542,-1,{{7,160,3,0},{-11,158,7,0}}},
        {39,20824,18759,-1,{{15,156,11,0},{-19,154,15,0}}},
        {58,13421,14848,-1,{{23,152,19,0},{-27,150,23,0}}},
        {84,21432,2268,-1,{{31,148,27,0},{-35,146,31,0}}},
        {122,9455,30700,-1,{{39,144,35,0},{-43,142,39,0}}},
        {179,22554,40792,1,{{47,140,43,0},{-51,138,47,0}}},
        {254,55464,30695,1,{{55,136,51,0},{-59,134,55,0}}},
    }},
    {10,8,177,1,false,{
        {8,60812,12264,-1,{{160,89,154,0},{-164,87,160,0}}},
        {12,55392,16476,-1,{{168,85,164,0},{-1,83,168,0}}},
        {18,45841,26890,-1,{{5,161,1,0},{-9,159,5,0}}},
        {26,35739,9542,-1,{{13,157,9,0},{-17,155,13,0}}},
        {39,20824,18759,-1,{{21,153,17,0},{-25,151,21,0}}},
        {58,13421,14848,-1,{{29,149,25,0},{-33,147,29,0}}},
        {84,21432,2268,-1,{{37,145,33,0},{-41,143,37,0}}},
        {122,9455,30700,-1,{{45,141,41,0},{-49,139,45,0}}},
        {179,22017,40792,1,{{53,137,49,0},{-57,135,53,0}}},
        {254,60869,22313,1,{{63,133,57,0},{-66,131,63,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,48,44,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,247,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,0,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,26,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,9,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,10,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,0,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,0,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,64,"DIF DIFFUSION"), Graph, Network480, {
        {107, DiffuserGain, {}, 112},
        {114, DiffuserGain, {}, -224},
        {116, DiffuserGain, {}, 112},
        {117, DiffuserGain, {}, 96},
        {122, DiffuserGain, {}, -224},
        {124, DiffuserGain, {}, -192},
        {127, DiffuserGain, {}, 96},
        {130, DiffuserGain, {}, 80},
        {135, DiffuserGain, {}, -192},
        {137, DiffuserGain, {}, -160},
        {140, DiffuserGain, {}, 80},
        {149, DiffuserGain, {}, -160},
    }},
    {dial(11,0,255,0,"IND INPUT DELAY MS"), Graph, MultiFilter480, {}},
    {dial(9,0,255,255,"MIX WET/DRY MIX"), Graph, MultiFilter480, {}},
    {dial(12,0,63,0,"HPL HIGH PASS L HZ"), Graph, MultiFilter480, {}},
    {dial(13,0,63,0,"HPR HIGH PASS R HZ"), Graph, MultiFilter480, {}},
    {dial(14,0,1,0,"SGN SIGNS 1=POS"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"480-42",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-42","5.2 SURFIN",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {4, 179}, {22, 52}, {34, -8}, {38, 36}, {42, -119}, {52, 86},
    {56, -160}, {62, 237}, {65, -87}, {163, -47},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
