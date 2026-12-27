#pragma once
// 480L · 480-106 · 11.6 SM RHALL+STG
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_106 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.6 SM RHALL+STG
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 43, WANDER 74, SIZE 24.

Key    Range         Default  Panel label             Handler
   2       0 … 64        36   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       92   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255       83   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        24   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        29   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        16   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        27   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        65   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26        16   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26        16   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26        17   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26        17   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       74   WND WANDER                  Graph · Depth
   7       0 … 205        4   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        6   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205       22   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205       18   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255        0   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Signal tree at factory settings · from outputs to sources
Random Hall. SPIN sets the rate of weight changes. WANDER moves taps while they are silent.
Memory writes · A = 18, B = 19. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[107] · 1 ← A5 · p[125] · sum
      ├─ tap p[101] · 386 ← A9 · p[159] · sum
      │  ├─ tap p[145] · 463 ← A8 · p[152] · sum
      │  │  ├─ tap p[145] · 463 ← ↩ A8
      │  │  ├─ tap p[130] · 281 ← A7 · p[140] · sum
      │  │  │  ├─ tap p[130] · 281 ← ↩ A7
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[130] · 281 ← see A7
      │  └─ input L
      ├─ tap p[93] · 3080 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 322 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 1124 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 1124 ← ↩ A14
      │  │  │  └─ tap p[207] · 25 ← see A16
      │  │  └─ tap p[207] · 25 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 322 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1 ← see A9
      │     └─ tap p[192] · 3886 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 1425 ← see A2
      │        ├─ tap p[1] · 2270 ← see A9
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[47] · 2114 ← B7 · p[133] · sum
      │  ├─ tap p[119] · 382 ← B6 · p[127] · sum
      │  │  ├─ tap p[119] · 382 ← ↩ B6
      │  │  └─ tap p[120] · 7 ← B10 · p[154] · sum
      │  │     ├─ tap p[139] · 243 ← see B9
      │  │     └─ input R
      │  └─ tap p[120] · 7 ← see B10
      ├─ tap p[45] · 919 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 607 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 2231 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 2231 ← ↩ B15
      │  │  │  └─ tap p[201] · 25 ← see B17
      │  │  └─ tap p[201] · 25 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 607 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 245 ← see B7
      │     └─ tap p[186] · 3899 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 1413 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 1494 ← see B15
      ├─ tap p[39] · 3487 ← see B3
      ├─ tap p[35] · 1256 ← see B3
      ├─ tap p[33] · 481 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 1413 ← ↩ B2
      │  ├─ frame −1 ← Z2 · sum
      │  │  ├─ tap p[249] · 3752 ← see B7
      │  │  └─ tap p[230] · 5344 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 731 ← see B12
      │  │     ├─ tap p[162] · 5769 ← see B7
      │  │     ├─ tap p[158] · 1251 ← see B7
      │  │     ├─ tap p[132] · 3079 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 4058 ← see B13
      ├─ tap p[19] · 1814 ← see B13
      ├─ tap p[84] · 1405 ← see A17
      ├─ tap p[81] · 357 ← see A14
      ├─ tap p[77] · 2425 ← see A3
      ├─ tap p[73] · 1362 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 1425 ← ↩ A2
      │  ├─ tap p[1] · 2270 ← see A9
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 4507 ← A12 · p[195] · sum
      │  │     ├─ tap p[178] · 806 ← see A11
      │  │     ├─ tap p[168] · 4575 ← see A9
      │  │     ├─ tap p[164] · 665 ← see A9
      │  │     ├─ tap p[147] · 2449 ← see B18
      │  │     └─ tap p[171] · 1 ← see A10
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 2270 ← see A9
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 3845 ← see A12
      ├─ tap p[67] · 2089 ← see A12
      ├─ tap p[61] · 308 ← see A12
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[101] · 386 ← see A9
         ├─ tap p[93] · 3080 ← see A17
         ├─ tap p[47] · 2114 ← see B7
         ├─ tap p[45] · 919 ← see B18
         ├─ tap p[41] · 1494 ← see B15
         ├─ tap p[39] · 3487 ← see B3
         ├─ tap p[35] · 1256 ← see B3
         ├─ tap p[33] · 481 ← see B2
         ├─ tap p[27] · 4058 ← see B13
         ├─ tap p[19] · 1814 ← see B13
         ├─ tap p[84] · 1405 ← see A17
         ├─ tap p[81] · 357 ← see A14
         ├─ tap p[77] · 2425 ← see A3
         ├─ tap p[73] · 1362 ← see A2
         ├─ tap p[71] · 3845 ← see A12
         ├─ tap p[67] · 2089 ← see A12
         ├─ tap p[61] · 308 ← see A12
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[91] · 578 ← see B7
      ├─ tap p[88] · 1838 ← see B18
      ├─ tap p[59] · 1730 ← see A9
      ├─ tap p[55] · 2524 ← see A17
      ├─ tap p[53] · 224 ← see A17
      ├─ tap p[49] · 3781 ← see A3
      ├─ tap p[43] · 1088 ← see A3
      ├─ tap p[37] · 262 ← see A2
      ├─ tap p[31] · 2951 ← see A12
      ├─ tap p[25] · 1109 ← see A12
      ├─ tap p[79] · 420 ← see B16
      ├─ tap p[75] · 457 ← see B15
      ├─ tap p[69] · 2469 ← see B3
      ├─ tap p[65] · 31 ← see B3
      ├─ tap p[63] · 5170 ← see B13
      ├─ tap p[57] · 2504 ← see B13
      ├─ tap p[51] · 356 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[91] · 578 ← see B7
         ├─ tap p[88] · 1838 ← see B18
         ├─ tap p[59] · 1730 ← see A9
         ├─ tap p[55] · 2524 ← see A17
         ├─ tap p[53] · 224 ← see A17
         ├─ tap p[49] · 3781 ← see A3
         ├─ tap p[43] · 1088 ← see A3
         ├─ tap p[37] · 262 ← see A2
         ├─ tap p[31] · 2951 ← see A12
         ├─ tap p[25] · 1109 ← see A12
         ├─ tap p[79] · 420 ← see B16
         ├─ tap p[75] · 457 ← see B15
         ├─ tap p[69] · 2469 ← see B3
         ├─ tap p[65] · 31 ← see B3
         ├─ tap p[63] · 5170 ← see B13
         ├─ tap p[57] · 2504 ← see B13
         ├─ tap p[51] · 356 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch B9 · p[148]
├─ tap p[139] · 243 ← ↩ B9
└─ input R
Branch B12 · p[182]
├─ tap p[173] · 731 ← ↩ B12
├─ tap p[162] · 5769 ← see B7
├─ tap p[158] · 1251 ← see B7
├─ tap p[132] · 3079 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[162] · 5769 ← see B7
   ├─ tap p[158] · 1251 ← see B7
   ├─ tap p[132] · 3079 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
Branch A11 · p[187]
├─ tap p[178] · 806 ← ↩ A11
├─ tap p[168] · 4575 ← see A9
├─ tap p[164] · 665 ← see A9
├─ tap p[147] · 2449 ← see B18
└─ tap p[171] · 1 ← A10 · p[180] · sum
   ├─ tap p[168] · 4575 ← see A9
   ├─ tap p[164] · 665 ← see A9
   ├─ tap p[147] · 2449 ← see B18
   └─ tap p[171] · 1 ← ↩ A10
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2489143,2486914},{2489154,2486890},{2489154,2486890},{2489165,2486901},
     {2489130,2486901},{2488252,2486044},{2488259,2486005},
     {2489126,2486897},{2488255,2486047},{2488262,2486019},{2488251,2486032}},
    {{2488183,2485964},{2488184,2485930},{2488183,2485964},{2488252,2486044},{2488252,2486044}}
};
static constexpr Spin480Spec spin={43,74,24,false,{
    {4,2,200,0,true,{
        {128,17600,29277,1,{{211,96,203,13051,-219,227},{227,92,219,13488,-235,241}}},
        {144,9504,35958,1,{{31,154,25,3183},{37,152,31,4839}}},
        {144,9647,36351,-1,{{67,142,61,2046},{71,140,67,3933}}},
        {144,10043,36280,-1,{{43,150,37,6802},{49,148,43,8721}}},
    }},
    {4,0,95,1,false,{
        {128,12022,31472,-1,{{205,98,198,14582,-214,221},{221,94,214,15145,-230,237}}},
        {144,10043,36280,-1,{{27,156,19,3658},{33,154,27,5871}}},
        {144,9108,36029,1,{{57,146,51,2364},{63,144,57,4627}}},
        {144,12023,35840,-1,{{69,141,65,8752},{75,139,69,10996}}},
    }}
},&scanClock};
static constexpr Model movement={"480-106",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,36,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,92,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,83,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,24,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,29,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,48030,1}, {95,45762,1}, {97,45762,1}, {158,47011,0}, {162,51529,0}, {164,46425,0}, {168,50335,0}, {194,46005,0}, {200,45761,0}, {249,49512,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,16,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,27,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,65,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(8,0,26,16,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,16,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,17,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,17,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,43,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,74,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,4,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,6,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,22,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,18,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,0,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-106",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-106","11.6 SM RHALL+STG",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
