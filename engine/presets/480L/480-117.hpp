#pragma once
// 480L · 480-117 · 12.7 SMALL CHMB R
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_117 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.7 SMALL CHMB R
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 43, WANDER 52, SIZE 10.

Key    Range         Default  Panel label             Handler
   2       0 … 64        30   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       16   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255        0   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        10   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        39   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        32   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        27   RTC RT HF CUT HZ            Graph · RandomLoopCut480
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
      ├─ tap p[97] · 2 ← A9 · p[159] · sum
      │  ├─ tap p[145] · 204 ← A8 · p[152] · sum
      │  │  ├─ tap p[145] · 204 ← ↩ A8
      │  │  ├─ tap p[130] · 123 ← A7 · p[140] · sum
      │  │  │  ├─ tap p[130] · 123 ← ↩ A7
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[130] · 123 ← see A7
      │  └─ input L
      ├─ tap p[93] · 1228 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 38 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 726 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 726 ← ↩ A14
      │  │  │  └─ tap p[207] · 11 ← see A16
      │  │  └─ tap p[207] · 11 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 38 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211] · sum
      │     ├─ tap p[200] · 1 ← see A9
      │     └─ tap p[192] · 1709 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 627 ← see A2
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 341 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 248 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 1064 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 1064 ← ↩ B15
      │  │  │  └─ tap p[201] · 11 ← see B17
      │  │  └─ tap p[201] · 11 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 248 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205] · sum
      │     ├─ tap p[194] · 87 ← B7 · p[133] · sum
      │     │  ├─ tap p[119] · 168 ← see B6
      │     │  └─ tap p[120] · 3 ← see B10
      │     └─ tap p[186] · 1715 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 622 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 658 ← see B15
      ├─ tap p[39] · 1534 ← see B3
      ├─ tap p[35] · 552 ← see B3
      ├─ tap p[33] · 212 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 622 ← ↩ B2
      │  ├─ frame −1 ← Z2
      │  │  └─ tap p[230] · 2351 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 322 ← see B12
      │  │     ├─ tap p[158] · 444 ← see B7
      │  │     ├─ tap p[132] · 1227 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 1897 ← see B13
      ├─ tap p[19] · 704 ← see B13
      ├─ tap p[84] · 491 ← see A17
      ├─ tap p[81] · 158 ← see A14
      ├─ tap p[77] · 1067 ← see A3
      ├─ tap p[73] · 599 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 627 ← ↩ A2
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 1983 ← A12 · p[195] · sum
      │  │     ├─ tap p[178] · 355 ← see A11
      │  │     ├─ tap p[164] · 236 ← see A9
      │  │     ├─ tap p[147] · 1014 ← see B18
      │  │     └─ tap p[171] · 1 ← see A10
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 1692 ← see A12
      ├─ tap p[67] · 952 ← see A12
      ├─ tap p[61] · 279 ← A11 · p[187] · sum
      │  ├─ tap p[178] · 355 ← ↩ A11
      │  ├─ tap p[164] · 236 ← see A9
      │  ├─ tap p[147] · 1014 ← see B18
      │  └─ tap p[171] · 1 ← A10 · p[180] · sum
      │     ├─ tap p[164] · 236 ← see A9
      │     ├─ tap p[147] · 1014 ← see B18
      │     └─ tap p[171] · 1 ← ↩ A10
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[97] · 2 ← see A9
         ├─ tap p[93] · 1228 ← see A17
         ├─ tap p[45] · 341 ← see B18
         ├─ tap p[41] · 658 ← see B15
         ├─ tap p[39] · 1534 ← see B3
         ├─ tap p[35] · 552 ← see B3
         ├─ tap p[33] · 212 ← see B2
         ├─ tap p[27] · 1897 ← see B13
         ├─ tap p[19] · 704 ← see B13
         ├─ tap p[84] · 491 ← see A17
         ├─ tap p[81] · 158 ← see A14
         ├─ tap p[77] · 1067 ← see A3
         ├─ tap p[73] · 599 ← see A2
         ├─ tap p[71] · 1692 ← see A12
         ├─ tap p[67] · 952 ← see A12
         ├─ tap p[61] · 279 ← see A11
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[95] · 2 ← see B7
      ├─ tap p[88] · 746 ← see B18
      ├─ tap p[55] · 983 ← see A17
      ├─ tap p[53] · 9 ← see A15
      ├─ tap p[49] · 1663 ← see A3
      ├─ tap p[43] · 542 ← see A3
      ├─ tap p[37] · 324 ← see A2
      ├─ tap p[31] · 1410 ← see A12
      ├─ tap p[25] · 617 ← see A12
      ├─ tap p[79] · 103 ← see B16
      ├─ tap p[75] · 201 ← see B15
      ├─ tap p[69] · 1119 ← see B3
      ├─ tap p[65] · 555 ← see B2
      ├─ tap p[63] · 2275 ← see B13
      ├─ tap p[57] · 1229 ← see B13
      ├─ tap p[51] · 389 ← see B13
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[95] · 2 ← see B7
         ├─ tap p[88] · 746 ← see B18
         ├─ tap p[55] · 983 ← see A17
         ├─ tap p[53] · 9 ← see A15
         ├─ tap p[49] · 1663 ← see A3
         ├─ tap p[43] · 542 ← see A3
         ├─ tap p[37] · 324 ← see A2
         ├─ tap p[31] · 1410 ← see A12
         ├─ tap p[25] · 617 ← see A12
         ├─ tap p[79] · 103 ← see B16
         ├─ tap p[75] · 201 ← see B15
         ├─ tap p[69] · 1119 ← see B3
         ├─ tap p[65] · 555 ← see B2
         ├─ tap p[63] · 2275 ← see B13
         ├─ tap p[57] · 1229 ← see B13
         ├─ tap p[51] · 389 ← see B13
         └─ tap p[99] · 1 ← ↩ B4
Branch B6 · p[127]
├─ tap p[119] · 168 ← ↩ B6
└─ tap p[120] · 3 ← B10 · p[154] · sum
   ├─ tap p[139] · 107 ← B9 · p[148] · sum
   │  ├─ tap p[139] · 107 ← ↩ B9
   │  └─ input R
   └─ input R
Branch B12 · p[182]
├─ tap p[173] · 322 ← ↩ B12
├─ tap p[158] · 444 ← see B7
├─ tap p[132] · 1227 ← see A17
└─ tap p[166] · 1 ← B11 · p[175] · sum
   ├─ tap p[158] · 444 ← see B7
   ├─ tap p[132] · 1227 ← see A17
   └─ tap p[166] · 1 ← ↩ B11
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2487526,2484288},{2487537,2484288},{2487537,2484310},{2487548,2484354},
     {2487570,2484365},{2487581,2484330},{2487588,2484337},
     {2487566,2484361},{2487584,2484333},{2487591,2484340},{2487569,2484364}},
    {{2487295,2484077},{2487249,2484031},{2487124,2483950},{2487581,2484330},{2487581,2484330}}
};
static constexpr Spin480Spec spin={43,52,10,false,{
    {4,3,379,1,false,{
        {128,17248,29422,1,{{211,96,203,5893,-219,227},{227,92,219,6086,-235,241}}},
        {144,9108,36029,1,{{31,154,25,1552},{37,152,31,2281}}},
        {144,10043,36280,-1,{{67,142,61,1052},{71,140,67,1882}}},
        {144,10439,36280,-1,{{43,150,37,3144},{49,148,43,3989}}},
    }},
    {4,0,362,0,true,{
        {128,12022,31384,-1,{{205,98,198,6567,-214,221},{221,94,214,6815,-230,237}}},
        {144,10439,36192,-1,{{27,156,19,1761},{33,154,27,2735}}},
        {144,8712,36100,1,{{57,146,51,1192},{63,144,57,2187}}},
        {144,12419,35735,-1,{{69,141,65,4002},{75,139,69,4990}}},
    }}
},&scanClock};
static constexpr Model movement={"480-117",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,30,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,16,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,10,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,39,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,46565,1}, {95,45762,1}, {97,45762,1}, {158,46204,0}, {162,47805,0}, {164,45996,0}, {168,47382,0}, {194,45847,0}, {200,45761,0}, {249,47090,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,32,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,27,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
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

static constexpr PanelSpec panel={"480-117",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-117","12.7 SMALL CHMB R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
