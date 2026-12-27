#pragma once
// 480L · 480-204 · 21.4 STADIUM
// Preset definition. Shared DSP code in algorithms/480L/six_band.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_six_band(Dsp &,uint32_t,int,int);
namespace p480_204 {

static constexpr Patch dsp{kernel_480L_six_band, "480L/six_band", R"DSP(480L · 21.4 STADIUM
48000 Hz · 2 inputs · 2 outputs · 222 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   6       0 … 23        10   FR1 FREQ BND 1          Graph · BandControl
   7       0 … 23        17   FR2 FREQ BND 2          Graph · BandControl
   8       0 … 23        12   FR3 FREQ BND 3          Graph · BandControl
   9       0 … 23        11   FR4 FREQ BND 4          Graph · BandControl
  10       0 … 23        17   FR5 FREQ BND 5          Graph · BandControl
  11       0 … 23        13   FR6 FREQ BND 6          Graph · BandControl
   0       0 … 16283   5128   DL1 DELAY BAND 1 MS     Graph · BandDelay
   1       0 … 16283   1218   DL2 DELAY BAND 2 MS     Graph · BandDelay
   2       0 … 16283   1410   DL3 DELAY BAND 3 MS     Graph · BandDelay
   3       0 … 16283   5641   DL4 DELAY BAND 4 MS     Graph · BandDelay
   4       0 … 16283   1268   DL5 DELAY BAND 5 MS     Graph · BandDelay
   5       0 … 16283   1474   DL6 DELAY BAND 6 MS     Graph · BandDelay
  18       0 … 12         6   LV1 LEVEL L1 DB         Graph · BandControl
  19       0 … 12         9   LV2 LEVEL L2 DB         Graph · BandControl
  20       0 … 12        12   LV3 LEVEL L3 DB         Graph · BandControl
  21       0 … 12         6   LV4 LEVEL R1 DB         Graph · BandControl
  22       0 … 12         9   LV5 LEVEL R2 DB         Graph · BandControl
  23       0 … 12        12   LV6 LEVEL R3 DB         Graph · BandControl
  12       0 … 112       46   PN1 PAN 1               Graph · BandControl
  13       0 … 112       57   PN2 PAN 2               Graph · BandControl
  14       0 … 112       35   PN3 PAN 3               Graph · BandControl
  15       0 … 112       68   PN4 PAN 4               Graph · BandControl
  16       0 … 112       57   PN5 PAN 5               Graph · BandControl
  17       0 … 112       80   PN6 PAN 6               Graph · BandControl
  24       0 … 198      111   FB1 FDBCK1              Graph · BandControl
  26       0 … 16283   6218   FD1 FDBK DELAY 1 MS     Graph · BandControl
  25       0 … 198       87   FB4 FDBCK4              Graph · BandControl
  27       0 … 16283   6282   FD4 FDBK DELAY 4 MS     Graph · BandControl

Signal tree at factory settings · from outputs to sources
Six frequency bands with independent delay and pan settings. Each DL1…DL6 step spans four addresses.
Memory writes · A = 16, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z4 · sum
   ├─ tap p[94] · 0 ← B3 · p[31] · sum
   │  ├─ frame −1 ← Z3 · sum
   │  │  ├─ tap p[190] · 0 ← B1 · p[8] · sum
   │  │  │  ├─ frame −1 ← ↩ Z3
   │  │  │  └─ frame −1 ← Z2
   │  │  │     └─ tap p[218] · 0 ← ↩ B1
   │  │  ├─ tap p[188] · 5073 ← B9 · p[133] · sum
   │  │  │  ├─ input R
   │  │  │  └─ tap p[126] · 25129 ← ↩ B9
   │  │  ├─ tap p[178] · 1 ← B15 · p[205] · sum
   │  │  │  ├─ tap p[190] · 0 ← see B1
   │  │  │  ├─ tap p[188] · 5073 ← see B9
   │  │  │  └─ tap p[178] · 1 ← ↩ B15
   │  │  └─ tap p[202] · 1 ← B16 · p[214] · sum
   │  │     ├─ tap p[190] · 0 ← see B1
   │  │     ├─ tap p[188] · 5073 ← see B9
   │  │     ├─ tap p[178] · 1 ← see B15
   │  │     └─ tap p[202] · 1 ← ↩ B16
   │  ├─ frame −1 ← see Z2
   │  └─ tap p[4] · 1 ← B2 · p[20] · sum
   │     ├─ frame −1 ← see Z3
   │     ├─ frame −1 ← see Z2
   │     └─ tap p[4] · 1 ← ↩ B2
   ├─ tap p[28] · 1 ← B6 · p[68] · sum
   │  ├─ tap p[28] · 1 ← ↩ B6
   │  ├─ tap p[26] · 5898 ← see B9
   │  ├─ tap p[16] · 1 ← B4 · p[43] · sum
   │  │  ├─ tap p[28] · 1 ← ↩ B6
   │  │  ├─ tap p[26] · 5898 ← see B9
   │  │  └─ tap p[16] · 1 ← ↩ B4
   │  ├─ tap p[40] · 1 ← B5 · p[52] · sum
   │  │  ├─ tap p[28] · 1 ← ↩ B6
   │  │  ├─ tap p[26] · 5898 ← see B9
   │  │  ├─ tap p[16] · 1 ← see B4
   │  │  └─ tap p[40] · 1 ← ↩ B5
   │  └─ tap p[56] · 1 ← ↩ B6
   ├─ tap p[26] · 5898 ← see B9
   ├─ tap p[16] · 1 ← see B4
   ├─ tap p[40] · 1 ← see B5
   ├─ tap p[56] · 1 ← see B6
   ├─ tap p[64] · 1 ← B7 · p[81] · sum
   │  ├─ tap p[28] · 1 ← see B6
   │  ├─ tap p[26] · 5898 ← see B9
   │  ├─ tap p[16] · 1 ← see B4
   │  ├─ tap p[40] · 1 ← see B5
   │  ├─ tap p[56] · 1 ← see B6
   │  └─ tap p[64] · 1 ← ↩ B7
   ├─ tap p[86] · 1 ← B14 · p[193] · sum
   │  ├─ tap p[112] · 2 ← B12 · p[170] · sum
   │  │  ├─ tap p[112] · 2 ← ↩ B12
   │  │  ├─ tap p[115] · 22566 ← see B9
   │  │  ├─ tap p[123] · 1 ← B10 · p[145] · sum
   │  │  │  ├─ tap p[112] · 2 ← ↩ B12
   │  │  │  ├─ tap p[115] · 22566 ← see B9
   │  │  │  └─ tap p[123] · 1 ← ↩ B10
   │  │  ├─ tap p[142] · 1 ← B11 · p[154] · sum
   │  │  │  ├─ tap p[112] · 2 ← ↩ B12
   │  │  │  ├─ tap p[115] · 22566 ← see B9
   │  │  │  ├─ tap p[123] · 1 ← see B10
   │  │  │  └─ tap p[142] · 1 ← ↩ B11
   │  │  └─ tap p[158] · 1 ← ↩ B12
   │  ├─ tap p[115] · 22566 ← see B9
   │  ├─ tap p[123] · 1 ← see B10
   │  ├─ tap p[142] · 1 ← see B11
   │  ├─ tap p[158] · 1 ← see B12
   │  └─ tap p[166] · 1 ← B13 · p[182] · sum
   │     ├─ tap p[112] · 2 ← see B12
   │     ├─ tap p[115] · 22566 ← see B9
   │     ├─ tap p[123] · 1 ← see B10
   │     ├─ tap p[142] · 1 ← see B11
   │     ├─ tap p[158] · 1 ← see B12
   │     └─ tap p[166] · 1 ← ↩ B13
   ├─ tap p[96] · 0 ← A8 · p[78] · sum
   │  ├─ tap p[18] · 1 ← A6 · p[61] · sum
   │  │  ├─ tap p[18] · 1 ← ↩ A6
   │  │  ├─ tap p[14] · 5642 ← A9 · p[128] · sum
   │  │  │  ├─ input L
   │  │  │  └─ tap p[117] · 24874 ← ↩ A9
   │  │  ├─ tap p[6] · 1 ← A4 · p[37] · sum
   │  │  │  ├─ tap p[18] · 1 ← ↩ A6
   │  │  │  ├─ tap p[14] · 5642 ← see A9
   │  │  │  └─ tap p[6] · 1 ← ↩ A4
   │  │  ├─ tap p[34] · 1 ← A5 · p[46] · sum
   │  │  │  ├─ tap p[18] · 1 ← ↩ A6
   │  │  │  ├─ tap p[14] · 5642 ← see A9
   │  │  │  ├─ tap p[6] · 1 ← see A4
   │  │  │  └─ tap p[34] · 1 ← ↩ A5
   │  │  └─ tap p[49] · 1 ← ↩ A6
   │  ├─ tap p[14] · 5642 ← see A9
   │  ├─ tap p[6] · 1 ← see A4
   │  ├─ tap p[34] · 1 ← see A5
   │  ├─ tap p[49] · 1 ← see A6
   │  └─ tap p[58] · 1 ← A7 · p[71] · sum
   │     ├─ tap p[18] · 1 ← see A6
   │     ├─ tap p[14] · 5642 ← see A9
   │     ├─ tap p[6] · 1 ← see A4
   │     ├─ tap p[34] · 1 ← see A5
   │     ├─ tap p[49] · 1 ← see A6
   │     └─ tap p[58] · 1 ← ↩ A7
   ├─ tap p[66] · 0 ← A3 · p[23] · sum
   │  ├─ frame −1 ← Z0 · sum
   │  │  ├─ tap p[180] · 0 ← A1 · p[1]
   │  │  │  └─ frame −1 ← ↩ Z0
   │  │  ├─ tap p[176] · 4873 ← see A9
   │  │  ├─ tap p[168] · 1 ← A15 · p[199] · sum
   │  │  │  ├─ tap p[180] · 0 ← see A1
   │  │  │  ├─ tap p[176] · 4873 ← see A9
   │  │  │  └─ tap p[168] · 1 ← ↩ A15
   │  │  ├─ tap p[196] · 1 ← A16 · p[208] · sum
   │  │  │  ├─ tap p[180] · 0 ← see A1
   │  │  │  ├─ tap p[176] · 4873 ← see A9
   │  │  │  ├─ tap p[168] · 1 ← see A15
   │  │  │  └─ tap p[196] · 1 ← ↩ A16
   │  │  └─ tap p[211] · 0 ← see A1
   │  └─ frame −1 ← Z1
   │     └─ tap p[220] · 0 ← A2 · p[11] · sum
   │        ├─ frame −1 ← see Z0
   │        └─ frame −1 ← ↩ Z1
   └─ tap p[88] · 1 ← A14 · p[185] · sum
      ├─ tap p[105] · 2 ← A12 · p[163] · sum
      │  ├─ tap p[105] · 2 ← ↩ A12
      │  ├─ tap p[108] · 20514 ← see A9
      │  ├─ tap p[121] · 1 ← A10 · p[139] · sum
      │  │  ├─ tap p[105] · 2 ← ↩ A12
      │  │  ├─ tap p[108] · 20514 ← see A9
      │  │  └─ tap p[121] · 1 ← ↩ A10
      │  ├─ tap p[136] · 1 ← A11 · p[148] · sum
      │  │  ├─ tap p[105] · 2 ← ↩ A12
      │  │  ├─ tap p[108] · 20514 ← see A9
      │  │  ├─ tap p[121] · 1 ← see A10
      │  │  └─ tap p[136] · 1 ← ↩ A11
      │  └─ tap p[151] · 1 ← ↩ A12
      ├─ tap p[108] · 20514 ← see A9
      ├─ tap p[121] · 1 ← see A10
      ├─ tap p[136] · 1 ← see A11
      ├─ tap p[151] · 1 ← see A12
      └─ tap p[160] · 1 ← A13 · p[173] · sum
         ├─ tap p[105] · 2 ← see A12
         ├─ tap p[108] · 20514 ← see A9
         ├─ tap p[121] · 1 ← see A10
         ├─ tap p[136] · 1 ← see A11
         ├─ tap p[151] · 1 ← see A12
         └─ tap p[160] · 1 ← ↩ A13
Output R
└─ frame −1 ← Z5 · sum
   ├─ tap p[84] · 0 ← see A3
   ├─ tap p[18] · 1 ← see A6
   ├─ tap p[14] · 5642 ← see A9
   ├─ tap p[6] · 1 ← see A4
   ├─ tap p[34] · 1 ← see A5
   ├─ tap p[49] · 1 ← see A6
   ├─ tap p[58] · 1 ← see A7
   ├─ tap p[74] · 1 ← see A14
   ├─ tap p[103] · 0 ← B8 · p[90] · sum
   │  ├─ tap p[28] · 1 ← see B6
   │  ├─ tap p[26] · 5898 ← see B9
   │  ├─ tap p[16] · 1 ← see B4
   │  ├─ tap p[40] · 1 ← see B5
   │  ├─ tap p[56] · 1 ← see B6
   │  └─ tap p[64] · 1 ← see B7
   ├─ tap p[76] · 0 ← see B3
   └─ tap p[98] · 1 ← see B14
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-204",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(6,0,23,10,"FR1 FREQ BND 1"), Graph, BandControl, {}},
    {dial(7,0,23,17,"FR2 FREQ BND 2"), Graph, BandControl, {}},
    {dial(8,0,23,12,"FR3 FREQ BND 3"), Graph, BandControl, {}},
    {dial(9,0,23,11,"FR4 FREQ BND 4"), Graph, BandControl, {}},
    {dial(10,0,23,17,"FR5 FREQ BND 5"), Graph, BandControl, {}},
    {dial(11,0,23,13,"FR6 FREQ BND 6"), Graph, BandControl, {}},
    {dial(0,0,16283,5128,"DL1 DELAY BAND 1 MS"), Graph, BandDelay, {
        {108, BandTap, {}},
    }},
    {dial(1,0,16283,1218,"DL2 DELAY BAND 2 MS"), Graph, BandDelay, {
        {176, BandTap, {}},
    }},
    {dial(2,0,16283,1410,"DL3 DELAY BAND 3 MS"), Graph, BandDelay, {
        {14, BandTap, {}},
    }},
    {dial(3,0,16283,5641,"DL4 DELAY BAND 4 MS"), Graph, BandDelay, {
        {115, BandTap, {}},
    }},
    {dial(4,0,16283,1268,"DL5 DELAY BAND 5 MS"), Graph, BandDelay, {
        {188, BandTap, {}},
    }},
    {dial(5,0,16283,1474,"DL6 DELAY BAND 6 MS"), Graph, BandDelay, {
        {26, BandTap, {}},
    }},
    {dial(18,0,12,6,"LV1 LEVEL L1 DB"), Graph, BandControl, {}},
    {dial(19,0,12,9,"LV2 LEVEL L2 DB"), Graph, BandControl, {}},
    {dial(20,0,12,12,"LV3 LEVEL L3 DB"), Graph, BandControl, {}},
    {dial(21,0,12,6,"LV4 LEVEL R1 DB"), Graph, BandControl, {}},
    {dial(22,0,12,9,"LV5 LEVEL R2 DB"), Graph, BandControl, {}},
    {dial(23,0,12,12,"LV6 LEVEL R3 DB"), Graph, BandControl, {}},
    {dial(12,0,112,46,"PN1 PAN 1"), Graph, BandControl, {}},
    {dial(13,0,112,57,"PN2 PAN 2"), Graph, BandControl, {}},
    {dial(14,0,112,35,"PN3 PAN 3"), Graph, BandControl, {}},
    {dial(15,0,112,68,"PN4 PAN 4"), Graph, BandControl, {}},
    {dial(16,0,112,57,"PN5 PAN 5"), Graph, BandControl, {}},
    {dial(17,0,112,80,"PN6 PAN 6"), Graph, BandControl, {}},
    {dial(24,0,198,111,"FB1 FDBCK1"), Graph, BandControl, {}},
    {dial(26,0,16283,6218,"FD1 FDBK DELAY 1 MS"), Graph, BandControl, {}},
    {dial(25,0,198,87,"FB4 FDBCK4"), Graph, BandControl, {}},
    {dial(27,0,16283,6282,"FD4 FDBK DELAY 4 MS"), Graph, BandControl, {}},
};

static constexpr PanelSpec panel={"480-204",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-204","21.4 STADIUM",480,48000,2,222,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_six_band, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
