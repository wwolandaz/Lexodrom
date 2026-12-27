#pragma once
// PCM70 · 70-3-42 · 3-42 SNARE CHAMBER
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_42 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-42 SNARE CHAMBER
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      554   FX ADJ + 3 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      520   SIZE 24.8 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 495      385   PDELAY   0 MS           Graph
   6     497 … 527      516   HC 5.28 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      504   RT LOW   .51 S          Graph · RoomRT
  11     496 … 527      499   RT MID   .31 S          Graph · RoomRT
  12     497 … 527      523   XOVER 10.0 KHZ          Controller
  13     496 … 527      521   RT HC 8.19 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.9 S          Controller
  15     496 … 527      518   RTM STOP 1.9 S          Controller
  20     462 … 561      499   DIFFUSION 37            Graph · RoomFilter
  21     462 … 561      473   ATTACK 11               Controller
  22     462 … 561      553   DEFINITION 91           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      525   L1 RFL -2.5 DB          Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      511   R1 RFL -9.5 DB          Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 603      484   L1 RFL 37.0 MS          Graph · ReflectTime70
  42     400 … 603      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 603      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 603      459   R1 RFL 18.4 MS          Graph · ReflectTime70
  45     400 … 603      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 603      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 109 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 564 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 324 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 5 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 196 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 1 ← см. A1
│  │  │  │  └─ отвод p[100] · 324 ← ↩ A4
│  │  │  ├─ отвод p[118] · 5 ← см. A3
│  │  │  ├─ отвод p[173] · 1846 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 1873 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 2730 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 1873 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 2730 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 984 ← см. A20
│  │  │  │     └─ отвод p[1393] · 3741 ← см. A19
│  │  │  └─ отвод p[272] · 564 ← ↩ A5
│  │  ├─ отвод p[100] · 324 ← см. A4
│  │  ├─ отвод p[118] · 5 ← см. A3
│  │  └─ отвод p[173] · 1846 ← см. A23
│  ├─ отвод p[709] · 1431 ← см. A6
│  ├─ отвод p[723] · 2691 ← см. A6
│  ├─ отвод p[734] · 954 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 3154 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  ├─ отвод p[429] · 1 ← A8 · p[478] · сумма
│  │  │  ├─ отвод p[381] · 1 ← см. A7
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 998 ← ↩ A9
│  ├─ отвод p[745] · 1697 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 998 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 267 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 2721 ← см. A10
│  │  └─ отвод p[599] · 1247 ← ↩ A11
│  ├─ отвод p[767] · 766 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 1247 ← см. A11
│  │  └─ отвод p[561] · 2721 ← см. A10
│  ├─ отвод p[778] · 293 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 1938 ← см. A12
│  │  ├─ отвод p[1125] · 271 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 4 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 171 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 1 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 171 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 271 ← ↩ A16
│  │  ├─ отвод p[1144] · 4 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1199] · 1938 ← см. A12
│  │  │  ├─ отвод p[1125] · 271 ← см. A16
│  │  │  ├─ отвод p[1144] · 4 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 512 ← ↩ A18
│  ├─ отвод p[789] · 1291 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 512 ← см. A18
│  │  ├─ отвод p[1199] · 1938 ← см. A12
│  │  ├─ отвод p[1125] · 271 ← см. A16
│  │  ├─ отвод p[1144] · 4 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 2839 ← см. A19
│  ├─ отвод p[811] · 332 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 3741 ← см. A19
│  │  └─ отвод p[1431] · 984 ← ↩ A20
│  ├─ отвод p[822] · 880 ← см. A21
│  ├─ отвод p[833] · 2450 ← см. A21
│  ├─ отвод p[844] · 1063 ← см. A22
│  ├─ отвод p[855] · 774 ← см. A23
│  ├─ отвод p[866] · 1252 ← см. A1
│  ├─ отвод p[100] · 324 ← см. A4
│  └─ отвод p[118] · 5 ← см. A3
├─ отвод p[673] · 109 ← см. A6
├─ отвод p[709] · 1431 ← см. A6
├─ отвод p[723] · 2691 ← см. A6
├─ отвод p[734] · 954 ← см. A9
├─ отвод p[745] · 1697 ← см. A10
├─ отвод p[756] · 267 ← см. A11
├─ отвод p[767] · 766 ← см. A12
├─ отвод p[778] · 293 ← см. A18
├─ отвод p[789] · 1291 ← см. A19
├─ отвод p[800] · 2839 ← см. A19
├─ отвод p[811] · 332 ← см. A20
├─ отвод p[822] · 880 ← см. A21
├─ отвод p[833] · 2450 ← см. A21
├─ отвод p[844] · 1063 ← см. A22
├─ отвод p[855] · 774 ← см. A23
├─ отвод p[866] · 1252 ← см. A1
├─ отвод p[100] · 324 ← см. A4
└─ отвод p[118] · 5 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 906 ← см. A6
   │  ├─ отвод p[1649] · 2065 ← см. A6
   │  ├─ отвод p[1662] · 285 ← см. A9
   │  ├─ отвод p[1672] · 630 ← см. A10
   │  ├─ отвод p[1682] · 2647 ← см. A10
   │  ├─ отвод p[1692] · 1186 ← см. A11
   │  ├─ отвод p[1702] · 1549 ← см. A12
   │  ├─ отвод p[1712] · 385 ← см. A19
   │  ├─ отвод p[1722] · 1969 ← см. A19
   │  ├─ отвод p[1732] · 3618 ← см. A19
   │  ├─ отвод p[1742] · 127 ← см. A21
   │  ├─ отвод p[1752] · 1698 ← см. A21
   │  ├─ отвод p[1762] · 337 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 1417 ← см. A23
   │  ├─ отвод p[1792] · 630 ← см. A1
   │  ├─ отвод p[1125] · 271 ← см. A16
   │  └─ отвод p[1144] · 4 ← см. A15
   ├─ отвод p[1613] · 906 ← см. A6
   ├─ отвод p[1649] · 2065 ← см. A6
   ├─ отвод p[1662] · 285 ← см. A9
   ├─ отвод p[1672] · 630 ← см. A10
   ├─ отвод p[1682] · 2647 ← см. A10
   ├─ отвод p[1692] · 1186 ← см. A11
   ├─ отвод p[1702] · 1549 ← см. A12
   ├─ отвод p[1712] · 385 ← см. A19
   ├─ отвод p[1722] · 1969 ← см. A19
   ├─ отвод p[1732] · 3618 ← см. A19
   ├─ отвод p[1742] · 127 ← см. A21
   ├─ отвод p[1752] · 1698 ← см. A21
   ├─ отвод p[1762] · 337 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 1417 ← см. A23
   ├─ отвод p[1792] · 630 ← см. A1
   ├─ отвод p[1125] · 271 ← см. A16
   └─ отвод p[1144] · 4 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 1 ← см. A1
└─ отвод p[48] · 196 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={426,562132,{14,21,36,44,53,60,74,82,97,104,113,120},{{464,4,562936,558345},{272,4,562495,558644}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-42",
        {},
        {2,6,16384,5888,2,6},
        {2,2,1,1,1,1,2,2,1,1,1,1},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {85628,6,2,1},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {484,16,false,true},
        // Factory duration calculation in controller cycles.
        1790};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,554,"FX ADJ + 3 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,520,"SIZE 24.8 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,495,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,40599}}},
        {1017, Predelay70, {{385,40599}}},
    }},
    {dial(6,497,527,516,"HC 5.28 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,504,"RT LOW   .51 S"), Graph, RoomRT, {}},
    {dial(11,496,527,499,"RT MID   .31 S"), Graph, RoomRT, {}},
    {dial(12,497,527,523,"XOVER 10.0 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,521,"RT HC 8.19 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.9 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.9 S"), Controller, Normal, {}},
    {dial(20,462,561,499,"DIFFUSION 37"), Graph, RoomFilter, {}},
    {dial(21,462,561,473,"ATTACK 11"), Controller, Normal, {}},
    {dial(22,462,561,553,"DEFINITION 91"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,525,"L1 RFL -2.5 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,511,"R1 RFL -9.5 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,603,484,"L1 RFL 37.0 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,603,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,603,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,603,459,"R1 RFL 18.4 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,603,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,603,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-42",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-42","3-42 SNARE CHAMBER",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
