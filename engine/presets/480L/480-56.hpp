#pragma once
// 480L · 480-56 · 6.6 DELAY CAVE
// Preset definition. Shared DSP code in algorithms/480L/four_voice.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_four_voice(Dsp &,uint32_t,int,int);
namespace p480_56 {

static constexpr Patch dsp{kernel_480L_four_voice, "480L/four_voice", R"DSP(480L · 6.6 DELAY CAVE
48000 Hz · 2 inputs · 2 outputs · 60 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   0       0 … 106        0   DRY L CH DRY LVL DB     Graph · FourDelay
   1       0 … 106        0   DRY R CH DRY LVL DB     Graph · FourDelay
  18       0 … 63        42   ROL LDLY1 ROLLOF        Graph · FourDelay
  19       0 … 63        42   ROL RDLY1 ROLLOF        Graph · FourDelay
  16       0 … 112       48   PAN L CHAN PAN          Graph · FourDelay
  17       0 … 112       66   PAN R CHAN PAN          Graph · FourDelay
   6       0 … 16363    253   DL1 L DLY1 VAL MS       Graph · FourDelay
   2       0 … 106      106   LV1 L DLY1 LVL DB       Graph · FourDelay
  12       0 … 198       99   FB1 L DLY1 FBK %        Graph · FourDelay
   7       0 … 16363    515   DL2 R DLY2 VAL MS       Graph · FourDelay
   3       0 … 106      106   LV2 R DLY2 LVL DB       Graph · FourDelay
  13       0 … 198       99   FB2 R DLY2 FBK %        Graph · FourDelay
   8       0 … 16363   1203   DL3 L DLY3 VAL MS       Graph · FourDelay
   4       0 … 106      106   LV3 L DLY3 LEV          Graph · FourDelay
  14       0 … 198      136   FB3 L-R DLY3 FBK %      Graph · FourDelay
   9       0 … 16363    962   DL4 R DLY4 VAL MS       Graph · FourDelay
   5       0 … 106      106   LV4 R DLY4 LEV          Graph · FourDelay
  15       0 … 198      136   FB4 R-L DLY4 FBK %      Graph · FourDelay
  10       0 … 49         0   FIN L FINE DLY SMP      Graph · FourDelay
  11       0 … 49         0   FIN R FINE DLY SMP      Graph · FourDelay
  20       0 … 150       50   MST DELAY MULT          Graph · FourDelay

Signal tree at factory settings · from outputs to sources
Four delay voices. Two banks of ring buffers supply the signal.
Memory writes · A = 4, B = 4. Delays are in samples.
Output L
└─ frame −1 ← Z1
   └─ frame −1 ← Z3
      └─ tap p[52] · 0 ← A4 · p[49] · sum
         ├─ tap p[44] · 0 ← B3 · p[40] · sum
         │  ├─ tap p[25] · 2060 ← B1 · p[15] · sum
         │  │  ├─ tap p[0] · 1 ← see A2
         │  │  └─ input R
         │  └─ tap p[30] · 1 ← ↩ B3
         ├─ tap p[39] · 0 ← B2 · p[26]
         │  └─ tap p[19] · 3848 ← see B1
         ├─ tap p[37] · 0 ← A3 · p[34] · sum
         │  ├─ tap p[18] · 1012 ← A1 · p[11] · sum
         │  │  ├─ tap p[2] · 1 ← see B2
         │  │  └─ input L
         │  └─ tap p[23] · 1 ← ↩ A3
         └─ tap p[32] · 0 ← A2 · p[20]
            └─ tap p[13] · 4812 ← see A1
Output R
└─ frame −1 ← Z2
   └─ frame −1 ← Z0
      └─ tap p[58] · 0 ← B4 · p[54] · sum
         ├─ tap p[37] · 0 ← see A3
         ├─ tap p[32] · 0 ← see A2
         ├─ tap p[44] · 0 ← see B3
         └─ tap p[39] · 0 ← see B2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-56",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,0,106,0,"DRY L CH DRY LVL DB"), Graph, FourDelay, {}},
    {dial(1,0,106,0,"DRY R CH DRY LVL DB"), Graph, FourDelay, {}},
    {dial(18,0,63,42,"ROL LDLY1 ROLLOF"), Graph, FourDelay, {}},
    {dial(19,0,63,42,"ROL RDLY1 ROLLOF"), Graph, FourDelay, {}},
    {dial(16,0,112,48,"PAN L CHAN PAN"), Graph, FourDelay, {}},
    {dial(17,0,112,66,"PAN R CHAN PAN"), Graph, FourDelay, {}},
    {dial(6,0,16363,253,"DL1 L DLY1 VAL MS"), Graph, FourDelay, {}},
    {dial(2,0,106,106,"LV1 L DLY1 LVL DB"), Graph, FourDelay, {}},
    {dial(12,0,198,99,"FB1 L DLY1 FBK %"), Graph, FourDelay, {}},
    {dial(7,0,16363,515,"DL2 R DLY2 VAL MS"), Graph, FourDelay, {}},
    {dial(3,0,106,106,"LV2 R DLY2 LVL DB"), Graph, FourDelay, {}},
    {dial(13,0,198,99,"FB2 R DLY2 FBK %"), Graph, FourDelay, {}},
    {dial(8,0,16363,1203,"DL3 L DLY3 VAL MS"), Graph, FourDelay, {}},
    {dial(4,0,106,106,"LV3 L DLY3 LEV"), Graph, FourDelay, {}},
    {dial(14,0,198,136,"FB3 L-R DLY3 FBK %"), Graph, FourDelay, {}},
    {dial(9,0,16363,962,"DL4 R DLY4 VAL MS"), Graph, FourDelay, {}},
    {dial(5,0,106,106,"LV4 R DLY4 LEV"), Graph, FourDelay, {}},
    {dial(15,0,198,136,"FB4 R-L DLY4 FBK %"), Graph, FourDelay, {}},
    {dial(10,0,49,0,"FIN L FINE DLY SMP"), Graph, FourDelay, {}},
    {dial(11,0,49,0,"FIN R FINE DLY SMP"), Graph, FourDelay, {}},
    {dial(20,0,150,50,"MST DELAY MULT"), Graph, FourDelay, {}},
};

static constexpr PanelSpec panel={"480-56",21,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-56","6.6 DELAY CAVE",480,48000,2,60,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_four_voice, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
