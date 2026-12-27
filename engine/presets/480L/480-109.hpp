#pragma once
// 480L · 480-109 · 11.9 JAZZ RHALL
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_109 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.9 JAZZ RHALL
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 38, WANDER 74, SIZE 23.

Key    Range         Default  Panel label             Handler
   2       0 … 64        40   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       34   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      172   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        23   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        52   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          5   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        24   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        32   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        98   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        38   SPN SPIN RATE               Graph · Rate
  21       0 … 255       74   WND WANDER                  Graph · Depth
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
      ├─ tap p[93] · 2814 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 9 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 1522 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 1522 ← ↩ A14
      │  │  │  └─ tap p[207] · 24 ← see A16
      │  │  └─ tap p[207] · 24 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 9 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1 ← A9 · p[159] · sum
      │     │  ├─ tap p[145] · 444 ← see A8
      │     │  ├─ tap p[130] · 270 ← see A7
      │     │  └─ input L
      │     └─ tap p[192] · 3731 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 1368 ← see A2
      │        ├─ tap p[1] · 3763 ← see A9
      │        ├─ frame −1 ← see Z1
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 1211 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 248 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 2148 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 2148 ← ↩ B15
      │  │  │  └─ tap p[201] · 24 ← see B17
      │  │  └─ tap p[201] · 24 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 248 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 405 ← B7 · p[133] · sum
      │     │  ├─ tap p[119] · 367 ← see B6
      │     │  └─ tap p[120] · 6 ← see B10
      │     └─ tap p[186] · 3743 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 1356 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 1435 ← see B15
      ├─ tap p[39] · 3348 ← see B3
      ├─ tap p[35] · 1206 ← see B3
      ├─ tap p[33] · 462 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 1356 ← ↩ B2
      │  ├─ frame −1 ← Z2 · sum
      │  │  ├─ tap p[249] · 6222 ← see B7
      │  │  ├─ tap p[233] · 1 ← B19 · p[246] · sum
      │  │  │  ├─ tap p[233] · 1 ← ↩ B19
      │  │  │  └─ tap p[230] · 5130 ← see B13
      │  │  └─ tap p[230] · 5130 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 702 ← see B12
      │  │     ├─ tap p[158] · 2075 ← see B7
      │  │     ├─ tap p[132] · 2813 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 4152 ← see B13
      ├─ tap p[19] · 1740 ← see B13
      ├─ tap p[84] · 1206 ← see A17
      ├─ tap p[81] · 343 ← see A14
      ├─ tap p[77] · 2328 ← see A3
      ├─ tap p[73] · 1308 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 1368 ← ↩ A2
      │  ├─ tap p[1] · 3763 ← see A9
      │  ├─ frame −1 ← Z1 · sum
      │  │  ├─ tap p[239] · 4326 ← A12 · p[195] · sum
      │  │  │  ├─ tap p[178] · 774 ← see A11
      │  │  │  ├─ tap p[164] · 1103 ← see A9
      │  │  │  ├─ tap p[147] · 2680 ← see B18
      │  │  │  └─ tap p[171] · 1 ← see A10
      │  │  └─ tap p[235] · 1 ← A18 · p[251] · sum
      │  │     ├─ tap p[239] · 4326 ← see A12
      │  │     └─ tap p[235] · 1 ← ↩ A18
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 4326 ← see A12
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 3763 ← see A9
      │     ├─ frame −1 ← see Z1
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 3691 ← see A12
      ├─ tap p[67] · 2205 ← see A12
      ├─ tap p[61] · 301 ← see A12
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[93] · 2814 ← see A17
         ├─ tap p[45] · 1211 ← see B18
         ├─ tap p[41] · 1435 ← see B15
         ├─ tap p[39] · 3348 ← see B3
         ├─ tap p[35] · 1206 ← see B3
         ├─ tap p[33] · 462 ← see B2
         ├─ tap p[27] · 4152 ← see B13
         ├─ tap p[19] · 1740 ← see B13
         ├─ tap p[84] · 1206 ← see A17
         ├─ tap p[81] · 343 ← see A14
         ├─ tap p[77] · 2328 ← see A3
         ├─ tap p[73] · 1308 ← see A2
         ├─ tap p[71] · 3691 ← see A12
         ├─ tap p[67] · 2205 ← see A12
         ├─ tap p[61] · 301 ← see A12
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[88] · 2093 ← see B18
      ├─ tap p[55] · 2280 ← see A17
      ├─ tap p[53] · 72 ← see A17
      ├─ tap p[49] · 3630 ← see A3
      ├─ tap p[43] · 716 ← see A3
      ├─ tap p[37] · 246 ← see A2
      ├─ tap p[31] · 3090 ← see A12
      ├─ tap p[25] · 1212 ← see A12
      ├─ tap p[79] · 149 ← see B18
      ├─ tap p[75] · 439 ← see B15
      ├─ tap p[69] · 2570 ← see B3
      ├─ tap p[65] · 24 ← see B3
      ├─ tap p[63] · 4963 ← see B13
      ├─ tap p[57] · 2546 ← see B13
      ├─ tap p[51] · 785 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[88] · 2093 ← see B18
         ├─ tap p[55] · 2280 ← see A17
         ├─ tap p[53] · 72 ← see A17
         ├─ tap p[49] · 3630 ← see A3
         ├─ tap p[43] · 716 ← see A3
         ├─ tap p[37] · 246 ← see A2
         ├─ tap p[31] · 3090 ← see A12
         ├─ tap p[25] · 1212 ← see A12
         ├─ tap p[79] · 149 ← see B18
         ├─ tap p[75] · 439 ← see B15
         ├─ tap p[69] · 2570 ← see B3
         ├─ tap p[65] · 24 ← see B3
         ├─ tap p[63] · 4963 ← see B13
         ├─ tap p[57] · 2546 ← see B13
         ├─ tap p[51] · 785 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch A8 · p[152]
├─ tap p[145] · 444 ← ↩ A8
├─ tap p[130] · 270 ← A7 · p[140] · sum
│  ├─ tap p[130] · 270 ← ↩ A7
│  └─ input L
└─ input L
Branch B6 · p[127]
├─ tap p[119] · 367 ← ↩ B6
└─ tap p[120] · 6 ← B10 · p[154] · sum
   ├─ tap p[139] · 234 ← B9 · p[148] · sum
   │  ├─ tap p[139] · 234 ← ↩ B9
   │  └─ input R
   └─ input R
Branch B12 · p[182]
├─ tap p[173] · 702 ← ↩ B12
├─ tap p[158] · 2075 ← see B7
├─ tap p[132] · 2813 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[158] · 2075 ← see B7
   ├─ tap p[132] · 2813 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
Branch A11 · p[187]
├─ tap p[178] · 774 ← ↩ A11
├─ tap p[164] · 1103 ← see A9
├─ tap p[147] · 2680 ← see B18
└─ tap p[171] · 1 ← A10 · p[180] · sum
   ├─ tap p[164] · 1103 ← see A9
   ├─ tap p[147] · 2680 ← see B18
   └─ tap p[171] · 1 ← ↩ A10
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2489382,2487408},{2489382,2487419},{2489393,2487419},{2489404,2487441},
     {2489217,2487219},{2489228,2487230},{2489224,2487237},
     {2489224,2487226},{2489231,2487233},{2489227,2487240},{2489216,2487229}},
    {{2489248,2487261},{2489224,2487226},{2489248,2487261},{2489224,2487226},{2489224,2487226}}
};
static constexpr Spin480Spec spin={38,74,23,false,{
    {4,3,298,1,false,{
        {128,29750,16477,1,{{211,96,203,12540,-219,227},{227,92,219,12960,-235,241}}},
        {144,26460,29298,1,{{31,154,25,3067},{37,152,31,4657}}},
        {144,7056,36343,1,{{67,142,61,1975},{71,140,67,3787}}},
        {144,6804,36343,1,{{43,150,37,6541},{49,148,43,8383}}},
    }},
    {4,1,491,1,false,{
        {128,3808,32569,1,{{205,98,198,14010,-214,221},{221,94,214,14550,-230,237}}},
        {144,6552,36378,1,{{27,156,19,3523},{33,154,27,5647}}},
        {144,25956,29620,1,{{57,146,51,2281},{63,144,57,4453}}},
        {144,4536,36630,1,{{69,141,65,8413},{75,139,69,10567}}},
    }}
},&scanClock};
static constexpr Model movement={"480-109",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,40,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,34,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,172,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,23,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,52,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,49523,1}, {95,45762,1}, {97,45762,1}, {158,47835,0}, {162,55325,0}, {164,46863,0}, {168,53346,0}, {194,46165,0}, {200,45761,0}, {249,51982,0}
    }},
    {dial(3,0,9,5,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,24,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,32,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,98,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(20,0,48,38,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,74,"WND WANDER"), Graph, Depth, {}},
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

static constexpr PanelSpec panel={"480-109",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-109","11.9 JAZZ RHALL",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
