#pragma once
// PCM70 · 70-2-41 · 2-41 SMALL ROOM
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_41 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-41 SMALL ROOM
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      502   SIZE 12.0 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      391   PDELAY  12 MS           Graph
   6     497 … 527      519   HC 6.83 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      516   RT LOW   .74 S          Graph · RoomRT
  11     496 … 527      514   RT MID   .61 S          Graph · RoomRT
  12     497 … 527      502   XOVER 1.12 KHZ          Controller
  13     496 … 527      520   RT HC 7.47 KHZ          Controller
  14     496 … 527      518   RTL STOP .91 S          Controller
  15     496 … 527      518   RTM STOP .91 S          Controller
  20     462 … 561      522   DIFFUSION 60            Graph · RoomFilter
  21     462 … 561      504   ATTACK 42               Controller
  22     462 … 561      492   DEFINITION 30           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 668      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 668      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 668      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 668      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 668      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 668      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 53 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 274 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 158 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 2 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 95 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 409 ← см. A1
│  │  │  │  └─ отвод p[100] · 158 ← ↩ A4
│  │  │  ├─ отвод p[118] · 2 ← см. A3
│  │  │  ├─ отвод p[173] · 897 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 909 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 1326 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 909 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 1326 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 478 ← см. A20
│  │  │  │     └─ отвод p[1393] · 1817 ← см. A19
│  │  │  └─ отвод p[272] · 274 ← ↩ A5
│  │  ├─ отвод p[100] · 158 ← см. A4
│  │  ├─ отвод p[118] · 2 ← см. A3
│  │  └─ отвод p[173] · 897 ← см. A23
│  ├─ отвод p[709] · 695 ← см. A6
│  ├─ отвод p[723] · 1307 ← см. A6
│  ├─ отвод p[734] · 463 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 1532 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  ├─ отвод p[429] · 1 ← A8 · p[478] · сумма
│  │  │  ├─ отвод p[381] · 1 ← см. A7
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 484 ← ↩ A9
│  ├─ отвод p[745] · 825 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 484 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 130 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 1322 ← см. A10
│  │  └─ отвод p[599] · 606 ← ↩ A11
│  ├─ отвод p[767] · 372 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 606 ← см. A11
│  │  └─ отвод p[561] · 1322 ← см. A10
│  ├─ отвод p[778] · 142 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 941 ← см. A12
│  │  ├─ отвод p[1125] · 131 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 2 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 83 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 409 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 83 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 409 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 131 ← ↩ A16
│  │  ├─ отвод p[1144] · 2 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1199] · 941 ← см. A12
│  │  │  ├─ отвод p[1125] · 131 ← см. A16
│  │  │  ├─ отвод p[1144] · 2 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 249 ← ↩ A18
│  ├─ отвод p[789] · 627 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 249 ← см. A18
│  │  ├─ отвод p[1199] · 941 ← см. A12
│  │  ├─ отвод p[1125] · 131 ← см. A16
│  │  ├─ отвод p[1144] · 2 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 1379 ← см. A19
│  ├─ отвод p[811] · 161 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 1817 ← см. A19
│  │  └─ отвод p[1431] · 478 ← ↩ A20
│  ├─ отвод p[822] · 427 ← см. A21
│  ├─ отвод p[833] · 1190 ← см. A21
│  ├─ отвод p[844] · 516 ← см. A22
│  ├─ отвод p[855] · 376 ← см. A23
│  ├─ отвод p[100] · 158 ← см. A4
│  └─ отвод p[118] · 2 ← см. A3
├─ отвод p[673] · 53 ← см. A6
├─ отвод p[709] · 695 ← см. A6
├─ отвод p[723] · 1307 ← см. A6
├─ отвод p[734] · 463 ← см. A9
├─ отвод p[745] · 825 ← см. A10
├─ отвод p[756] · 130 ← см. A11
├─ отвод p[767] · 372 ← см. A12
├─ отвод p[778] · 142 ← см. A18
├─ отвод p[789] · 627 ← см. A19
├─ отвод p[800] · 1379 ← см. A19
├─ отвод p[811] · 161 ← см. A20
├─ отвод p[822] · 427 ← см. A21
├─ отвод p[833] · 1190 ← см. A21
├─ отвод p[844] · 516 ← см. A22
├─ отвод p[855] · 376 ← см. A23
├─ отвод p[100] · 158 ← см. A4
└─ отвод p[118] · 2 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 440 ← см. A6
   │  ├─ отвод p[1649] · 1003 ← см. A6
   │  ├─ отвод p[1662] · 138 ← см. A9
   │  ├─ отвод p[1672] · 306 ← см. A10
   │  ├─ отвод p[1682] · 1286 ← см. A10
   │  ├─ отвод p[1692] · 576 ← см. A11
   │  ├─ отвод p[1702] · 752 ← см. A12
   │  ├─ отвод p[1712] · 187 ← см. A19
   │  ├─ отвод p[1722] · 956 ← см. A19
   │  ├─ отвод p[1732] · 1757 ← см. A19
   │  ├─ отвод p[1742] · 61 ← см. A21
   │  ├─ отвод p[1752] · 824 ← см. A21
   │  ├─ отвод p[1762] · 163 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 689 ← см. A23
   │  ├─ отвод p[1125] · 131 ← см. A16
   │  └─ отвод p[1144] · 2 ← см. A15
   ├─ отвод p[1613] · 440 ← см. A6
   ├─ отвод p[1649] · 1003 ← см. A6
   ├─ отвод p[1662] · 138 ← см. A9
   ├─ отвод p[1672] · 306 ← см. A10
   ├─ отвод p[1682] · 1286 ← см. A10
   ├─ отвод p[1692] · 576 ← см. A11
   ├─ отвод p[1702] · 752 ← см. A12
   ├─ отвод p[1712] · 187 ← см. A19
   ├─ отвод p[1722] · 956 ← см. A19
   ├─ отвод p[1732] · 1757 ← см. A19
   ├─ отвод p[1742] · 61 ← см. A21
   ├─ отвод p[1752] · 824 ← см. A21
   ├─ отвод p[1762] · 163 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 689 ← см. A23
   ├─ отвод p[1125] · 131 ← см. A16
   └─ отвод p[1144] · 2 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 409 ← см. A1
└─ отвод p[48] · 95 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-41",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={414,560526,{14,21,35,42,50,57,71,78,92,99,107,114},{{304,1,562936,557288},{368,1,563229,558373}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-41",
        {},
        {4,2,7281,5888,2,2},
        {16,16,13,13,13,13,16,16,13,13,13,13},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {40742,2,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {884,17,true,false},
        // Factory duration calculation in controller cycles.
        1778};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,502,"SIZE 12.0 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,391,"PDELAY  12 MS"), Graph, Normal, {
        {14, Predelay70, {{391,51668}}},
        {1017, Predelay70, {{391,51668}}},
    }},
    {dial(6,497,527,519,"HC 6.83 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,516,"RT LOW   .74 S"), Graph, RoomRT, {}},
    {dial(11,496,527,514,"RT MID   .61 S"), Graph, RoomRT, {}},
    {dial(12,497,527,502,"XOVER 1.12 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,520,"RT HC 7.47 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP .91 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP .91 S"), Controller, Normal, {}},
    {dial(20,462,561,522,"DIFFUSION 60"), Graph, RoomFilter, {}},
    {dial(21,462,561,504,"ATTACK 42"), Controller, Normal, {}},
    {dial(22,462,561,492,"DEFINITION 30"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,668,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,668,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,668,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,668,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,668,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,668,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-41",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-41","2-41 SMALL ROOM",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
