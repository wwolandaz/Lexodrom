#pragma once
// 480L · 480-131 · 14.1 CAR INTERIOR
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_131 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 14.1 CAR INTERIOR
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 20, WANDER 104, SIZE 0.

Key    Range         Default  Panel label             Handler
   2       0 … 64        10   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       26   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255        0   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38         0   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        51   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          2   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        59   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        44   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99         0   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        20   SPN SPIN RATE               Graph · Rate
  21       0 … 255      104   WND WANDER                  Graph · Depth
   7       0 … 205        1   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        2   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205        2   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205        3   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255       41   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Signal tree at factory settings · from outputs to sources
Random Hall. SPIN sets the rate of weight changes. WANDER moves taps while they are silent.
Memory writes · A = 18, B = 19. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[107] · 1 ← A5 · p[125] · sum
      ├─ tap p[93] · 112 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 18 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 52 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 52 ← ↩ A14
      │  │  │  └─ tap p[207] · 1 ← see A16
      │  │  └─ tap p[207] · 1 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 18 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1 ← A9 · p[159]
      │     │  └─ tap p[145] · 19 ← see A8
      │     └─ tap p[192] · 154 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 57 ← see A2
      │        ├─ frame −1 ← see Z1
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 45 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 23 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 83 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 83 ← ↩ B15
      │  │  │  └─ tap p[201] · 1 ← see B17
      │  │  └─ tap p[201] · 1 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 23 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 87 ← B7 · p[133]
      │     │  └─ tap p[119] · 16 ← see B6
      │     └─ tap p[186] · 155 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 57 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 60 ← see B15
      ├─ tap p[39] · 139 ← see B3
      ├─ tap p[35] · 50 ← see B3
      ├─ tap p[33] · 19 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 57 ← ↩ B2
      │  ├─ frame −1 ← Z2 · sum
      │  │  ├─ tap p[233] · 1 ← B19 · p[246] · sum
      │  │  │  ├─ tap p[233] · 1 ← ↩ B19
      │  │  │  └─ tap p[230] · 214 ← see B13
      │  │  └─ tap p[230] · 214 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 29 ← see B12
      │  │     ├─ tap p[158] · 444 ← see B7
      │  │     ├─ tap p[132] · 111 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 164 ← see B13
      ├─ tap p[19] · 75 ← see B13
      ├─ tap p[84] · 45 ← see A17
      ├─ tap p[81] · 15 ← see A14
      ├─ tap p[77] · 97 ← see A3
      ├─ tap p[73] · 54 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 57 ← ↩ A2
      │  ├─ frame −1 ← Z1 · sum
      │  │  ├─ tap p[239] · 181 ← A12 · p[195] · sum
      │  │  │  ├─ tap p[178] · 32 ← see A11
      │  │  │  ├─ tap p[164] · 236 ← see A9
      │  │  │  ├─ tap p[147] · 105 ← see B18
      │  │  │  └─ tap p[171] · 1 ← see A10
      │  │  └─ tap p[235] · 1 ← A18 · p[251] · sum
      │  │     ├─ tap p[239] · 181 ← see A12
      │  │     └─ tap p[235] · 1 ← ↩ A18
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 181 ← see A12
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ frame −1 ← see Z1
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 155 ← see A12
      ├─ tap p[67] · 83 ← see A12
      ├─ tap p[61] · 8 ← see A12
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[93] · 112 ← see A17
         ├─ tap p[45] · 45 ← see B18
         ├─ tap p[41] · 60 ← see B15
         ├─ tap p[39] · 139 ← see B3
         ├─ tap p[35] · 50 ← see B3
         ├─ tap p[33] · 19 ← see B2
         ├─ tap p[27] · 164 ← see B13
         ├─ tap p[19] · 75 ← see B13
         ├─ tap p[84] · 45 ← see A17
         ├─ tap p[81] · 15 ← see A14
         ├─ tap p[77] · 97 ← see A3
         ├─ tap p[73] · 54 ← see A2
         ├─ tap p[71] · 155 ← see A12
         ├─ tap p[67] · 83 ← see A12
         ├─ tap p[61] · 8 ← see A12
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[88] · 82 ← see B18
      ├─ tap p[55] · 90 ← see A17
      ├─ tap p[53] · 16 ← see A15
      ├─ tap p[49] · 151 ← see A3
      ├─ tap p[43] · 36 ← see A3
      ├─ tap p[37] · 16 ← see A2
      ├─ tap p[31] · 119 ← see A12
      ├─ tap p[25] · 84 ← see A12
      ├─ tap p[79] · 1 ← see B18
      ├─ tap p[75] · 19 ← see B15
      ├─ tap p[69] · 97 ← see B3
      ├─ tap p[65] · 7 ← see B3
      ├─ tap p[63] · 208 ← see B13
      ├─ tap p[57] · 114 ← see B13
      ├─ tap p[51] · 22 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[88] · 82 ← see B18
         ├─ tap p[55] · 90 ← see A17
         ├─ tap p[53] · 16 ← see A15
         ├─ tap p[49] · 151 ← see A3
         ├─ tap p[43] · 36 ← see A3
         ├─ tap p[37] · 16 ← see A2
         ├─ tap p[31] · 119 ← see A12
         ├─ tap p[25] · 84 ← see A12
         ├─ tap p[79] · 1 ← see B18
         ├─ tap p[75] · 19 ← see B15
         ├─ tap p[69] · 97 ← see B3
         ├─ tap p[65] · 7 ← see B3
         ├─ tap p[63] · 208 ← see B13
         ├─ tap p[57] · 114 ← see B13
         ├─ tap p[51] · 22 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch A8 · p[152]
└─ tap p[130] · 11 ← A7 · p[140]
   └─ input L
Branch B6 · p[127]
└─ tap p[120] · 1 ← B10 · p[154]
   └─ tap p[139] · 9 ← B9 · p[148]
      └─ input R
Branch B12 · p[182]
├─ tap p[173] · 29 ← ↩ B12
├─ tap p[158] · 444 ← see B7
├─ tap p[132] · 111 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[158] · 444 ← see B7
   ├─ tap p[132] · 111 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
Branch A11 · p[187]
├─ tap p[178] · 32 ← ↩ A11
├─ tap p[164] · 236 ← see A9
├─ tap p[147] · 105 ← see B18
└─ tap p[171] · 1 ← A10 · p[180] · sum
   ├─ tap p[164] · 236 ← see A9
   ├─ tap p[147] · 105 ← see B18
   └─ tap p[171] · 1 ← ↩ A10
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2481813,2479833},{2481813,2479833},{2481824,2479855},{2481800,2479820},
     {2481579,2479564},{2481579,2479575},{2481586,2479571},
     {2481575,2479595},{2481571,2479578},{2481565,2479574},{2481578,2479598}},
    {{2481904,2479935},{2481824,2479855},{2481904,2479935},{2481824,2479855},{2481824,2479855}}
};
static constexpr Spin480Spec spin={20,104,0,false,{
    {4,3,133,1,false,{
        {128,15792,30154,1,{{211,96,203,781,-219,227},{227,92,219,798,-235,241}}},
        {144,5454,36587,1,{{31,154,25,387},{37,152,31,453}}},
        {144,14024,36982,-1,{{67,142,61,342},{71,140,67,417}}},
        {144,14078,36982,-1,{{43,150,37,532},{49,148,43,609}}},
    }},
    {4,3,604,1,false,{
        {128,14140,32904,-1,{{205,98,198,842,-214,221},{221,94,214,865,-230,237}}},
        {144,13970,36996,-1,{{27,156,19,406},{33,154,27,495}}},
        {144,5508,36582,1,{{57,146,51,354},{63,144,57,445}}},
        {144,15932,36960,-1,{{69,141,65,610},{75,139,69,700}}},
    }}
},&scanClock};
static constexpr Model movement={"480-131",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,10,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,26,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,0,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,51,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,46565,1}, {95,45762,1}, {97,45762,1}, {158,46204,0}, {162,47805,0}, {164,45996,0}, {168,47382,0}, {194,45847,0}, {200,45761,0}, {249,47090,0}
    }},
    {dial(3,0,9,2,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,59,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,44,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,0,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(20,0,48,20,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,104,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,1,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,2,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,2,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,3,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,41,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-131",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-131","14.1 CAR INTERIOR",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
