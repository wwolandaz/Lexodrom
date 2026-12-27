#pragma once
// 480L · 480-118 · 12.8 SM&BRIGHT  R
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_118 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.8 SM&BRIGHT  R
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 43, WANDER 52, SIZE 9.

Key    Range         Default  Panel label             Handler
   2       0 … 64        44   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       40   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      166   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38         9   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        47   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          3   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        32   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        40   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        70   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       52   WND WANDER                  Graph · Depth
   7       0 … 205        0   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        0   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205        0   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205        0   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255        0   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Signal tree at factory settings · from outputs to sources
Random Hall. SPIN sets the rate of weight changes. WANDER moves taps while they are silent.
Memory writes · A = 18, B = 19. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[107] · 1 ← A5 · p[125] · sum
      ├─ tap p[93] · 1118 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 20 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 673 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 673 ← ↩ A14
      │  │  │  └─ tap p[207] · 10 ← see A16
      │  │  └─ tap p[207] · 10 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 20 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1 ← A9 · p[159] · sum
      │     │  ├─ tap p[145] · 185 ← see A8
      │     │  ├─ tap p[130] · 112 ← see A7
      │     │  └─ input L
      │     └─ tap p[192] · 1554 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 570 ← see A2
      │        ├─ tap p[1] · 1983 ← see A9
      │        ├─ frame −1 ← see Z1
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 297 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 225 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 981 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 981 ← ↩ B15
      │  │  │  └─ tap p[201] · 10 ← see B17
      │  │  └─ tap p[201] · 10 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 225 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 214 ← B7 · p[133] · sum
      │     │  ├─ tap p[119] · 153 ← see B6
      │     │  └─ tap p[120] · 3 ← see B10
      │     └─ tap p[186] · 1559 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 565 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 598 ← see B15
      ├─ tap p[39] · 1395 ← see B3
      ├─ tap p[35] · 502 ← see B3
      ├─ tap p[33] · 192 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 565 ← ↩ B2
      │  ├─ frame −1 ← Z2 · sum
      │  │  ├─ tap p[249] · 3278 ← see B7
      │  │  ├─ tap p[233] · 1 ← B19 · p[246] · sum
      │  │  │  ├─ tap p[233] · 1 ← ↩ B19
      │  │  │  └─ tap p[230] · 2138 ← see B13
      │  │  └─ tap p[230] · 2138 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 292 ← see B12
      │  │     ├─ tap p[158] · 1093 ← see B7
      │  │     ├─ tap p[132] · 1117 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 1735 ← see B13
      ├─ tap p[19] · 631 ← see B13
      ├─ tap p[84] · 448 ← see A17
      ├─ tap p[81] · 143 ← see A14
      ├─ tap p[77] · 970 ← see A3
      ├─ tap p[73] · 545 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 570 ← ↩ A2
      │  ├─ tap p[1] · 1983 ← see A9
      │  ├─ frame −1 ← Z1 · sum
      │  │  ├─ tap p[239] · 1803 ← A12 · p[195] · sum
      │  │  │  ├─ tap p[178] · 322 ← see A11
      │  │  │  ├─ tap p[164] · 581 ← see A9
      │  │  │  ├─ tap p[147] · 909 ← see B18
      │  │  │  └─ tap p[171] · 1 ← see A10
      │  │  └─ tap p[235] · 1 ← A18 · p[251] · sum
      │  │     ├─ tap p[239] · 1803 ← see A12
      │  │     └─ tap p[235] · 1 ← ↩ A18
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 1803 ← see A12
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 1983 ← see A9
      │     ├─ frame −1 ← see Z1
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 1539 ← see A12
      ├─ tap p[67] · 871 ← see A12
      ├─ tap p[61] · 240 ← A11 · p[187] · sum
      │  ├─ tap p[178] · 322 ← ↩ A11
      │  ├─ tap p[164] · 581 ← see A9
      │  ├─ tap p[147] · 909 ← see B18
      │  └─ tap p[171] · 1 ← A10 · p[180] · sum
      │     ├─ tap p[164] · 581 ← see A9
      │     ├─ tap p[147] · 909 ← see B18
      │     └─ tap p[171] · 1 ← ↩ A10
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[93] · 1118 ← see A17
         ├─ tap p[45] · 297 ← see B18
         ├─ tap p[41] · 598 ← see B15
         ├─ tap p[39] · 1395 ← see B3
         ├─ tap p[35] · 502 ← see B3
         ├─ tap p[33] · 192 ← see B2
         ├─ tap p[27] · 1735 ← see B13
         ├─ tap p[19] · 631 ← see B13
         ├─ tap p[84] · 448 ← see A17
         ├─ tap p[81] · 143 ← see A14
         ├─ tap p[77] · 970 ← see A3
         ├─ tap p[73] · 545 ← see A2
         ├─ tap p[71] · 1539 ← see A12
         ├─ tap p[67] · 871 ← see A12
         ├─ tap p[61] · 240 ← see A11
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[88] · 665 ← see B18
      ├─ tap p[55] · 895 ← see A17
      ├─ tap p[53] · 668 ← see A14
      ├─ tap p[49] · 1512 ← see A3
      ├─ tap p[43] · 506 ← see A3
      ├─ tap p[37] · 308 ← see A2
      ├─ tap p[31] · 1292 ← see A12
      ├─ tap p[25] · 566 ← see A12
      ├─ tap p[79] · 80 ← see B16
      ├─ tap p[75] · 183 ← see B15
      ├─ tap p[69] · 1022 ← see B3
      ├─ tap p[65] · 491 ← see B2
      ├─ tap p[63] · 2069 ← see B13
      ├─ tap p[57] · 1117 ← see B13
      ├─ tap p[51] · 367 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[88] · 665 ← see B18
         ├─ tap p[55] · 895 ← see A17
         ├─ tap p[53] · 668 ← see A14
         ├─ tap p[49] · 1512 ← see A3
         ├─ tap p[43] · 506 ← see A3
         ├─ tap p[37] · 308 ← see A2
         ├─ tap p[31] · 1292 ← see A12
         ├─ tap p[25] · 566 ← see A12
         ├─ tap p[79] · 80 ← see B16
         ├─ tap p[75] · 183 ← see B15
         ├─ tap p[69] · 1022 ← see B3
         ├─ tap p[65] · 491 ← see B2
         ├─ tap p[63] · 2069 ← see B13
         ├─ tap p[57] · 1117 ← see B13
         ├─ tap p[51] · 367 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch A8 · p[152]
├─ tap p[145] · 185 ← ↩ A8
├─ tap p[130] · 112 ← A7 · p[140] · sum
│  ├─ tap p[130] · 112 ← ↩ A7
│  └─ input L
└─ input L
Branch B6 · p[127]
├─ tap p[119] · 153 ← ↩ B6
└─ tap p[120] · 3 ← B10 · p[154] · sum
   ├─ tap p[139] · 97 ← B9 · p[148] · sum
   │  ├─ tap p[139] · 97 ← ↩ B9
   │  └─ input R
   └─ input R
Branch B12 · p[182]
├─ tap p[173] · 292 ← ↩ B12
├─ tap p[158] · 1093 ← see B7
├─ tap p[132] · 1117 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[158] · 1093 ← see B7
   ├─ tap p[132] · 1117 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2489283,2487059},{2489283,2487059},{2489270,2487070},{2489270,2487046},
     {2489236,2486979},{2488175,2485939},{2488147,2485935},
     {2489232,2486975},{2488143,2485931},{2488174,2485914},{2488163,2485938}},
    {{2488210,2485985},{2488346,2486110},{2488220,2486008},{2488175,2485939},{2488140,2485893}}
};
static constexpr Spin480Spec spin={43,52,9,false,{
    {4,0,896,1,false,{
        {128,17248,29277,1,{{211,96,203,5382,-219,227},{227,92,219,5557,-235,241}}},
        {144,9108,36029,1,{{31,154,25,1436},{37,152,31,2098}}},
        {144,10043,36280,-1,{{67,142,61,981},{71,140,67,1736}}},
        {144,10043,36280,-1,{{43,150,37,2883},{49,148,43,3651}}},
    }},
    {4,2,174,1,false,{
        {128,12022,31384,-1,{{205,98,198,5995,-214,221},{221,94,214,6220,-230,237}}},
        {144,10043,36280,-1,{{27,156,19,1626},{33,154,27,2511}}},
        {144,8712,36029,1,{{57,146,51,1108},{63,144,57,2013}}},
        {144,12419,35735,-1,{{69,141,65,3663},{75,139,69,4561}}},
    }}
},&scanClock};
static constexpr Model movement={"480-118",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,44,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,40,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,166,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,9,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,47,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,47743,1}, {95,45762,1}, {97,45762,1}, {158,46853,0}, {162,50798,0}, {164,46341,0}, {168,49756,0}, {194,45974,0}, {200,45761,0}, {249,49038,0}
    }},
    {dial(3,0,9,3,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,32,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,40,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,70,"DIF DIFFUSION"), Graph, Network480, {
        {122, DiffuserGain, {}, -80},
        {131, DiffuserGain, {}, 160},
        {135, DiffuserGain, {}, -96},
        {144, DiffuserGain, {}, 192},
        {146, DiffuserGain, {}, -96},
        {150, DiffuserGain, {}, -80},
        {151, DiffuserGain, {}, 192},
        {156, DiffuserGain, {}, 160},
    }},
    {dial(19,0,19,0,"MOD MODE"), Graph, RandomMode480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, RandomMix480, {}},
    {dial(8,0,26,0,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,0,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,43,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,52,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,0,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,0,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,0,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,0,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,0,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-118",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-118","12.8 SM&BRIGHT  R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
