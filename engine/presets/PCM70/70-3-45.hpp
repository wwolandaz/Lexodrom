#pragma once
// PCM70 · 70-3-45 · 3-45 VOX CHAMBER
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_45 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-45 VOX CHAMBER
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      553   FX ADJ + 2 DB           Graph · Trim
   2     448 … 575      575   SOFT KNOB 127           Graph · SoftKnob70 → RT LOW, RT MID, XOVER
   3     493 … 531      527   SIZE 29.8 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 428      390   PDELAY  10 MS           Graph
   6     497 … 527      524   HC 11.1 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     490 … 521      494   RT LOW   .46 S          Graph · RoomRT
  11     438 … 469      469   RT MID   29 S           Graph · RoomRT
  12     424 … 454      454   XOVER 15.0 KHZ          Controller
  13     496 … 527      514   RT HC 4.45 KHZ          Controller
  14     496 … 527      503   RTL STOP .59 S          Controller
  15     496 … 527      510   RTM STOP 1.1 S          Controller
  20     462 … 561      504   DIFFUSION 42            Graph · RoomFilter
  21     462 … 561      561   ATTACK 99               Controller
  22     462 … 561      535   DEFINITION 73           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      506   L1 RFL -14 DB           Graph · ReflectLevel70
  32     495 … 530      512   L2 RFL -9.0 DB          Graph · ReflectLevel70
  33     495 … 530      510   L3 RFL -10 DB           Graph · ReflectLevel70
  34     495 … 530      512   R1 RFL -9.0 DB          Graph · ReflectLevel70
  35     495 … 530      519   R2 RFL -5.5 DB          Graph · ReflectLevel70
  36     495 … 530      518   R3 RFL -6.0 DB          Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 537      432   L1 RFL 5.77 MS          Graph · ReflectTime70
  42     400 … 537      452   L2 RFL 14.5 MS          Graph · ReflectTime70
  43     400 … 537      444   L3 RFL 10.4 MS          Graph · ReflectTime70
  44     400 … 537      451   R1 RFL 13.9 MS          Graph · ReflectTime70
  45     400 … 537      448   R2 RFL 12.4 MS          Graph · ReflectTime70
  46     400 … 537      446   R3 RFL 11.5 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 131 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 677 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 389 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 5 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 236 ← see A2
│  │  │  │  │  └─ tap p[14] · 341 ← see A1
│  │  │  │  └─ tap p[100] · 389 ← ↩ A4
│  │  │  ├─ tap p[118] · 5 ← see A3
│  │  │  ├─ tap p[173] · 2216 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 2247 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 3276 ← see A21
│  │  │  │  │  └─ tap p[1543] · 2247 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 3276 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 1181 ← see A20
│  │  │  │     └─ tap p[1393] · 4489 ← see A19
│  │  │  └─ tap p[272] · 677 ← ↩ A5
│  │  ├─ tap p[100] · 389 ← see A4
│  │  ├─ tap p[118] · 5 ← see A3
│  │  └─ tap p[173] · 2216 ← see A23
│  ├─ tap p[709] · 1717 ← see A6
│  ├─ tap p[723] · 3229 ← see A6
│  ├─ tap p[734] · 1145 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 3785 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  └─ tap p[490] · 1197 ← ↩ A9
│  ├─ tap p[745] · 2037 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 1197 ← see A9
│  │  └─ tap p[381] · 1 ← see A7
│  ├─ tap p[756] · 320 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 3266 ← see A10
│  │  └─ tap p[599] · 1496 ← ↩ A11
│  ├─ tap p[767] · 919 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 1496 ← see A11
│  │  └─ tap p[561] · 3266 ← see A10
│  ├─ tap p[778] · 351 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 2326 ← see A12
│  │  ├─ tap p[1125] · 325 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 5 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 205 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 341 ← see A1
│  │  │  │  │  └─ tap p[1051] · 205 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 341 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 325 ← ↩ A16
│  │  ├─ tap p[1144] · 5 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 2326 ← see A12
│  │  │  ├─ tap p[1125] · 325 ← see A16
│  │  │  ├─ tap p[1144] · 5 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 614 ← ↩ A18
│  ├─ tap p[789] · 1549 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 614 ← see A18
│  │  ├─ tap p[1199] · 2326 ← see A12
│  │  ├─ tap p[1125] · 325 ← see A16
│  │  ├─ tap p[1144] · 5 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 3407 ← see A19
│  ├─ tap p[811] · 399 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 4489 ← see A19
│  │  └─ tap p[1431] · 1181 ← ↩ A20
│  ├─ tap p[822] · 1055 ← see A21
│  ├─ tap p[833] · 2940 ← see A21
│  ├─ tap p[844] · 1276 ← see A22
│  ├─ tap p[855] · 929 ← see A23
│  ├─ tap p[866] · 196 ← see A1
│  ├─ tap p[877] · 494 ← see A1
│  └─ tap p[888] · 359 ← see A1
├─ tap p[673] · 131 ← see A6
├─ tap p[709] · 1717 ← see A6
├─ tap p[723] · 3229 ← see A6
├─ tap p[734] · 1145 ← see A9
├─ tap p[745] · 2037 ← see A10
├─ tap p[756] · 320 ← see A11
├─ tap p[767] · 919 ← see A12
├─ tap p[778] · 351 ← see A18
├─ tap p[789] · 1549 ← see A19
├─ tap p[800] · 3407 ← see A19
├─ tap p[811] · 399 ← see A20
├─ tap p[822] · 1055 ← see A21
├─ tap p[833] · 2940 ← see A21
├─ tap p[844] · 1276 ← see A22
├─ tap p[855] · 929 ← see A23
├─ tap p[866] · 196 ← see A1
├─ tap p[877] · 494 ← see A1
└─ tap p[888] · 359 ← see A1
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 1087 ← see A6
   │  ├─ tap p[1649] · 2478 ← see A6
   │  ├─ tap p[1662] · 341 ← see A9
   │  ├─ tap p[1672] · 756 ← see A10
   │  ├─ tap p[1682] · 3176 ← see A10
   │  ├─ tap p[1692] · 1422 ← see A11
   │  ├─ tap p[1702] · 1858 ← see A12
   │  ├─ tap p[1712] · 462 ← see A19
   │  ├─ tap p[1722] · 2362 ← see A19
   │  ├─ tap p[1732] · 4342 ← see A19
   │  ├─ tap p[1742] · 152 ← see A21
   │  ├─ tap p[1752] · 2037 ← see A21
   │  ├─ tap p[1762] · 404 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 1701 ← see A23
   │  ├─ tap p[1792] · 476 ← see A1
   │  ├─ tap p[1802] · 424 ← see A1
   │  └─ tap p[1812] · 391 ← see A1
   ├─ tap p[1613] · 1087 ← see A6
   ├─ tap p[1649] · 2478 ← see A6
   ├─ tap p[1662] · 341 ← see A9
   ├─ tap p[1672] · 756 ← see A10
   ├─ tap p[1682] · 3176 ← see A10
   ├─ tap p[1692] · 1422 ← see A11
   ├─ tap p[1702] · 1858 ← see A12
   ├─ tap p[1712] · 462 ← see A19
   ├─ tap p[1722] · 2362 ← see A19
   ├─ tap p[1732] · 4342 ← see A19
   ├─ tap p[1742] · 152 ← see A21
   ├─ tap p[1752] · 2037 ← see A21
   ├─ tap p[1762] · 404 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 1701 ← see A23
   ├─ tap p[1792] · 476 ← see A1
   ├─ tap p[1802] · 424 ← see A1
   └─ tap p[1812] · 391 ← see A1
Branch A2 · p[81]
├─ tap p[14] · 341 ← see A1
└─ tap p[48] · 236 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-45",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={329,556893,{14,21,36,44,53,60,74,82,97,104,113,120},{{544,15,571065,555932},{416,15,571664,554305,144}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-45",
        {},
        {6,20,164,5888,4,20},
        {10,10,6,6,6,6,10,10,6,6,6,6},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {102268,7,10,6},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {524,25,false,true},
        // Factory duration calculation in controller cycles.
        1787};

// SOFT KNOB → RT LOW, RT MID, XOVER. Slopes in 1/256 step from knob zero.
static constexpr SoftRoute70 soft[]={{10,12},{11,116},{12,148}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,553,"FX ADJ + 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,575,"SOFT KNOB 127"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,527,"SIZE 29.8 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,428,390,"PDELAY  10 MS"), Graph, Normal, {
        {14, Predelay70, {{390,35795}}},
        {1017, Predelay70, {{390,35795}}},
    }},
    {dial(6,497,527,524,"HC 11.1 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,490,521,494,"RT LOW   .46 S"), Graph, RoomRT, {}},
    {dial(11,438,469,469,"RT MID   29 S"), Graph, RoomRT, {}},
    {dial(12,424,454,454,"XOVER 15.0 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,514,"RT HC 4.45 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,503,"RTL STOP .59 S"), Controller, Normal, {}},
    {dial(15,496,527,510,"RTM STOP 1.1 S"), Controller, Normal, {}},
    {dial(20,462,561,504,"DIFFUSION 42"), Graph, RoomFilter, {}},
    {dial(21,462,561,561,"ATTACK 99"), Controller, Normal, {}},
    {dial(22,462,561,535,"DEFINITION 73"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,506,"L1 RFL -14 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,512,"L2 RFL -9.0 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,510,"L3 RFL -10 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,512,"R1 RFL -9.0 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,519,"R2 RFL -5.5 DB"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,518,"R3 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,537,432,"L1 RFL 5.77 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,537,452,"L2 RFL 14.5 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,537,444,"L3 RFL 10.4 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,537,451,"R1 RFL 13.9 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,537,448,"R2 RFL 12.4 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,537,446,"R3 RFL 11.5 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-45",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-45","3-45 VOX CHAMBER",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
