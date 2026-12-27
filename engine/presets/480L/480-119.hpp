#pragma once
// 480L · 480-119 · 12.9 CHOROUS ROOM
// Preset definition. Shared DSP code in algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_119 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.9 CHOROUS ROOM
48000 Hz · 2 inputs · 2 outputs · 255 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 48, WANDER 255, SIZE 1.

Key    Range         Default  Panel label             Handler
   2       0 … 64        42   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255      255   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      255   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38         1   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        63   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        8   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          6   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        45   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        63   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99         5   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26        20   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26        21   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        48   SPN SPIN RATE               Graph · Rate
  21       0 … 255      255   WND WANDER                  Graph · Depth
   7       0 … 205       11   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        6   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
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
      ├─ tap p[101] · 1058 ← A9 · p[159] · sum
      │  ├─ tap p[145] · 37 ← A8 · p[152] · sum
      │  │  ├─ tap p[145] · 37 ← ↩ A8
      │  │  ├─ tap p[130] · 22 ← A7 · p[140] · sum
      │  │  │  ├─ tap p[130] · 22 ← ↩ A7
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[130] · 22 ← see A7
      │  └─ input L
      ├─ tap p[93] · 285 ← A17 · p[241] · sum
      │  ├─ tap p[219] · 35 ← A15 · p[227] · sum
      │  │  ├─ tap p[203] · 43 ← A14 · p[215] · sum
      │  │  │  ├─ tap p[203] · 43 ← ↩ A14
      │  │  │  └─ tap p[207] · 2 ← see A16
      │  │  └─ tap p[207] · 2 ← A16 · p[231] · sum
      │  │     ├─ tap p[219] · 35 ← ↩ A15
      │  │     └─ tap p[223] · 0 ← see A13
      │  └─ tap p[223] · 0 ← A13 · p[211]
      │     └─ tap p[192] · 310 ← A3 · p[28] · sum
      │        ├─ tap p[11] · 114 ← see A2
      │        ├─ tap p[1] · 1918 ← see A9
      │        ├─ frame −1 ← see Z1
      │        ├─ frame −1 ← see Z0
      │        └─ tap p[4] · 1 ← see A1
      ├─ tap p[45] · 151 ← B18 · p[237] · sum
      │  ├─ tap p[214] · 45 ← B16 · p[221] · sum
      │  │  ├─ tap p[198] · 105 ← B15 · p[208] · sum
      │  │  │  ├─ tap p[198] · 105 ← ↩ B15
      │  │  │  └─ tap p[201] · 2 ← see B17
      │  │  └─ tap p[201] · 2 ← B17 · p[224] · sum
      │  │     ├─ tap p[214] · 45 ← ↩ B16
      │  │     └─ tap p[217] · 0 ← see B14
      │  └─ tap p[217] · 0 ← B14 · p[205]
      │     └─ tap p[186] · 311 ← B3 · p[22] · sum
      │        ├─ tap p[6] · 113 ← see B2
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← see Z3
      ├─ tap p[41] · 15 ← see B16
      ├─ tap p[39] · 279 ← see B3
      ├─ tap p[35] · 100 ← see B3
      ├─ tap p[33] · 38 ← B2 · p[15] · sum
      │  ├─ tap p[6] · 113 ← ↩ B2
      │  ├─ frame −1 ← Z2 · sum
      │  │  ├─ tap p[249] · 2668 ← B7 · p[133] · sum
      │  │  │  ├─ tap p[119] · 31 ← see B6
      │  │  │  └─ tap p[120] · 1 ← see B10
      │  │  ├─ tap p[233] · 1 ← B19 · p[246] · sum
      │  │  │  ├─ tap p[233] · 1 ← ↩ B19
      │  │  │  └─ tap p[230] · 428 ← see B13
      │  │  └─ tap p[230] · 428 ← B13 · p[189] · sum
      │  │     ├─ tap p[173] · 58 ← see B12
      │  │     ├─ tap p[162] · 3689 ← see B7
      │  │     ├─ tap p[158] · 1402 ← see B7
      │  │     ├─ tap p[132] · 284 ← see A17
      │  │     └─ tap p[166] · 1 ← see B11
      │  └─ frame −1 ← Z3
      │     └─ tap p[254] · 0 ← B1 · p[8] · sum
      │        ├─ frame −1 ← see Z2
      │        └─ frame −1 ← ↩ Z3
      ├─ tap p[27] · 388 ← see B13
      ├─ tap p[19] · 211 ← see B13
      ├─ tap p[84] · 151 ← see A17
      ├─ tap p[81] · 29 ← see A14
      ├─ tap p[77] · 194 ← see A3
      ├─ tap p[73] · 109 ← A2 · p[20] · sum
      │  ├─ tap p[11] · 114 ← ↩ A2
      │  ├─ tap p[1] · 1918 ← see A9
      │  ├─ frame −1 ← Z1 · sum
      │  │  ├─ tap p[239] · 361 ← A12 · p[195] · sum
      │  │  │  ├─ tap p[178] · 64 ← see A11
      │  │  │  ├─ tap p[168] · 3085 ← see A9
      │  │  │  ├─ tap p[164] · 1105 ← see A9
      │  │  │  ├─ tap p[147] · 273 ← see B18
      │  │  │  └─ tap p[171] · 1 ← see A10
      │  │  └─ tap p[235] · 1 ← A18 · p[251] · sum
      │  │     ├─ tap p[239] · 361 ← see A12
      │  │     └─ tap p[235] · 1 ← ↩ A18
      │  ├─ frame −1 ← Z0
      │  │  └─ tap p[239] · 361 ← see A12
      │  └─ tap p[4] · 1 ← A1 · p[13] · sum
      │     ├─ tap p[1] · 1918 ← see A9
      │     ├─ frame −1 ← see Z1
      │     ├─ frame −1 ← see Z0
      │     └─ tap p[4] · 1 ← ↩ A1
      ├─ tap p[71] · 309 ← see A12
      ├─ tap p[67] · 227 ← see A12
      ├─ tap p[61] · 16 ← A11 · p[187] · sum
      │  ├─ tap p[178] · 64 ← ↩ A11
      │  ├─ tap p[168] · 3085 ← see A9
      │  ├─ tap p[164] · 1105 ← see A9
      │  ├─ tap p[147] · 273 ← see B18
      │  └─ tap p[171] · 1 ← A10 · p[180] · sum
      │     ├─ tap p[168] · 3085 ← see A9
      │     ├─ tap p[164] · 1105 ← see A9
      │     ├─ tap p[147] · 273 ← see B18
      │     └─ tap p[171] · 1 ← ↩ A10
      └─ tap p[103] · 1 ← A4 · p[113] · sum
         ├─ tap p[101] · 1058 ← see A9
         ├─ tap p[93] · 285 ← see A17
         ├─ tap p[45] · 151 ← see B18
         ├─ tap p[41] · 15 ← see B16
         ├─ tap p[39] · 279 ← see B3
         ├─ tap p[35] · 100 ← see B3
         ├─ tap p[33] · 38 ← see B2
         ├─ tap p[27] · 388 ← see B13
         ├─ tap p[19] · 211 ← see B13
         ├─ tap p[84] · 151 ← see A17
         ├─ tap p[81] · 29 ← see A14
         ├─ tap p[77] · 194 ← see A3
         ├─ tap p[73] · 109 ← see A2
         ├─ tap p[71] · 309 ← see A12
         ├─ tap p[67] · 227 ← see A12
         ├─ tap p[61] · 16 ← see A11
         └─ tap p[103] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z5
   └─ tap p[116] · 1 ← B5 · p[123] · sum
      ├─ tap p[91] · 578 ← see B7
      ├─ tap p[88] · 225 ← see B18
      ├─ tap p[55] · 240 ← see A17
      ├─ tap p[53] · 56 ← see A17
      ├─ tap p[49] · 302 ← see A3
      ├─ tap p[43] · 10 ← see A3
      ├─ tap p[37] · 332 ← see A12
      ├─ tap p[31] · 299 ← see A12
      ├─ tap p[25] · 43 ← see A12
      ├─ tap p[79] · 63 ← see B18
      ├─ tap p[75] · 37 ← see B15
      ├─ tap p[69] · 256 ← see B3
      ├─ tap p[65] · 65 ← see B2
      ├─ tap p[63] · 415 ← see B13
      ├─ tap p[57] · 164 ← see B13
      ├─ tap p[51] · 41 ← B12 · p[182] · sum
      │  ├─ tap p[173] · 58 ← ↩ B12
      │  ├─ tap p[162] · 3689 ← see B7
      │  ├─ tap p[158] · 1402 ← see B7
      │  ├─ tap p[132] · 284 ← see A17
      │  └─ tap p[166] · 1 ← B11 · p[175] · sum
      │     ├─ tap p[162] · 3689 ← see B7
      │     ├─ tap p[158] · 1402 ← see B7
      │     ├─ tap p[132] · 284 ← see A17
      │     └─ tap p[166] · 1 ← ↩ B11
      └─ tap p[99] · 1 ← B4 · p[109] · sum
         ├─ tap p[91] · 578 ← see B7
         ├─ tap p[88] · 225 ← see B18
         ├─ tap p[55] · 240 ← see A17
         ├─ tap p[53] · 56 ← see A17
         ├─ tap p[49] · 302 ← see A3
         ├─ tap p[43] · 10 ← see A3
         ├─ tap p[37] · 332 ← see A12
         ├─ tap p[31] · 299 ← see A12
         ├─ tap p[25] · 43 ← see A12
         ├─ tap p[79] · 63 ← see B18
         ├─ tap p[75] · 37 ← see B15
         ├─ tap p[69] · 256 ← see B3
         ├─ tap p[65] · 65 ← see B2
         ├─ tap p[63] · 415 ← see B13
         ├─ tap p[57] · 164 ← see B13
         ├─ tap p[51] · 41 ← see B12
         └─ tap p[99] · 1 ← ↩ B4
Branch B6 · p[127]
├─ tap p[119] · 31 ← ↩ B6
└─ tap p[120] · 1 ← B10 · p[154] · sum
   ├─ tap p[139] · 19 ← B9 · p[148] · sum
   │  ├─ tap p[139] · 19 ← ↩ B9
   │  └─ input R
   └─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Preroll budget in clock ticks for both channels.
// HallClock::duration orders the ranges. Spin480::recall calculates positions and gains.
static constexpr HallClock scanClock{
    {{2493344,2490355},{2493344,2490377},{2493344,2490377},{2493355,2490388},
     {2492283,2490063},{2492294,2490074},{2492312,2490059},
     {2492279,2490059},{2492308,2490077},{2492269,2490073},{2492282,2490062}},
    {{2492049,2490024},{2492312,2490070},{2492301,2490070},{2492312,2490059},{2492312,2490059}}
};
static constexpr Spin480Spec spin={48,255,1,false,{
    {4,0,341,0,true,{
        {128,22528,26768,1,{{211,96,203,1292,-219,227},{227,92,219,1327,-235,241}}},
        {144,16704,34117,1,{{31,154,25,504},{37,152,31,636}}},
        {144,2754,36942,-1,{{67,142,61,413},{71,140,67,564}}},
        {144,2754,36942,-1,{{43,150,37,793},{49,148,43,947}}},
    }},
    {4,3,440,1,false,{
        {128,7332,32547,-1,{{205,98,198,1415,-214,221},{221,94,214,1460,-230,237}}},
        {144,2754,36942,-1,{{27,156,19,542},{33,154,27,719}}},
        {144,16704,34117,1,{{57,146,51,438},{63,144,57,619}}},
        {144,5058,37064,-1,{{69,141,65,949},{75,139,69,1129}}},
    }}
},&scanClock};
static constexpr Model movement={"480-119",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,64,42,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,255,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,255,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,1,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,63,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,8,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,46910,1}, {95,45762,1}, {97,45762,1}, {158,46394,0}, {162,48681,0}, {164,46097,0}, {168,48077,0}, {194,45884,0}, {200,45761,0}, {249,47660,0}
    }},
    {dial(3,0,9,6,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,45,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,63,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,5,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(8,0,26,20,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,21,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,0,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,48,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,255,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,11,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,6,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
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

static constexpr PanelSpec panel={"480-119",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-119","12.9 CHOROUS ROOM",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
