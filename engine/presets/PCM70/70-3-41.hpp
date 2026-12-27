#pragma once
// PCM70 · 70-3-41 · 3-41 LOCKER ROOM
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_41 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-41 LOCKER ROOM
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      553   FX ADJ + 2 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      509   SIZE 17.0 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 600      398   PDELAY  26 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      512   RT LOW   .72 S          Graph · RoomRT
  11     496 … 527      515   RT MID   1.0 S          Graph · RoomRT
  12     497 … 527      499   XOVER 530 HZ            Controller
  13     496 … 527      509   RT HC 2.81 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.4 S          Controller
  15     496 … 527      518   RTM STOP 1.4 S          Controller
  20     462 … 561      561   DIFFUSION 99            Graph · RoomFilter
  21     462 … 561      474   ATTACK 12               Controller
  22     462 … 561      499   DEFINITION 37           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      518   L1 RFL -6.0 DB          Graph · ReflectLevel70
  32     495 … 530      503   L2 RFL -17 DB           Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      522   R1 RFL -4.0 DB          Graph · ReflectLevel70
  35     495 … 530      507   R2 RFL -13 DB           Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 651      449   L1 RFL 13.0 MS          Graph · ReflectTime70
  42     400 … 651      478   L2 RFL 32.0 MS          Graph · ReflectTime70
  43     400 … 651      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 651      459   R1 RFL 18.4 MS          Graph · ReflectTime70
  45     400 … 651      503   R2 RFL  55 MS           Graph · ReflectTime70
  46     400 … 651      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 75 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 387 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 222 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 3 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 135 ← see A2
│  │  │  │  │  └─ tap p[14] · 885 ← see A1
│  │  │  │  └─ tap p[100] · 222 ← ↩ A4
│  │  │  ├─ tap p[118] · 3 ← see A3
│  │  │  ├─ tap p[173] · 1266 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 1284 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 1872 ← see A21
│  │  │  │  │  └─ tap p[1543] · 1284 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 1872 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 675 ← see A20
│  │  │  │     └─ tap p[1393] · 2565 ← see A19
│  │  │  └─ tap p[272] · 387 ← ↩ A5
│  │  ├─ tap p[100] · 222 ← see A4
│  │  ├─ tap p[118] · 3 ← see A3
│  │  └─ tap p[173] · 1266 ← see A23
│  ├─ tap p[709] · 981 ← see A6
│  ├─ tap p[723] · 1845 ← see A6
│  ├─ tap p[734] · 654 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 2163 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 684 ← ↩ A9
│  ├─ tap p[745] · 1164 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 684 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 183 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 1866 ← see A10
│  │  └─ tap p[599] · 855 ← ↩ A11
│  ├─ tap p[767] · 525 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 855 ← see A11
│  │  └─ tap p[561] · 1866 ← see A10
│  ├─ tap p[778] · 201 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 1329 ← see A12
│  │  ├─ tap p[1125] · 186 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 3 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 117 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 885 ← see A1
│  │  │  │  │  └─ tap p[1051] · 117 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 885 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 186 ← ↩ A16
│  │  ├─ tap p[1144] · 3 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 1329 ← see A12
│  │  │  ├─ tap p[1125] · 186 ← see A16
│  │  │  ├─ tap p[1144] · 3 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 351 ← ↩ A18
│  ├─ tap p[789] · 885 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 351 ← see A18
│  │  ├─ tap p[1199] · 1329 ← see A12
│  │  ├─ tap p[1125] · 186 ← see A16
│  │  ├─ tap p[1144] · 3 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 1947 ← see A19
│  ├─ tap p[811] · 228 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 2565 ← see A19
│  │  └─ tap p[1431] · 675 ← ↩ A20
│  ├─ tap p[822] · 603 ← see A21
│  ├─ tap p[833] · 1680 ← see A21
│  ├─ tap p[844] · 729 ← see A22
│  ├─ tap p[855] · 531 ← see A23
│  ├─ tap p[866] · 441 ← see A1
│  ├─ tap p[877] · 1084 ← see A1
│  ├─ tap p[100] · 222 ← see A4
│  └─ tap p[118] · 3 ← see A3
├─ tap p[673] · 75 ← see A6
├─ tap p[709] · 981 ← see A6
├─ tap p[723] · 1845 ← see A6
├─ tap p[734] · 654 ← see A9
├─ tap p[745] · 1164 ← see A10
├─ tap p[756] · 183 ← see A11
├─ tap p[767] · 525 ← see A12
├─ tap p[778] · 201 ← see A18
├─ tap p[789] · 885 ← see A19
├─ tap p[800] · 1947 ← see A19
├─ tap p[811] · 228 ← see A20
├─ tap p[822] · 603 ← see A21
├─ tap p[833] · 1680 ← see A21
├─ tap p[844] · 729 ← see A22
├─ tap p[855] · 531 ← see A23
├─ tap p[866] · 441 ← see A1
├─ tap p[877] · 1084 ← see A1
├─ tap p[100] · 222 ← see A4
└─ tap p[118] · 3 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 621 ← see A6
   │  ├─ tap p[1649] · 1416 ← see A6
   │  ├─ tap p[1662] · 195 ← see A9
   │  ├─ tap p[1672] · 432 ← see A10
   │  ├─ tap p[1682] · 1815 ← see A10
   │  ├─ tap p[1692] · 813 ← see A11
   │  ├─ tap p[1702] · 1062 ← see A12
   │  ├─ tap p[1712] · 264 ← see A19
   │  ├─ tap p[1722] · 1350 ← see A19
   │  ├─ tap p[1732] · 2481 ← see A19
   │  ├─ tap p[1742] · 87 ← see A21
   │  ├─ tap p[1752] · 1164 ← see A21
   │  ├─ tap p[1762] · 231 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 972 ← see A23
   │  ├─ tap p[1792] · 630 ← see A1
   │  ├─ tap p[1802] · 1862 ← see A1
   │  ├─ tap p[1125] · 186 ← see A16
   │  └─ tap p[1144] · 3 ← see A15
   ├─ tap p[1613] · 621 ← see A6
   ├─ tap p[1649] · 1416 ← see A6
   ├─ tap p[1662] · 195 ← see A9
   ├─ tap p[1672] · 432 ← see A10
   ├─ tap p[1682] · 1815 ← see A10
   ├─ tap p[1692] · 813 ← see A11
   ├─ tap p[1702] · 1062 ← see A12
   ├─ tap p[1712] · 264 ← see A19
   ├─ tap p[1722] · 1350 ← see A19
   ├─ tap p[1732] · 2481 ← see A19
   ├─ tap p[1742] · 87 ← see A21
   ├─ tap p[1752] · 1164 ← see A21
   ├─ tap p[1762] · 231 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 972 ← see A23
   ├─ tap p[1792] · 630 ← see A1
   ├─ tap p[1802] · 1862 ← see A1
   ├─ tap p[1125] · 186 ← see A16
   └─ tap p[1144] · 3 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 885 ← see A1
└─ tap p[48] · 135 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-41",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={436,558239,{14,21,36,44,53,60,74,82,97,104,113,120},{{512,3,561761,555661},{16,4,563083,557559}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-41",
        {},
        {2,4,4681,5888,4,4},
        {16,16,14,14,14,14,16,16,14,14,14,14},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {59004,4,16,15},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {1160,14,false,false},
        // Factory duration calculation in controller cycles.
        1767};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,553,"FX ADJ + 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,509,"SIZE 17.0 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,600,398,"PDELAY  26 MS"), Graph, Normal, {
        {14, Predelay70, {{398,46728}}},
        {1017, Predelay70, {{398,46728}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,512,"RT LOW   .72 S"), Graph, RoomRT, {}},
    {dial(11,496,527,515,"RT MID   1.0 S"), Graph, RoomRT, {}},
    {dial(12,497,527,499,"XOVER 530 HZ"), Controller, Normal, {}},
    {dial(13,496,527,509,"RT HC 2.81 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.4 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.4 S"), Controller, Normal, {}},
    {dial(20,462,561,561,"DIFFUSION 99"), Graph, RoomFilter, {}},
    {dial(21,462,561,474,"ATTACK 12"), Controller, Normal, {}},
    {dial(22,462,561,499,"DEFINITION 37"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,518,"L1 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,503,"L2 RFL -17 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,522,"R1 RFL -4.0 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,507,"R2 RFL -13 DB"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,651,449,"L1 RFL 13.0 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,651,478,"L2 RFL 32.0 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,651,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,651,459,"R1 RFL 18.4 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,651,503,"R2 RFL  55 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,651,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-41",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-41","3-41 LOCKER ROOM",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
