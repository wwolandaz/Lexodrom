#pragma once
// 480L · 480-110 · 11.0 AUTO PARK R
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_110 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.0 AUTO PARK R
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 34, WANDER 88, SIZE 38.

Key    Range         Default  Panel label             Handler
   2       0 … 64        53   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255      149   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      255   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        38   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        39   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255       12   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        24   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        32   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        98   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26        17   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26        17   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26        14   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26        14   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        34   SPN SPIN RATE               Graph · Rate
  21       0 … 255       88   WND WANDER                  Graph · Depth
   7       0 … 205       11   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        8   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205       20   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205       24   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255        0   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Signal tree at factory settings · from outputs to sources
Random Hall. SPIN sets the rate of weight changes. WANDER moves taps while they are silent.
Memory writes · A = 18, B = 19. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[107] · 1 ← A5 · p[125] · sum
      ├─ tap p[101] · 1058 ← A9 · p[159] · sum
      │  ├─ tap p[145] · 722 ← A8 · p[152] · sum
      │  │  ├─ tap p[145] · 722 ← ↩ A8
      │  │  ├─ tap p[130] · 438 ← A7 · p[140] · sum
      │  │  │  ├─ tap p[130] · 438 ← ↩ A7
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[130] · 438 ← see A7
      │  └─ input L
      ├─ tap p[93] · 4475 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 529 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 2056 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 2056 ← ↩ A14
      │  │  │  └─ tap p[207] · 39 ← see A16
      │  │  └─ tap p[207] · 39 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 529 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211]
      │     └─ tap p[192] · 6063 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 2223 ← see A2
      │        ├─ tap p[1] · 9078 ← see A9
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[47] · 1922 ← B7 · p[133] · sum
      │  ├─ tap p[119] · 595 ← B6 · p[127] · sum
      │  │  ├─ tap p[119] · 595 ← ↩ B6
      │  │  └─ tap p[120] · 10 ← B10 · p[154] · sum
      │  │     ├─ tap p[139] · 380 ← see B9
      │  │     └─ input R
      │  └─ tap p[120] · 10 ← see B10
      ├─ tap p[45] · 1874 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 1164 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 2822 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 2822 ← ↩ B15
      │  │  │  └─ tap p[201] · 39 ← see B17
      │  │  └─ tap p[201] · 39 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 1164 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205]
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
      │  │  ├─ tap p[249] · 14261 ← see B7
      │  │  └─ tap p[230] · 8336 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 1141 ← see B12
      │  │     ├─ tap p[162] · 19776 ← see B7
      │  │     ├─ tap p[158] · 5523 ← see B7
      │  │     ├─ tap p[132] · 4474 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 6586 ← see B13
      ├─ tap p[19] · 2592 ← see B13
      ├─ tap p[84] · 1862 ← see A17
      ├─ tap p[81] · 557 ← see A14
      ├─ tap p[77] · 3783 ← see A3
      ├─ tap p[73] · 2125 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 2223 ← ↩ A2
      │  ├─ tap p[1] · 9078 ← see A9
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 7030 ← A12 · p[195] · sum
      │  │     ├─ tap p[178] · 1258 ← see A11
      │  │     ├─ tap p[168] · 17133 ← see A9
      │  │     ├─ tap p[164] · 3475 ← see A9
      │  │     ├─ tap p[147] · 4262 ← see B18
      │  │     └─ tap p[171] · 1 ← see A10
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 9078 ← see A9
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 5997 ← see A12
      ├─ tap p[67] · 3431 ← see A12
      ├─ tap p[61] · 1069 ← A11 · p[187] · sum
      │  ├─ tap p[178] · 1258 ← ↩ A11
      │  ├─ tap p[168] · 17133 ← see A9
      │  ├─ tap p[164] · 3475 ← see A9
      │  ├─ tap p[147] · 4262 ← see B18
      │  └─ tap p[171] · 1 ← A10 · p[180] · sum
      │     ├─ tap p[168] · 17133 ← see A9
      │     ├─ tap p[164] · 3475 ← see A9
      │     ├─ tap p[147] · 4262 ← see B18
      │     └─ tap p[171] · 1 ← ↩ A10
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[101] · 1058 ← see A9
         ├─ tap p[93] · 4475 ← see A17
         ├─ tap p[47] · 1922 ← see B7
         ├─ tap p[45] · 1874 ← see B18
         ├─ tap p[41] · 2331 ← see B15
         ├─ tap p[39] · 5440 ← see B3
         ├─ tap p[35] · 1959 ← see B3
         ├─ tap p[33] · 751 ← see B2
         ├─ tap p[27] · 6586 ← see B13
         ├─ tap p[19] · 2592 ← see B13
         ├─ tap p[84] · 1862 ← see A17
         ├─ tap p[81] · 557 ← see A14
         ├─ tap p[77] · 3783 ← see A3
         ├─ tap p[73] · 2125 ← see A2
         ├─ tap p[71] · 5997 ← see A12
         ├─ tap p[67] · 3431 ← see A12
         ├─ tap p[61] · 1069 ← see A11
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[91] · 770 ← see B7
      ├─ tap p[88] · 3308 ← see B18
      ├─ tap p[59] · 2306 ← see A9
      ├─ tap p[55] · 3607 ← see A17
      ├─ tap p[53] · 19 ← see A17
      ├─ tap p[49] · 5898 ← see A3
      ├─ tap p[43] · 1256 ← see A3
      ├─ tap p[37] · 1067 ← see A2
      ├─ tap p[31] · 4860 ← see A12
      ├─ tap p[25] · 1734 ← see A12
      ├─ tap p[79] · 149 ← see B18
      ├─ tap p[75] · 712 ← see B15
      ├─ tap p[69] · 4025 ← see B3
      ├─ tap p[65] · 716 ← see B3
      ├─ tap p[63] · 8064 ← see B13
      ├─ tap p[57] · 4233 ← see B13
      ├─ tap p[51] · 858 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[91] · 770 ← see B7
         ├─ tap p[88] · 3308 ← see B18
         ├─ tap p[59] · 2306 ← see A9
         ├─ tap p[55] · 3607 ← see A17
         ├─ tap p[53] · 19 ← see A17
         ├─ tap p[49] · 5898 ← see A3
         ├─ tap p[43] · 1256 ← see A3
         ├─ tap p[37] · 1067 ← see A2
         ├─ tap p[31] · 4860 ← see A12
         ├─ tap p[25] · 1734 ← see A12
         ├─ tap p[79] · 149 ← see B18
         ├─ tap p[75] · 712 ← see B15
         ├─ tap p[69] · 4025 ← see B3
         ├─ tap p[65] · 716 ← see B3
         ├─ tap p[63] · 8064 ← see B13
         ├─ tap p[57] · 4233 ← see B13
         ├─ tap p[51] · 858 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch B9 · p[148]
├─ tap p[139] · 380 ← ↩ B9
└─ input R
Branch B12 · p[182]
├─ tap p[173] · 1141 ← ↩ B12
├─ tap p[162] · 19776 ← see B7
├─ tap p[158] · 5523 ← see B7
├─ tap p[132] · 4474 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[162] · 19776 ← see B7
   ├─ tap p[158] · 5523 ← see B7
   ├─ tap p[132] · 4474 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2493547,2490328},{2493534,2490328},{2493534,2490339},{2493545,2490304},
     {2493545,2490326},{2493545,2490326},{2493646,2490469},
     {2493541,2490322},{2493548,2490329},{2493649,2490461},{2493544,2490325}},
    {{2493682,2490441},{2493602,2490361},{2493716,2490521},{2493545,2490326},{2493545,2490326}}
};
static constexpr Spin480Spec spin={34,88,38,false,{
    {4,2,101,1,true,{
        {128,8821,32076,-1,{{211,96,203,20208,-219,227},{227,92,219,20891,-235,241}}},
        {144,21351,32318,-1,{{31,154,25,4814},{37,152,31,7398}}},
        {144,34428,15660,-1,{{67,142,61,3040},{71,140,67,5984}}},
        {144,34484,15480,-1,{{43,150,37,10459},{49,148,43,13453}}},
    }},
    {4,1,251,1,true,{
        {128,31231,11680,-1,{{205,98,198,22597,-214,221},{221,94,214,23475,-230,237}}},
        {144,34484,15480,-1,{{27,156,19,5555},{33,154,27,9007}}},
        {144,21711,32144,-1,{{57,146,51,3537},{63,144,57,7066}}},
        {144,35102,13320,-1,{{69,141,65,13501},{75,139,69,17002}}},
    }}
},&scanClock};
static constexpr Model movement={"480-110",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,53,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,149,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,255,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,38,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,39,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,12,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,53686,1}, {95,45762,1}, {97,45762,1}, {158,50131,0}, {164,48083,0}, {168,61741,0}, {194,46614,0}, {200,45761,0}, {249,58869,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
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
    {dial(8,0,26,17,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,17,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,14,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,14,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,88,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,11,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,8,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,20,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,24,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,0,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-110",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-110","11.0 AUTO PARK R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
