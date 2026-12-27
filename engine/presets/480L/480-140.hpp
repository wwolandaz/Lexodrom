#pragma once
// 480L · 480-140 · 14.0 REVERB  TAIL
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_140 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 14.0 REVERB  TAIL
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 44, WANDER 148, SIZE 38.

Key    Range         Default  Panel label             Handler
   2       0 … 64        62   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255      101   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      246   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        38   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        29   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          5   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92         8   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        37   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        51   DIF DIFFUSION               Graph · Network480
  19       0 … 19        19   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        44   SPN SPIN RATE               Graph · Rate
  21       0 … 255      148   WND WANDER                  Graph · Depth
   7       0 … 205        0   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        0   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205        0   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205        0   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255      128   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Signal tree at factory settings · from outputs to sources
Random Hall. SPIN sets the rate of weight changes. WANDER moves taps while they are silent.
Memory writes · A = 18, B = 19. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[107] · 1 ← A5 · p[125] · sum
      ├─ tap p[93] · 4630 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 568 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 1862 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 1862 ← ↩ A14
      │  │  │  └─ tap p[207] · 39 ← see A16
      │  │  └─ tap p[207] · 39 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 568 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1 ← A9 · p[159] · sum
      │     │  ├─ tap p[145] · 722 ← see A8
      │     │  ├─ tap p[130] · 438 ← see A7
      │     │  └─ input L
      │     └─ tap p[192] · 6063 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 2223 ← see A2
      │        ├─ tap p[1] · 7868 ← see A9
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 2210 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 167 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 3483 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 3483 ← ↩ B15
      │  │  │  └─ tap p[201] · 39 ← see B17
      │  │  └─ tap p[201] · 39 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 167 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 848 ← B7 · p[133] · sum
      │     │  ├─ tap p[119] · 595 ← see B6
      │     │  └─ tap p[120] · 10 ← see B10
      │     └─ tap p[186] · 6083 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 2204 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 2331 ← see B15
      ├─ tap p[39] · 5440 ← see B3
      ├─ tap p[35] · 1959 ← see B3
      ├─ tap p[33] · 751 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 2204 ← ↩ B2
      │  ├─ frame −1 ← Z2 · sum
      │  │  ├─ tap p[249] · 13014 ← see B7
      │  │  └─ tap p[230] · 8336 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 1141 ← see B12
      │  │     ├─ tap p[162] · 19776 ← see B7
      │  │     ├─ tap p[158] · 4339 ← see B7
      │  │     ├─ tap p[132] · 4629 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 6843 ← see B13
      ├─ tap p[19] · 2691 ← see B13
      ├─ tap p[84] · 2017 ← see A17
      ├─ tap p[81] · 557 ← see A14
      ├─ tap p[77] · 3783 ← see A3
      ├─ tap p[73] · 2125 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 2223 ← ↩ A2
      │  ├─ tap p[1] · 7868 ← see A9
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 7030 ← A12 · p[195] · sum
      │  │     ├─ tap p[178] · 1258 ← see A11
      │  │     ├─ tap p[168] · 15865 ← see A9
      │  │     ├─ tap p[164] · 2306 ← see A9
      │  │     ├─ tap p[147] · 4598 ← see B18
      │  │     └─ tap p[171] · 1 ← see A10
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 7868 ← see A9
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 5997 ← see A12
      ├─ tap p[67] · 3629 ← see A12
      ├─ tap p[61] · 899 ← see A12
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[93] · 4630 ← see A17
         ├─ tap p[45] · 2210 ← see B18
         ├─ tap p[41] · 2331 ← see B15
         ├─ tap p[39] · 5440 ← see B3
         ├─ tap p[35] · 1959 ← see B3
         ├─ tap p[33] · 751 ← see B2
         ├─ tap p[27] · 6843 ← see B13
         ├─ tap p[19] · 2691 ← see B13
         ├─ tap p[84] · 2017 ← see A17
         ├─ tap p[81] · 557 ← see A14
         ├─ tap p[77] · 3783 ← see A3
         ├─ tap p[73] · 2125 ← see A2
         ├─ tap p[71] · 5997 ← see A12
         ├─ tap p[67] · 3629 ← see A12
         ├─ tap p[61] · 899 ← see A12
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[88] · 3644 ← see B18
      ├─ tap p[55] · 3762 ← see A17
      ├─ tap p[53] · 174 ← see A17
      ├─ tap p[49] · 5898 ← see A3
      ├─ tap p[43] · 920 ← see A3
      ├─ tap p[37] · 895 ← see A2
      ├─ tap p[31] · 5117 ← see A12
      ├─ tap p[25] · 1833 ← see A12
      ├─ tap p[79] · 485 ← see B18
      ├─ tap p[75] · 712 ← see B15
      ├─ tap p[69] · 4223 ← see B3
      ├─ tap p[65] · 553 ← see B3
      ├─ tap p[63] · 8064 ← see B13
      ├─ tap p[57] · 4078 ← see B13
      ├─ tap p[51] · 664 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[88] · 3644 ← see B18
         ├─ tap p[55] · 3762 ← see A17
         ├─ tap p[53] · 174 ← see A17
         ├─ tap p[49] · 5898 ← see A3
         ├─ tap p[43] · 920 ← see A3
         ├─ tap p[37] · 895 ← see A2
         ├─ tap p[31] · 5117 ← see A12
         ├─ tap p[25] · 1833 ← see A12
         ├─ tap p[79] · 485 ← see B18
         ├─ tap p[75] · 712 ← see B15
         ├─ tap p[69] · 4223 ← see B3
         ├─ tap p[65] · 553 ← see B3
         ├─ tap p[63] · 8064 ← see B13
         ├─ tap p[57] · 4078 ← see B13
         ├─ tap p[51] · 664 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch A8 · p[152]
├─ tap p[145] · 722 ← ↩ A8
├─ tap p[130] · 438 ← A7 · p[140] · sum
│  ├─ tap p[130] · 438 ← ↩ A7
│  └─ input L
└─ input L
Branch B6 · p[127]
├─ tap p[119] · 595 ← ↩ B6
└─ tap p[120] · 10 ← B10 · p[154] · sum
   ├─ tap p[139] · 380 ← B9 · p[148] · sum
   │  ├─ tap p[139] · 380 ← ↩ B9
   │  └─ input R
   └─ input R
Branch B12 · p[182]
├─ tap p[173] · 1141 ← ↩ B12
├─ tap p[162] · 19776 ← see B7
├─ tap p[158] · 4339 ← see B7
├─ tap p[132] · 4629 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[162] · 19776 ← see B7
   ├─ tap p[158] · 4339 ← see B7
   ├─ tap p[132] · 4629 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
Branch A11 · p[187]
├─ tap p[178] · 1258 ← ↩ A11
├─ tap p[168] · 15865 ← see A9
├─ tap p[164] · 2306 ← see A9
├─ tap p[147] · 4598 ← see B18
└─ tap p[171] · 1 ← A10 · p[180] · sum
   ├─ tap p[168] · 15865 ← see A9
   ├─ tap p[164] · 2306 ← see A9
   ├─ tap p[147] · 4598 ← see B18
   └─ tap p[171] · 1 ← ↩ A10
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2494189,2490991},{2494200,2490991},{2494200,2490991},{2494211,2490967},
     {2494222,2490978},{2494187,2490989},{2493551,2490329},
     {2494218,2490963},{2494190,2490992},{2493565,2490332},{2494221,2490977}},
    {{2493681,2490459},{2493590,2490368},{2493715,2490528},{2494187,2490989},{2494187,2490989}}
};
static constexpr Spin480Spec spin={44,148,38,false,{
    {4,0,114,0,false,{
        {128,31794,10809,1,{{211,96,203,20208,-219,227},{227,92,219,20891,-235,241}}},
        {144,31915,22091,1,{{31,154,25,4814},{37,152,31,7398}}},
        {144,14688,34740,1,{{67,142,61,3040},{71,140,67,5984}}},
        {144,14688,34740,1,{{43,150,37,10459},{49,148,43,13453}}},
    }},
    {4,0,405,1,false,{
        {128,9600,31641,1,{{205,98,198,22597,-214,221},{221,94,214,23475,-230,237}}},
        {144,14256,34855,1,{{27,156,19,5555},{33,154,27,9007}}},
        {144,31705,22523,1,{{57,146,51,3537},{63,144,57,7066}}},
        {144,12528,35315,1,{{69,141,65,13501},{75,139,69,17002}}},
    }}
},&scanClock};
static constexpr Model movement={"480-140",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,62,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,101,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,246,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,38,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,29,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,53628,1}, {95,45762,1}, {97,45762,1}, {158,50099,0}, {164,48066,0}, {168,61625,0}, {194,46608,0}, {200,45761,0}, {249,58774,0}
    }},
    {dial(3,0,9,5,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,8,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,37,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,51,"DIF DIFFUSION"), Graph, Network480, {
        {122, DiffuserGain, {}, -80},
        {131, DiffuserGain, {}, 160},
        {135, DiffuserGain, {}, -96},
        {144, DiffuserGain, {}, 192},
        {146, DiffuserGain, {}, -96},
        {150, DiffuserGain, {}, -80},
        {151, DiffuserGain, {}, 192},
        {156, DiffuserGain, {}, 160},
    }},
    {dial(19,0,19,19,"MOD MODE"), Graph, RandomMode480, {}},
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
    {dial(20,0,48,44,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,148,"WND WANDER"), Graph, Depth, {}},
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
    {dial(24,0,255,128,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-140",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-140","14.0 REVERB  TAIL",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
