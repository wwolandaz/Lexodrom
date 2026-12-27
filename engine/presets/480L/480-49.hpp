#pragma once
// 480L · 480-49 · 5.9 IN THE PAST
// Preset definition. Shared DSP code in algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_49 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.9 IN THE PAST
48000 Hz · 2 inputs · 2 outputs · 171 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
├─ NUMBER sets pairs per channel. SLOPE sets pair levels.
├─ SIGNS sets the polarity of the second tap in each pair
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 45, WANDER 112.

Key    Range         Default  Panel label             Handler
   5       0 … 48        45   SPN SPIN RATE           Controller
   2       0 … 255      247   SLP SLOPE               Controller
   3       0 … 255      250   LNG LENGTH MSEC         Graph
   4       0 … 255      112   WAN WANDER              Graph · Depth
   1       0 … 9          9   NUM NUMBER              Controller
   0       0 … 127        0   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26         0   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        0   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        87   DIF DIFFUSION           Graph · Network480
  11       0 … 255      252   IND INPUT DELAY MS      Graph · MultiFilter480
   9       0 … 255      134   MIX WET/DRY MIX         Graph · MultiFilter480
  12       0 … 63         0   HPL HIGH PASS L HZ      Graph · MultiFilter480
  13       0 … 63         0   HPR HIGH PASS R HZ      Graph · MultiFilter480
  14       0 … 1          0   SGN SIGNS 1=POS         Controller

Signal tree at factory settings · from outputs to sources
Multi-tap delay. Each preset specifies the tap positions and read weights.
Memory writes · A = 8, B = 10. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[61] · 1 ← A1 · p[68] · sum
      ├─ tap p[55] · 23475 ← A8 · p[147] · sum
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
      ├─ tap p[51] · 22272 ← see A8
      ├─ tap p[47] · 20948 ← see A8
      ├─ tap p[43] · 20937 ← see A8
      ├─ tap p[39] · 18422 ← see A8
      ├─ tap p[35] · 17159 ← see A8
      ├─ tap p[31] · 15896 ← see A8
      ├─ tap p[27] · 14632 ← see A8
      ├─ tap p[23] · 102 ← see A8
      ├─ tap p[19] · 102 ← see A8
      ├─ tap p[15] · 102 ← see A8
      ├─ tap p[11] · 102 ← see A8
      ├─ tap p[7] · 102 ← see A8
      ├─ tap p[3] · 102 ← see A8
      ├─ frame −1 ← Z1
      │  └─ tap p[170] · 101 ← see A8
      ├─ frame −1 ← Z0 · sum
      │  ├─ tap p[166] · 101 ← see A8
      │  ├─ tap p[162] · 101 ← see A8
      │  ├─ tap p[156] · 101 ← see A8
      │  ├─ tap p[152] · 101 ← see A8
      │  └─ tap p[144] · 101 ← see A8
      └─ tap p[59] · 24193 ← A2 · p[77]
         └─ input L
Output R
└─ frame −1 ← Z5
   └─ tap p[60] · 1 ← B1 · p[72] · sum
      ├─ tap p[57] · 22271 ← B10 · p[157] · sum
      │  ├─ tap p[136] · 357 ← B9 · p[145] · sum
      │  │  ├─ tap p[136] · 357 ← ↩ B9
      │  │  └─ tap p[139] · 58 ← B8 · p[141] · sum
      │  │     ├─ tap p[123] · 131 ← see B7
      │  │     └─ tap p[126] · 19 ← see B6
      │  └─ tap p[139] · 58 ← see B8
      ├─ tap p[53] · 20947 ← see B10
      ├─ tap p[49] · 20936 ← see B10
      ├─ tap p[45] · 18421 ← see B10
      ├─ tap p[41] · 17158 ← see B10
      ├─ tap p[37] · 15895 ← see B10
      ├─ tap p[33] · 14631 ← see B10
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
      ├─ frame −1 ← Z2 · sum
      │  ├─ tap p[164] · 100 ← see B10
      │  ├─ tap p[160] · 100 ← see B10
      │  └─ tap p[154] · 100 ← see B10
      └─ tap p[66] · 24193 ← B2 · p[89]
         └─ input R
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
// Spatial knees of clipped readers. Columns give channel, reader,
// free floor, earlier floor, upward excursion and recovery.
static constexpr SpanContact contact[]={
    {0,12,84},
    {0,13,85},
    {0,14,9,48},
    {0,15,68},
    {0,17,92},
    {0,18,96,-1,61},
    {0,19,45,-1},
    {1,12,84},
    {1,13,85},
    {1,14,9,48},
    {1,15,68},
    {1,17,92},
    {1,18,96,-1,61},
    {1,19,10,45}
};
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{2620,-594}, {2644,-593}, {2644,-581}, {2655,-570}, {2655,-570}, {2768,-422}, {2775,-415}},
    {{2788,-426}, {2836,-369}, {2719,-473}, {2778,-447}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2663936,2663809,2663971,2664030,2663929,2663832,2663973,2664060},
    {2660821,2660672,2660875,2660887,2660817,2660690,2660854,2660912}
},contact,int(std::size(contact))};
static constexpr Spin480Spec spin={45,112,-1,true,{
    {10,0,334,0,false,{
        {8,28320,11122,-1,{{152,92,144,0},{-156,90,152,0}}},
        {12,59885,15481,-1,{{162,88,156,0},{-166,86,162,0}}},
        {18,53172,22406,-1,{{170,84,166,0},{-3,82,170,-1}}},
        {26,35247,11612,-1,{{7,160,3,0},{-11,158,7,0}}},
        {39,19280,11622,-1,{{15,156,11,0},{-19,154,15,0}}},
        {58,8060,14980,-1,{{23,152,19,0},{-27,150,23,0}}},
        {84,20522,9828,-1,{{31,148,27,0},{-35,146,31,0}}},
        {122,792,31208,1,{{39,144,35,0},{-43,142,39,0}}},
        {179,37373,28488,1,{{47,140,43,0},{-51,138,47,0}}},
        {254,65087,7906,1,{{55,136,51,0},{-59,134,55,0}}},
    }},
    {10,4,207,1,true,{
        {8,60113,12966,-1,{{160,89,154,0},{-164,87,160,0}}},
        {12,54468,17529,-1,{{168,85,164,0},{-1,83,168,0}}},
        {18,44179,28294,-1,{{5,161,1,0},{-9,159,5,0}}},
        {26,35247,11612,-1,{{13,157,9,0},{-17,155,13,0}}},
        {39,19280,11622,-1,{{21,153,17,0},{-25,151,21,0}}},
        {58,8248,14947,-1,{{29,149,25,0},{-33,147,29,0}}},
        {84,20572,9555,-1,{{37,145,33,0},{-41,143,37,0}}},
        {122,396,31220,1,{{45,141,41,0},{-49,139,45,0}}},
        {179,36896,29069,1,{{53,137,49,0},{-57,135,53,0}}},
        {254,65024,0,-1,{{63,133,57,0},{-66,131,63,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-49",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=-1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,48,45,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,247,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,250,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,112,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,9,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,0,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,0,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,0,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,87,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(11,0,255,252,"IND INPUT DELAY MS"), Graph, MultiFilter480, {}},
    {dial(9,0,255,134,"MIX WET/DRY MIX"), Graph, MultiFilter480, {}},
    {dial(12,0,63,0,"HPL HIGH PASS L HZ"), Graph, MultiFilter480, {}},
    {dial(13,0,63,0,"HPR HIGH PASS R HZ"), Graph, MultiFilter480, {}},
    {dial(14,0,1,0,"SGN SIGNS 1=POS"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"480-49",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-49","5.9 IN THE PAST",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {24, -44}, {28, 32}, {40, -37}, {44, 1}, {52, 144}, {56, -113},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
