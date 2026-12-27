#pragma once
// PCM70 · 70-2-42 · 2-42 TILED ROOM
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_42 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-42 TILED ROOM
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      497   SIZE  8.5 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      387   PDELAY   4 MS           Graph
   6     497 … 527      523   HC 10.0 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      519   RT LOW   .78 S          Graph · RoomRT
  11     496 … 527      517   RT MID   .62 S          Graph · RoomRT
  12     497 … 527      511   XOVER 3.41 KHZ          Controller
  13     496 … 527      522   RT HC 9.02 KHZ          Controller
  14     496 … 527      496   RTL STOP .06 S          Controller
  15     496 … 527      496   RTM STOP .06 S          Controller
  20     462 … 561      497   DIFFUSION 35            Graph · RoomFilter
  21     462 … 561      462   ATTACK  0               Controller
  22     462 … 561      513   DEFINITION 51           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      522   L1 RFL -4.0 DB          Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      522   R1 RFL -4.0 DB          Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 680      414   L1 RFL 1.27 MS          Graph · ReflectTime70
  42     400 … 680      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 680      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 680      425   R1 RFL 3.64 MS          Graph · ReflectTime70
  45     400 … 680      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 680      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 38 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 193 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 111 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 2 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 67 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 137 ← см. A1
│  │  │  │  └─ отвод p[100] · 111 ← ↩ A4
│  │  │  ├─ отвод p[118] · 2 ← см. A3
│  │  │  ├─ отвод p[173] · 633 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 642 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 936 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 642 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 936 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 338 ← см. A20
│  │  │  │     └─ отвод p[1393] · 1283 ← см. A19
│  │  │  └─ отвод p[272] · 193 ← ↩ A5
│  │  ├─ отвод p[100] · 111 ← см. A4
│  │  ├─ отвод p[118] · 2 ← см. A3
│  │  └─ отвод p[173] · 633 ← см. A23
│  ├─ отвод p[709] · 491 ← см. A6
│  ├─ отвод p[723] · 923 ← см. A6
│  ├─ отвод p[734] · 327 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 1082 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  ├─ отвод p[429] · 1 ← A8 · p[478] · сумма
│  │  │  ├─ отвод p[381] · 1 ← см. A7
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 342 ← ↩ A9
│  ├─ отвод p[745] · 582 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 342 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 91 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 933 ← см. A10
│  │  └─ отвод p[599] · 427 ← ↩ A11
│  ├─ отвод p[767] · 263 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 427 ← см. A11
│  │  └─ отвод p[561] · 933 ← см. A10
│  ├─ отвод p[778] · 100 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 665 ← см. A12
│  │  ├─ отвод p[1125] · 93 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 1 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 59 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 137 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 59 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 137 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 93 ← ↩ A16
│  │  ├─ отвод p[1144] · 1 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1199] · 665 ← см. A12
│  │  │  ├─ отвод p[1125] · 93 ← см. A16
│  │  │  ├─ отвод p[1144] · 1 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 175 ← ↩ A18
│  ├─ отвод p[789] · 443 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 175 ← см. A18
│  │  ├─ отвод p[1199] · 665 ← см. A12
│  │  ├─ отвод p[1125] · 93 ← см. A16
│  │  ├─ отвод p[1144] · 1 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 974 ← см. A19
│  ├─ отвод p[811] · 114 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 1283 ← см. A19
│  │  └─ отвод p[1431] · 338 ← ↩ A20
│  ├─ отвод p[822] · 301 ← см. A21
│  ├─ отвод p[833] · 840 ← см. A21
│  ├─ отвод p[844] · 364 ← см. A22
│  ├─ отвод p[855] · 265 ← см. A23
│  ├─ отвод p[866] · 44 ← см. A1
│  ├─ отвод p[100] · 111 ← см. A4
│  └─ отвод p[118] · 2 ← см. A3
├─ отвод p[673] · 38 ← см. A6
├─ отвод p[709] · 491 ← см. A6
├─ отвод p[723] · 923 ← см. A6
├─ отвод p[734] · 327 ← см. A9
├─ отвод p[745] · 582 ← см. A10
├─ отвод p[756] · 91 ← см. A11
├─ отвод p[767] · 263 ← см. A12
├─ отвод p[778] · 100 ← см. A18
├─ отвод p[789] · 443 ← см. A19
├─ отвод p[800] · 974 ← см. A19
├─ отвод p[811] · 114 ← см. A20
├─ отвод p[822] · 301 ← см. A21
├─ отвод p[833] · 840 ← см. A21
├─ отвод p[844] · 364 ← см. A22
├─ отвод p[855] · 265 ← см. A23
├─ отвод p[866] · 44 ← см. A1
├─ отвод p[100] · 111 ← см. A4
└─ отвод p[118] · 2 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 311 ← см. A6
   │  ├─ отвод p[1649] · 708 ← см. A6
   │  ├─ отвод p[1662] · 97 ← см. A9
   │  ├─ отвод p[1672] · 216 ← см. A10
   │  ├─ отвод p[1682] · 907 ← см. A10
   │  ├─ отвод p[1692] · 406 ← см. A11
   │  ├─ отвод p[1702] · 531 ← см. A12
   │  ├─ отвод p[1712] · 132 ← см. A19
   │  ├─ отвод p[1722] · 675 ← см. A19
   │  ├─ отвод p[1732] · 1241 ← см. A19
   │  ├─ отвод p[1742] · 43 ← см. A21
   │  ├─ отвод p[1752] · 582 ← см. A21
   │  ├─ отвод p[1762] · 115 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 486 ← см. A23
   │  ├─ отвод p[1792] · 124 ← см. A1
   │  ├─ отвод p[1125] · 93 ← см. A16
   │  └─ отвод p[1144] · 1 ← см. A15
   ├─ отвод p[1613] · 311 ← см. A6
   ├─ отвод p[1649] · 708 ← см. A6
   ├─ отвод p[1662] · 97 ← см. A9
   ├─ отвод p[1672] · 216 ← см. A10
   ├─ отвод p[1682] · 907 ← см. A10
   ├─ отвод p[1692] · 406 ← см. A11
   ├─ отвод p[1702] · 531 ← см. A12
   ├─ отвод p[1712] · 132 ← см. A19
   ├─ отвод p[1722] · 675 ← см. A19
   ├─ отвод p[1732] · 1241 ← см. A19
   ├─ отвод p[1742] · 43 ← см. A21
   ├─ отвод p[1752] · 582 ← см. A21
   ├─ отвод p[1762] · 115 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 486 ← см. A23
   ├─ отвод p[1792] · 124 ← см. A1
   ├─ отвод p[1125] · 93 ← см. A16
   └─ отвод p[1144] · 1 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 137 ← см. A1
└─ отвод p[48] · 67 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={156,554496,{14,21,35,42,50,57,71,78,92,99,107,114},{{32,2,563817,557559,16},{544,1,563523,556414}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-42",
        {},
        {4,2,7281,5888,2,2},
        {16,16,11,11,11,11,16,16,11,11,11,11},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {29466,2,16,11},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {513,50,false,false},
        // Factory duration calculation in controller cycles.
        1763};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,497,"SIZE  8.5 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,387,"PDELAY   4 MS"), Graph, Normal, {
        {14, Predelay70, {{387,55128}}},
        {1017, Predelay70, {{387,55128}}},
    }},
    {dial(6,497,527,523,"HC 10.0 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,519,"RT LOW   .78 S"), Graph, RoomRT, {}},
    {dial(11,496,527,517,"RT MID   .62 S"), Graph, RoomRT, {}},
    {dial(12,497,527,511,"XOVER 3.41 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,522,"RT HC 9.02 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .06 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .06 S"), Controller, Normal, {}},
    {dial(20,462,561,497,"DIFFUSION 35"), Graph, RoomFilter, {}},
    {dial(21,462,561,462,"ATTACK  0"), Controller, Normal, {}},
    {dial(22,462,561,513,"DEFINITION 51"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,522,"L1 RFL -4.0 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,522,"R1 RFL -4.0 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,680,414,"L1 RFL 1.27 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,680,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,680,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,680,425,"R1 RFL 3.64 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,680,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,680,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-42",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-42","2-42 TILED ROOM",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
