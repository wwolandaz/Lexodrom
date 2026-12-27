#pragma once
// 480L · 480-45 · 5.5 BACK SLAP
// Preset definition. Shared DSP code in algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_45 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.5 BACK SLAP
48000 Hz · 2 inputs · 2 outputs · 171 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
├─ NUMBER sets pairs per channel. SLOPE sets pair levels.
├─ SIGNS sets the polarity of the second tap in each pair
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 43, WANDER 97.

Key    Range         Default  Panel label             Handler
   5       0 … 48        43   SPN SPIN RATE           Controller
   2       0 … 255      219   SLP SLOPE               Controller
   3       0 … 255       43   LNG LENGTH MSEC         Graph
   4       0 … 255       97   WAN WANDER              Graph · Depth
   1       0 … 9          9   NUM NUMBER              Controller
   0       0 … 127       20   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26         0   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        0   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        52   DIF DIFFUSION           Graph · Network480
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
      ├─ tap p[55] · 5643 ← A8 · p[147] · sum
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
      ├─ tap p[51] · 5425 ← see A8
      ├─ tap p[47] · 5208 ← see A8
      ├─ tap p[43] · 5987 ← see A8
      ├─ tap p[39] · 4773 ← see A8
      ├─ tap p[35] · 4556 ← see A8
      ├─ tap p[27] · 4122 ← see A8
      ├─ tap p[23] · 102 ← see A8
      ├─ tap p[19] · 4699 ← see A8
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
      ├─ tap p[63] · 5642 ← B10 · p[157] · sum
      │  ├─ tap p[136] · 357 ← B9 · p[145] · sum
      │  │  ├─ tap p[136] · 357 ← ↩ B9
      │  │  └─ tap p[139] · 58 ← B8 · p[141] · sum
      │  │     ├─ tap p[123] · 131 ← see B7
      │  │     └─ tap p[126] · 19 ← see B6
      │  └─ tap p[139] · 58 ← see B8
      ├─ tap p[57] · 5424 ← see B10
      ├─ tap p[53] · 5207 ← see B10
      ├─ tap p[49] · 5986 ← see B10
      ├─ tap p[45] · 4772 ← see B10
      ├─ tap p[41] · 4555 ← see B10
      ├─ tap p[33] · 4121 ← see B10
      ├─ tap p[29] · 101 ← see B10
      ├─ tap p[25] · 4698 ← see B10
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
    {{5763,3788}, {5764,3786}, {5774,3786}, {5785,3751}, {5761,3773}, {5761,3784}, {5768,3791}},
    {{6591,4345}, {6117,3890}, {5863,3901}, {5761,3784}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2667090,2666197,2666218,2666086,2666014,2660555,2660615,2660635},
    {2664829,2664220,2663957,2664087,2664041,2658277,2658405,2658389}
}};
static constexpr Spin480Spec spin={43,97,-1,true,{
    {10,4,91,0,false,{
        {16,26125,19452,-1,{{152,92,144,0},{-156,90,152,0}}},
        {21,58827,21799,-1,{{162,88,156,0},{-166,86,162,0}}},
        {29,51473,29777,-1,{{170,84,166,0},{-3,82,170,-1}}},
        {38,25695,24184,-1,{{7,160,3,0},{-11,158,7,0}}},
        {52,20348,19747,-1,{{15,156,11,0},{-19,154,15,0}}},
        {70,10560,16538,1,{{23,152,19,0},{-27,150,23,0}}},
        {92,23552,0,-1,{{31,148,27,0},{-35,146,31,0}}},
        {125,20270,28320,-1,{{39,144,35,0},{-43,142,39,0}}},
        {166,2736,42384,1,{{47,140,43,0},{-51,138,47,0}}},
        {224,25872,49956,1,{{55,136,51,0},{-59,134,55,0}}},
    }},
    {10,2,358,0,false,{
        {16,59104,19284,-1,{{160,89,154,0},{-164,87,160,0}}},
        {21,53430,23847,-1,{{168,85,164,0},{-1,83,168,0}}},
        {29,42114,35586,-1,{{5,161,1,0},{-9,159,5,0}}},
        {38,25782,24080,-1,{{13,157,9,0},{-17,155,13,0}}},
        {52,20414,19747,-1,{{21,153,17,0},{-25,151,21,0}}},
        {70,10560,16538,1,{{29,149,25,0},{-33,147,29,0}}},
        {92,23552,0,-1,{{37,145,33,0},{-41,143,37,0}}},
        {125,20270,28320,-1,{{45,141,41,0},{-49,139,45,0}}},
        {166,2736,42384,1,{{53,137,49,0},{-57,135,53,0}}},
        {224,33880,42925,1,{{63,133,57,0},{-66,131,63,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-45",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr int approach[]={19,25};
static constexpr Options options=[] {
    Options opts{};
    opts.approach=approach;
    opts.approachCount=std::size(approach);
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,48,43,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,219,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,43,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,97,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,9,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,20,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,0,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,0,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,52,"DIF DIFFUSION"), Graph, Network480, {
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

static constexpr PanelSpec panel={"480-45",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-45","5.5 BACK SLAP",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {0, -93},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
