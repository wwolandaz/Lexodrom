#pragma once
// 480L · 480-198 · 20.8 HARD ECHOES
// Preset definition. Shared DSP code in algorithms/480L/echo.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_echo(Dsp &,uint32_t,int,int);
namespace p480_198 {

static constexpr Patch dsp{kernel_480L_echo, "480L/echo", R"DSP(480L · 20.8 HARD ECHOES
48000 Hz · 2 inputs · 2 outputs · 208 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ CHORUS · two controllers with three voices each, two taps and one weight per voice.
   Add MASTER DLY to each voice delay before applying the 15700 limit.

Key    Range         Default  Panel label             Handler
  26       0 … 99         0   DIF DIFFUSION            Graph · Network480
  28       0 … 1          0   DOF DIFFUSOR OFF 0=OFF   Graph
  27       0 … 63        51   ROL ROLLOFF HZ           Graph · EchoControl480
  29       0 … 13        13   CHO CHORUS               Graph · EchoChorus480
   0       0 … 15700      0   DLY MASTER DLY MS        Graph · EchoControl480
   7       0 … 255      255   MIX WET/DRY MIX          Graph · EchoControl480
   8       0 … 26        23   [ ECHO LEVEL 1 L>L       Graph · EchoControl480
   9       0 … 26        19   VOIC ECHO LEVEL 2 R>R    Graph · EchoControl480
  10       0 … 26        20   E ECHO LEVEL 3 L>L       Graph · EchoControl480
  11       0 … 26        20   LEV ECHO LEVEL 4 R>R     Graph · EchoControl480
  12       0 … 26        19   ELS ECHO LEVEL 5 L>L     Graph · EchoControl480
  13       0 … 26        23   ] ECHO LEVEL 6 R>R       Graph · EchoControl480
   1       0 … 15700      0   [ ECHO DELAY 1 MS        Graph · EchoControl480
   2       0 … 15700   4574   VOIC ECHO DELAY 2 MS     Graph · EchoControl480
   3       0 … 15700    618   E ECHO DELAY 3 MS        Graph · EchoControl480
   4       0 … 15700    494   DEL ECHO DELAY 4 MS      Graph · EchoControl480
   5       0 … 15700   3894   AYS ECHO DELAY 5 MS      Graph · EchoControl480
   6       0 … 15700      0   ] ECHO DELAY 6 MS        Graph · EchoControl480
  20       0 … 198      107   [ FEEDBACK 1 L>L         Graph · EchoControl480
  21       0 … 198       77   FEED FEEDBACK 2 R>R      Graph · EchoControl480
  22       0 … 198      126   BACK FEEDBACK 3 R>L      Graph · EchoControl480
  23       0 … 198      126   FEEDBACK 4 L>R           Graph · EchoControl480
  24       0 … 198      121   FEEDBACK 5 L>L           Graph · EchoControl480
  25       0 … 198      107   ] FEEDBACK 6 R>R         Graph · EchoControl480
  14       0 … 112       57   [ V VOICE1 L PAN         Graph · EchoControl480
  15       0 … 112        0   OICE VOICE2 L PAN        Graph · EchoControl480
  16       0 … 112        0   PAN VOICE3 L PAN         Graph · EchoControl480
  17       0 … 112      112   S VOICE4 R PAN           Graph · EchoControl480
  18       0 … 112      112   VOICE5 R PAN             Graph · EchoControl480
  19       0 … 112       57   ] VOICE6 R PAN           Graph · EchoControl480

Signal tree at factory settings · from outputs to sources
Echo. Two independent banks of circular delay lines with adjustable weights.
Memory writes · A = 17, B = 19. Delays are in samples.
Output L
└─ frame −1 ← Z5 · sum
   ├─ tap p[75] · 0 ← B8 · p[66]
   │  └─ tap p[57] · 1 ← B1 · p[0]
   │     └─ frame −1 ← Z4 · sum
   │        ├─ tap p[187] · 117 ← B5 · p[44]
   │        │  └─ tap p[33] · 1 ← see B2
   │        └─ tap p[188] · 118 ← see B5
   ├─ tap p[65] · 0 ← B6 · p[52]
   │  └─ tap p[41] · 2 ← B18 · p[177] · sum
   │     ├─ tap p[159] · 117 ← B3 · p[28]
   │     │  └─ tap p[17] · 18297 ← B2 · p[20] · sum
   │     │     ├─ tap p[5] · 1 ← see B1
   │     │     ├─ frame −1 ← see Z3
   │     │     ├─ frame −1 ← see Z2
   │     │     └─ tap p[8] · 1 ← ↩ B2
   │     └─ tap p[160] · 118 ← see B3
   ├─ tap p[77] · 0 ← A6 · p[50]
   │  └─ tap p[39] · 2 ← A16 · p[184] · sum
   │     ├─ tap p[166] · 117 ← A3 · p[26]
   │     │  └─ tap p[15] · 2473 ← A1 · p[12] · sum
   │     │     ├─ frame −1 ← see Z1
   │     │     ├─ frame −1 ← see Z0
   │     │     └─ tap p[3] · 1 ← ↩ A1
   │     └─ tap p[168] · 118 ← see A3
   └─ tap p[73] · 0 ← A5 · p[42]
      └─ tap p[31] · 2 ← A15 · p[170] · sum
         ├─ tap p[148] · 117 ← A2 · p[18]
         │  └─ tap p[10] · 1 ← see A1
         └─ tap p[151] · 118 ← see A2
Output R
└─ frame −1 ← Z6 · sum
   ├─ tap p[69] · 0 ← A7 · p[58]
   │  └─ tap p[47] · 2 ← A17 · p[201] · sum
   │     ├─ tap p[180] · 117 ← A4 · p[34]
   │     │  └─ tap p[23] · 15577 ← see A1
   │     └─ tap p[182] · 118 ← see A4
   ├─ tap p[55] · 0 ← see A5
   ├─ tap p[86] · 0 ← see B8
   └─ tap p[83] · 0 ← B7 · p[60]
      └─ tap p[49] · 2 ← B19 · p[191] · sum
         ├─ tap p[173] · 117 ← B4 · p[36]
         │  └─ tap p[25] · 1977 ← see B2
         └─ tap p[174] · 118 ← see B4
Branch Z3
└─ tap p[207] · 1 ← see B19
Branch Z2
├─ tap p[200] · 1 ← see B18
└─ tap p[203] · 0 ← B17 · p[163]
   └─ tap p[150] · 0 ← B10 · p[114]
      └─ input R
Branch Z1
└─ tap p[205] · 0 ← see A17
Branch Z0
├─ tap p[198] · 0 ← see A16
├─ tap p[194] · 0 ← see A15
└─ tap p[196] · 0 ← A14 · p[156]
   └─ tap p[138] · 0 ← A9 · p[103]
      └─ input L
)DSP"};

// CHORUS · control code and clock ticks from the first update to the start of audio.
static constexpr EchoSpec chorus{13,3036287,3033083,3033037};
static constexpr Model movement=[]{
    Model m{};
    m.id="480-198";
    m.echo=&chorus;
    return m;
}();

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(26,0,99,0,"DIF DIFFUSION"), Graph, Network480, {
        {102, DiffuserGain, {}, 112},
        {111, DiffuserGain, {}, -224},
        {113, DiffuserGain, {}, 112},
        {118, DiffuserGain, {}, 96},
        {119, DiffuserGain, {}, -224},
        {124, DiffuserGain, {}, -192},
        {126, DiffuserGain, {}, 96},
        {131, DiffuserGain, {}, 80},
        {132, DiffuserGain, {}, -192},
        {137, DiffuserGain, {}, -160},
        {139, DiffuserGain, {}, 80},
        {149, DiffuserGain, {}, -160},
    }},
    {dial(28,0,1,0,"DOF DIFFUSOR OFF 0=OFF"), Graph, Normal, {
        {138, Discrete, {{0,19},{1,20}}},
        {150, Discrete, {{0,19},{1,20}}},
    }},
    {dial(27,0,63,51,"ROL ROLLOFF HZ"), Graph, EchoControl480, {}},
    {dial(29,0,13,13,"CHO CHORUS"), Graph, EchoChorus480, {}},
    {dial(0,0,15700,0,"DLY MASTER DLY MS"), Graph, EchoControl480, {}},
    {dial(7,0,255,255,"MIX WET/DRY MIX"), Graph, EchoControl480, {}},
    {dial(8,0,26,23,"[ ECHO LEVEL 1 L>L"), Graph, EchoControl480, {}},
    {dial(9,0,26,19,"VOIC ECHO LEVEL 2 R>R"), Graph, EchoControl480, {}},
    {dial(10,0,26,20,"E ECHO LEVEL 3 L>L"), Graph, EchoControl480, {}},
    {dial(11,0,26,20,"LEV ECHO LEVEL 4 R>R"), Graph, EchoControl480, {}},
    {dial(12,0,26,19,"ELS ECHO LEVEL 5 L>L"), Graph, EchoControl480, {}},
    {dial(13,0,26,23,"] ECHO LEVEL 6 R>R"), Graph, EchoControl480, {}},
    {dial(1,0,15700,0,"[ ECHO DELAY 1 MS"), Graph, EchoControl480, {}},
    {dial(2,0,15700,4574,"VOIC ECHO DELAY 2 MS"), Graph, EchoControl480, {}},
    {dial(3,0,15700,618,"E ECHO DELAY 3 MS"), Graph, EchoControl480, {}},
    {dial(4,0,15700,494,"DEL ECHO DELAY 4 MS"), Graph, EchoControl480, {}},
    {dial(5,0,15700,3894,"AYS ECHO DELAY 5 MS"), Graph, EchoControl480, {}},
    {dial(6,0,15700,0,"] ECHO DELAY 6 MS"), Graph, EchoControl480, {}},
    {dial(20,0,198,107,"[ FEEDBACK 1 L>L"), Graph, EchoControl480, {}},
    {dial(21,0,198,77,"FEED FEEDBACK 2 R>R"), Graph, EchoControl480, {}},
    {dial(22,0,198,126,"BACK FEEDBACK 3 R>L"), Graph, EchoControl480, {}},
    {dial(23,0,198,126,"FEEDBACK 4 L>R"), Graph, EchoControl480, {}},
    {dial(24,0,198,121,"FEEDBACK 5 L>L"), Graph, EchoControl480, {}},
    {dial(25,0,198,107,"] FEEDBACK 6 R>R"), Graph, EchoControl480, {}},
    {dial(14,0,112,57,"[ V VOICE1 L PAN"), Graph, EchoControl480, {}},
    {dial(15,0,112,0,"OICE VOICE2 L PAN"), Graph, EchoControl480, {}},
    {dial(16,0,112,0,"PAN VOICE3 L PAN"), Graph, EchoControl480, {}},
    {dial(17,0,112,112,"S VOICE4 R PAN"), Graph, EchoControl480, {}},
    {dial(18,0,112,112,"VOICE5 R PAN"), Graph, EchoControl480, {}},
    {dial(19,0,112,57,"] VOICE6 R PAN"), Graph, EchoControl480, {}},
};

static constexpr PanelSpec panel={"480-198",30,fields,nullptr,0,0,0,784};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-198","20.8 HARD ECHOES",480,48000,2,208,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_echo, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
