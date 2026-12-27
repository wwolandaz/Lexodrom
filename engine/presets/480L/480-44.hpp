#pragma once
// 480L · 480-44 · 5.4 DOUBLER
// Preset definition. Shared DSP code in algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_44 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.4 DOUBLER
48000 Hz · 2 inputs · 2 outputs · 171 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
├─ NUMBER sets pairs per channel. SLOPE sets pair levels.
├─ SIGNS sets the polarity of the second tap in each pair
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 44, WANDER 190.

Key    Range         Default  Panel label             Handler
   5       0 … 48        44   SPN SPIN RATE           Controller
   2       0 … 255      170   SLP SLOPE               Controller
   3       0 … 255        8   LNG LENGTH MSEC         Graph
   4       0 … 255      190   WAN WANDER              Graph · Depth
   1       0 … 9          3   NUM NUMBER              Controller
   0       0 … 127       24   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26        11   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        5   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        82   DIF DIFFUSION           Graph · Network480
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
      ├─ tap p[7] · 1923 ← A8 · p[147] · sum
      │  ├─ tap p[138] · 581 ← ↩ A8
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
      ├─ tap p[3] · 1823 ← see A8
      ├─ frame −1 ← Z1
      │  └─ tap p[170] · 1702 ← see A8
      └─ frame −1 ← Z0 · sum
         ├─ tap p[166] · 4093 ← see A8
         ├─ tap p[162] · 1484 ← see A8
         ├─ tap p[156] · 1374 ← see A8
         ├─ tap p[152] · 1303 ← see A8
         └─ tap p[144] · 1155 ← see A8
Output R
└─ frame −1 ← Z5
   └─ tap p[60] · 1 ← B1 · p[72] · sum
      ├─ tap p[13] · 1957 ← B10 · p[157] · sum
      │  ├─ tap p[150] · 580 ← ↩ B10
      │  ├─ tap p[136] · 357 ← B9 · p[145] · sum
      │  │  ├─ tap p[136] · 357 ← ↩ B9
      │  │  └─ tap p[139] · 58 ← B8 · p[141] · sum
      │  │     ├─ tap p[123] · 131 ← see B7
      │  │     └─ tap p[126] · 19 ← see B6
      │  └─ tap p[139] · 58 ← see B8
      ├─ tap p[9] · 1812 ← see B10
      ├─ tap p[5] · 1702 ← see B10
      ├─ tap p[1] · 4092 ← see B10
      ├─ frame −1 ← Z3
      │  └─ tap p[168] · 1483 ← see B10
      └─ frame −1 ← Z2 · sum
         ├─ tap p[164] · 1373 ← see B10
         ├─ tap p[160] · 1263 ← see B10
         └─ tap p[154] · 3601 ← see B10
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
static constexpr int carryClock[2][4]={
    {2670045,2670061,2670545,2670084},
    {2666726,2666751,2667199,2666770}
};
// Spatial knees of clipped readers. Columns give channel, reader,
// free floor, earlier floor, upward excursion and recovery.
static constexpr SpanContact contact[]={
    {0,1,0,-1,39},
    {0,6,0,-1,61,51},
    {1,7,0,-1,35}
};
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{9560,6319}, {9561,6295}, {9537,6317}, {9583,6317}, {9607,6352}, {9572,6363}, {9579,6370}},
    {{9491,6271}, {9561,6328}, {9526,6282}, {9572,6363}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2670117,2670356,2670342,2670090,2670045,2670061,2670371,2670545},
    {2666757,2667039,2667025,2666757,2666751,2666763,2667025,2667212}
},contact,int(std::size(contact)),carryClock};
static constexpr Spin480Spec spin={44,190,-1,true,{
    {4,1,543,1,false,{
        {85,16240,19367,-1,{{152,92,144,0},{-156,90,152,0}}},
        {128,24249,26140,-1,{{162,88,156,0},{-166,86,162,0}}},
        {191,20628,45033,1,{{170,84,166,0},{-3,82,170,-1}}},
        {254,63875,11430,-1,{{7,160,3,0},{-11,158,7,0}}},
    }},
    {4,0,678,1,false,{
        {85,6375,21308,1,{{160,89,154,0},{-164,87,160,0}}},
        {128,18489,29068,-1,{{168,85,164,0},{-1,83,168,0}}},
        {191,30942,38975,1,{{5,161,1,0},{-9,159,5,0}}},
        {254,63720,12192,-1,{{13,157,9,0},{-17,155,13,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-44",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,48,44,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,170,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,8,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,190,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,3,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,24,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,11,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,5,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,82,"DIF DIFFUSION"), Graph, Network480, {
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

static constexpr PanelSpec panel={"480-44",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-44","5.4 DOUBLER",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {16, -47}, {151, 63},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
