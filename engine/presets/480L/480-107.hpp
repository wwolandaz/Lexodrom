#pragma once
// 480L · 480-107 · 11.7 LARGE RCHRCH
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_107 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.7 LARGE RCHRCH
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 43, WANDER 99, SIZE 38.

Key    Range         Default  Panel label             Handler
   2       0 … 64        50   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       82   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      234   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        38   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        18   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255       18   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          6   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        28   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        20   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        70   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       99   WND WANDER                  Graph · Depth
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
      ├─ tap p[93] · 4630 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 568 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 1862 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 1862 ← ↩ A14
      │  │  │  └─ tap p[207] · 39 ← see A16
      │  │  └─ tap p[207] · 39 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 568 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1729 ← A9 · p[159] · sum
      │     │  ├─ tap p[145] · 722 ← see A8
      │     │  ├─ tap p[130] · 438 ← see A7
      │     │  └─ input L
      │     └─ tap p[192] · 6063 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 2223 ← see A2
      │        ├─ tap p[1] · 9080 ← see A9
      │        ├─ frame −1 ← see Z1
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 2210 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 421 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 3229 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 3229 ← ↩ B15
      │  │  │  └─ tap p[201] · 39 ← see B17
      │  │  └─ tap p[201] · 39 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 421 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 2520 ← B7 · p[133] · sum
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
      │  │  ├─ tap p[249] · 13887 ← see B7
      │  │  ├─ tap p[233] · 1 ← B19 · p[246] · sum
      │  │  │  ├─ tap p[233] · 1 ← ↩ B19
      │  │  │  └─ tap p[230] · 8336 ← see B13
      │  │  └─ tap p[230] · 8336 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 1141 ← see B12
      │  │     ├─ tap p[162] · 19776 ← see B7
      │  │     ├─ tap p[158] · 5782 ← see B7
      │  │     ├─ tap p[132] · 4629 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 6843 ← see B13
      ├─ tap p[19] · 2846 ← see B13
      ├─ tap p[84] · 2017 ← see A17
      ├─ tap p[81] · 557 ← see A14
      ├─ tap p[77] · 3783 ← see A3
      ├─ tap p[73] · 2125 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 2223 ← ↩ A2
      │  ├─ tap p[1] · 9080 ← see A9
      │  ├─ frame −1 ← Z1 · sum
      │  │  ├─ tap p[239] · 7030 ← A12 · p[195] · sum
      │  │  │  ├─ tap p[178] · 1258 ← see A11
      │  │  │  ├─ tap p[168] · 16551 ← see A9
      │  │  │  ├─ tap p[164] · 3883 ← see A9
      │  │  │  ├─ tap p[147] · 4598 ← see B18
      │  │  │  └─ tap p[171] · 1 ← see A10
      │  │  └─ tap p[235] · 1 ← A18 · p[251] · sum
      │  │     ├─ tap p[239] · 7030 ← see A12
      │  │     └─ tap p[235] · 1 ← ↩ A18
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 7030 ← see A12
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 9080 ← see A9
      │     ├─ frame −1 ← see Z1
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 5997 ← see A12
      ├─ tap p[67] · 3629 ← see A12
      ├─ tap p[61] · 212 ← see A12
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[93] · 4630 ← see A17
         ├─ tap p[45] · 2210 ← see B18
         ├─ tap p[41] · 2331 ← see B15
         ├─ tap p[39] · 5440 ← see B3
         ├─ tap p[35] · 1959 ← see B3
         ├─ tap p[33] · 751 ← see B2
         ├─ tap p[27] · 6843 ← see B13
         ├─ tap p[19] · 2846 ← see B13
         ├─ tap p[84] · 2017 ← see A17
         ├─ tap p[81] · 557 ← see A14
         ├─ tap p[77] · 3783 ← see A3
         ├─ tap p[73] · 2125 ← see A2
         ├─ tap p[71] · 5997 ← see A12
         ├─ tap p[67] · 3629 ← see A12
         ├─ tap p[61] · 212 ← see A12
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[88] · 3644 ← see B18
      ├─ tap p[55] · 3762 ← see A17
      ├─ tap p[53] · 174 ← see A17
      ├─ tap p[49] · 5898 ← see A3
      ├─ tap p[43] · 920 ← see A3
      ├─ tap p[37] · 641 ← see A2
      ├─ tap p[31] · 5117 ← see A12
      ├─ tap p[25] · 1833 ← see A12
      ├─ tap p[79] · 485 ← see B18
      ├─ tap p[75] · 712 ← see B15
      ├─ tap p[69] · 4223 ← see B3
      ├─ tap p[65] · 296 ← see B3
      ├─ tap p[63] · 8064 ← see B13
      ├─ tap p[57] · 4078 ← see B13
      ├─ tap p[51] · 664 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[88] · 3644 ← see B18
         ├─ tap p[55] · 3762 ← see A17
         ├─ tap p[53] · 174 ← see A17
         ├─ tap p[49] · 5898 ← see A3
         ├─ tap p[43] · 920 ← see A3
         ├─ tap p[37] · 641 ← see A2
         ├─ tap p[31] · 5117 ← see A12
         ├─ tap p[25] · 1833 ← see A12
         ├─ tap p[79] · 485 ← see B18
         ├─ tap p[75] · 712 ← see B15
         ├─ tap p[69] · 4223 ← see B3
         ├─ tap p[65] · 296 ← see B3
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
├─ tap p[158] · 5782 ← see B7
├─ tap p[132] · 4629 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[162] · 19776 ← see B7
   ├─ tap p[158] · 5782 ← see B7
   ├─ tap p[132] · 4629 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
Branch A11 · p[187]
├─ tap p[178] · 1258 ← ↩ A11
├─ tap p[168] · 16551 ← see A9
├─ tap p[164] · 3883 ← see A9
├─ tap p[147] · 4598 ← see B18
└─ tap p[171] · 1 ← A10 · p[180] · sum
   ├─ tap p[168] · 16551 ← see A9
   ├─ tap p[164] · 3883 ← see A9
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
    {{2493774,2490564},{2493785,2490540},{2493796,2490540},{2493796,2490540},
     {2492291,2490078},{2492291,2490078},{2492298,2490085},
     {2492333,2490074},{2492294,2490081},{2492301,2490077},{2492290,2490077}},
    {{2492016,2490011},{2492085,2490080},{2492291,2490078},{2492291,2490078},{2492291,2490078}}
};
static constexpr Spin480Spec spin={43,99,38,false,{
    {4,0,772,1,false,{
        {128,17952,28987,1,{{211,96,203,20208,-219,227},{227,92,219,20891,-235,241}}},
        {144,9900,35887,1,{{31,154,25,4814},{37,152,31,7398}}},
        {144,9251,36422,-1,{{67,142,61,3040},{71,140,67,5984}}},
        {144,9251,36422,-1,{{43,150,37,10459},{49,148,43,13453}}},
    }},
    {4,2,176,0,true,{
        {128,11318,31560,-1,{{205,98,198,22597,-214,221},{221,94,214,23475,-230,237}}},
        {144,9251,36422,-1,{{27,156,19,5555},{33,154,27,9007}}},
        {144,9900,35887,1,{{57,146,51,3537},{63,144,57,7066}}},
        {144,11627,35928,-1,{{69,141,65,13501},{75,139,69,17002}}},
    }}
},&scanClock};
static constexpr Model movement={"480-107",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,50,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,82,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,234,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,38,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,18,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,18,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,53112,1}, {95,45762,1}, {97,45762,1}, {158,49814,0}, {162,64452,0}, {164,47915,0}, {168,60583,0}, {194,46552,0}, {200,45761,0}, {249,57919,0}
    }},
    {dial(3,0,9,6,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,28,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,20,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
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
    {dial(21,0,255,99,"WND WANDER"), Graph, Depth, {}},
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

static constexpr PanelSpec panel={"480-107",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-107","11.7 LARGE RCHRCH",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults, {
    {42, 36},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
