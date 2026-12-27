#pragma once
// 480L · 480-48 · 5.8 SUDDEN STOP
// Preset definition. Shared DSP code in algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_48 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.8 SUDDEN STOP
48000 Hz · 2 inputs · 2 outputs · 171 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
├─ NUMBER sets pairs per channel. SLOPE sets pair levels.
├─ SIGNS sets the polarity of the second tap in each pair
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 48, WANDER 254.

Key    Range         Default  Panel label             Handler
   5       0 … 48        48   SPN SPIN RATE           Controller
   2       0 … 255      130   SLP SLOPE               Controller
   3       0 … 255      108   LNG LENGTH MSEC         Graph
   4       0 … 255      254   WAN WANDER              Graph · Depth
   1       0 … 9          9   NUM NUMBER              Controller
   0       0 … 127       26   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26        11   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255       24   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        99   DIF DIFFUSION           Graph · Network480
  11       0 … 255        0   IND INPUT DELAY MS      Graph · MultiFilter480
   9       0 … 255      254   MIX WET/DRY MIX         Graph · MultiFilter480
  12       0 … 63         0   HPL HIGH PASS L HZ      Graph · MultiFilter480
  13       0 … 63         0   HPR HIGH PASS R HZ      Graph · MultiFilter480
  14       0 … 1          0   SGN SIGNS 1=POS         Controller

Signal tree at factory settings · from outputs to sources
Multi-tap delay. Each preset specifies the tap positions and read weights.
Memory writes · A = 8, B = 10. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[61] · 1 ← A1 · p[68] · sum
      ├─ tap p[55] · 11203 ← A8 · p[147] · sum
      │  ├─ tap p[138] · 2405 ← ↩ A8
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
      ├─ tap p[51] · 10657 ← see A8
      ├─ tap p[47] · 10111 ← see A8
      ├─ tap p[43] · 9565 ← see A8
      ├─ tap p[39] · 9020 ← see A8
      ├─ tap p[31] · 7928 ← see A8
      ├─ tap p[27] · 7383 ← see A8
      ├─ tap p[23] · 6837 ← see A8
      ├─ tap p[19] · 6291 ← see A8
      ├─ tap p[15] · 5746 ← see A8
      ├─ tap p[11] · 5200 ← see A8
      ├─ tap p[7] · 8178 ← see A8
      ├─ tap p[3] · 7633 ← see A8
      ├─ frame −1 ← Z1
      │  └─ tap p[170] · 101 ← see A8
      ├─ frame −1 ← Z0 · sum
      │  ├─ tap p[166] · 3017 ← see A8
      │  ├─ tap p[162] · 101 ← see A8
      │  ├─ tap p[156] · 5450 ← see A8
      │  ├─ tap p[152] · 1380 ← see A8
      │  └─ tap p[144] · 4359 ← see A8
      └─ tap p[59] · 1 ← A2 · p[77]
         └─ input L
Output R
└─ frame −1 ← Z5
   └─ tap p[60] · 1 ← B1 · p[72] · sum
      ├─ tap p[63] · 11202 ← B10 · p[157] · sum
      │  ├─ tap p[150] · 2404 ← ↩ B10
      │  ├─ tap p[136] · 357 ← B9 · p[145] · sum
      │  │  ├─ tap p[136] · 357 ← ↩ B9
      │  │  └─ tap p[139] · 58 ← B8 · p[141] · sum
      │  │     ├─ tap p[123] · 131 ← see B7
      │  │     └─ tap p[126] · 19 ← see B6
      │  └─ tap p[139] · 58 ← see B8
      ├─ tap p[57] · 10656 ← see B10
      ├─ tap p[53] · 10110 ← see B10
      ├─ tap p[49] · 13083 ← see B10
      ├─ tap p[45] · 9019 ← see B10
      ├─ tap p[37] · 7927 ← see B10
      ├─ tap p[33] · 7382 ← see B10
      ├─ tap p[29] · 6836 ← see B10
      ├─ tap p[25] · 6290 ← see B10
      ├─ tap p[21] · 9269 ← see B10
      ├─ tap p[17] · 5199 ← see B10
      ├─ tap p[13] · 8177 ← see B10
      ├─ tap p[9] · 7632 ← see B10
      ├─ tap p[5] · 7086 ← see B10
      ├─ tap p[1] · 3016 ← see B10
      ├─ frame −1 ← Z3
      │  └─ tap p[168] · 100 ← see B10
      ├─ frame −1 ← Z2 · sum
      │  ├─ tap p[164] · 1925 ← see B10
      │  ├─ tap p[160] · 100 ← see B10
      │  └─ tap p[154] · 834 ← see B10
      └─ tap p[66] · 1 ← B2 · p[89]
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
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{6626,4649}, {6557,4307}, {6557,4271}, {6557,4271}, {6557,4304}, {6555,4304}, {6529,4300}},
    {{6585,4380}, {6597,4324}, {6551,4313}, {6529,4300}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2667179,2667300,2666991,2667215,2667089,2667032,2667156,2667083},
    {2665396,2665266,2664958,2665406,2665292,2664972,2665386,2665316}
}};
static constexpr Spin480Spec spin={48,254,-1,true,{
    {10,4,174,1,true,{
        {83,2656,21148,1,{{152,92,144,0},{-156,90,152,0}}},
        {83,19390,13604,1,{{162,88,156,0},{-166,86,162,0}}},
        {83,20483,8956,1,{{170,84,166,0},{-3,82,170,-1}}},
        {83,20583,7968,-1,{{7,160,3,0},{-11,158,7,0}}},
        {83,18856,15272,-1,{{15,156,11,0},{-19,154,15,0}}},
        {84,13969,19850,-1,{{23,152,19,0},{-27,150,23,0}}},
        {84,7249,21332,-1,{{31,148,27,0},{-35,146,31,0}}},
        {86,147,22140,-1,{{39,144,35,0},{-43,142,39,0}}},
        {86,4472,21777,1,{{47,140,43,0},{-51,138,47,0}}},
        {87,348,22261,1,{{55,136,51,0},{-59,134,55,0}}},
    }},
    {10,7,24,1,false,{
        {83,19912,11612,1,{{160,89,154,0},{-164,87,160,0}}},
        {83,20765,7296,1,{{168,85,164,0},{-1,83,168,0}}},
        {83,21226,664,-1,{{5,161,1,0},{-9,159,5,0}}},
        {83,20583,7968,-1,{{13,157,9,0},{-17,155,13,0}}},
        {83,18856,15272,-1,{{21,153,17,0},{-25,151,21,0}}},
        {84,13633,19942,-1,{{29,149,25,0},{-33,147,29,0}}},
        {84,6913,21380,-1,{{37,145,33,0},{-41,143,37,0}}},
        {86,147,22151,-1,{{45,141,41,0},{-49,139,45,0}}},
        {86,4472,21777,1,{{53,137,49,0},{-57,135,53,0}}},
        {87,11484,20967,1,{{63,133,57,0},{-66,131,63,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-48",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr int approach[]={3,5,7,9,13,21,144,156};
static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    opts.approach=approach;
    opts.approachCount=std::size(approach);
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,48,48,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,130,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,108,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,254,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,9,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,26,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,11,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,24,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,99,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(9,0,255,254,"MIX WET/DRY MIX"), Graph, MultiFilter480, {}},
    {dial(12,0,63,0,"HPL HIGH PASS L HZ"), Graph, MultiFilter480, {}},
    {dial(13,0,63,0,"HPR HIGH PASS R HZ"), Graph, MultiFilter480, {}},
    {dial(14,0,1,0,"SGN SIGNS 1=POS"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"480-48",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-48","5.8 SUDDEN STOP",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {10, -31}, {28, 53}, {36, 27},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
