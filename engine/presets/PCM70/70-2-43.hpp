#pragma once
// PCM70 · 70-2-43 · 2-43 GATED CHAMBER
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_43 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-43 GATED CHAMBER
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ GATE → раздельные полосы LOW и MID → STOP
GATE · уровни 29 → 0, позиция 388, период 178, шаг 7, групп 6.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      505   SIZE 14.2 M             Graph · ChamberSize70
   4     384 … 639      388   GATE  72 MS             Graph · GateTime
   5     385 … 638      398   PDELAY  26 MS           Graph
   6     497 … 527      523   HC 10.0 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      525   RT LOW   4.4 S          Graph · RoomRT
  11     496 … 527      525   RT MID   4.4 S          Graph · RoomRT
  12     497 … 527      504   XOVER 1.55 KHZ          Controller
  13     496 … 527      525   RT HC 12.3 KHZ          Controller
  14     496 … 527      496   RTL STOP .10 S          Controller
  15     496 … 527      496   RTM STOP .10 S          Controller
  20     462 … 561      527   DIFFUSION 65            Graph · RoomFilter
  21     462 … 561      532   ATTACK 70               Controller
  22     462 … 561      482   DEFINITION 20           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 661      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 661      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 661      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 661      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 661      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 661      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 63 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 322 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 185 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 3 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 112 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 885 ← см. A1
│  │  │  │  └─ отвод p[100] · 185 ← ↩ A4
│  │  │  ├─ отвод p[118] · 3 ← см. A3
│  │  │  ├─ отвод p[173] · 1055 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 1070 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 1560 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 1070 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 1560 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 563 ← см. A20
│  │  │  │     └─ отвод p[1393] · 2138 ← см. A19
│  │  │  └─ отвод p[272] · 322 ← ↩ A5
│  │  ├─ отвод p[100] · 185 ← см. A4
│  │  ├─ отвод p[118] · 3 ← см. A3
│  │  └─ отвод p[173] · 1055 ← см. A23
│  ├─ отвод p[709] · 818 ← см. A6
│  ├─ отвод p[723] · 1538 ← см. A6
│  ├─ отвод p[734] · 545 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410]
│  │  │  └─ отвод p[343] · 1803 ← см. A6
│  │  └─ отвод p[490] · 570 ← ↩ A9
│  ├─ отвод p[745] · 970 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 570 ← см. A9
│  │  └─ отвод p[381] · 1 ← см. A7
│  ├─ отвод p[756] · 152 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 1555 ← см. A10
│  │  └─ отвод p[599] · 712 ← ↩ A11
│  ├─ отвод p[767] · 438 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 712 ← см. A11
│  │  └─ отвод p[561] · 1555 ← см. A10
│  ├─ отвод p[778] · 167 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 1108 ← см. A12
│  │  ├─ отвод p[1125] · 155 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 2 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 98 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 885 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 98 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 885 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 155 ← ↩ A16
│  │  ├─ отвод p[1144] · 2 ← см. A15
│  │  └─ отвод p[1323] · 292 ← ↩ A18
│  ├─ отвод p[789] · 738 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 292 ← см. A18
│  │  ├─ отвод p[1199] · 1108 ← см. A12
│  │  ├─ отвод p[1125] · 155 ← см. A16
│  │  └─ отвод p[1144] · 2 ← см. A15
│  ├─ отвод p[800] · 1623 ← см. A19
│  ├─ отвод p[811] · 190 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 2138 ← см. A19
│  │  └─ отвод p[1431] · 563 ← ↩ A20
│  ├─ отвод p[822] · 502 ← см. A21
│  ├─ отвод p[833] · 1400 ← см. A21
│  ├─ отвод p[844] · 607 ← см. A22
│  ├─ отвод p[855] · 442 ← см. A23
│  ├─ отвод p[100] · 185 ← см. A4
│  └─ отвод p[118] · 3 ← см. A3
├─ отвод p[673] · 63 ← см. A6
├─ отвод p[709] · 818 ← см. A6
├─ отвод p[723] · 1538 ← см. A6
├─ отвод p[734] · 545 ← см. A9
├─ отвод p[745] · 970 ← см. A10
├─ отвод p[756] · 152 ← см. A11
├─ отвод p[767] · 438 ← см. A12
├─ отвод p[778] · 167 ← см. A18
├─ отвод p[789] · 738 ← см. A19
├─ отвод p[800] · 1623 ← см. A19
├─ отвод p[811] · 190 ← см. A20
├─ отвод p[822] · 502 ← см. A21
├─ отвод p[833] · 1400 ← см. A21
├─ отвод p[844] · 607 ← см. A22
├─ отвод p[855] · 442 ← см. A23
├─ отвод p[100] · 185 ← см. A4
└─ отвод p[118] · 3 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 518 ← см. A6
   │  ├─ отвод p[1649] · 1180 ← см. A6
   │  ├─ отвод p[1662] · 162 ← см. A9
   │  ├─ отвод p[1672] · 360 ← см. A10
   │  ├─ отвод p[1682] · 1512 ← см. A10
   │  ├─ отвод p[1692] · 677 ← см. A11
   │  ├─ отвод p[1702] · 885 ← см. A12
   │  ├─ отвод p[1712] · 220 ← см. A19
   │  ├─ отвод p[1722] · 1125 ← см. A19
   │  ├─ отвод p[1732] · 2068 ← см. A19
   │  ├─ отвод p[1742] · 72 ← см. A21
   │  ├─ отвод p[1752] · 970 ← см. A21
   │  ├─ отвод p[1762] · 192 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 810 ← см. A23
   │  ├─ отвод p[1125] · 155 ← см. A16
   │  └─ отвод p[1144] · 2 ← см. A15
   ├─ отвод p[1613] · 518 ← см. A6
   ├─ отвод p[1649] · 1180 ← см. A6
   ├─ отвод p[1662] · 162 ← см. A9
   ├─ отвод p[1672] · 360 ← см. A10
   ├─ отвод p[1682] · 1512 ← см. A10
   ├─ отвод p[1692] · 677 ← см. A11
   ├─ отвод p[1702] · 885 ← см. A12
   ├─ отвод p[1712] · 220 ← см. A19
   ├─ отвод p[1722] · 1125 ← см. A19
   ├─ отвод p[1732] · 2068 ← см. A19
   ├─ отвод p[1742] · 72 ← см. A21
   ├─ отвод p[1752] · 970 ← см. A21
   ├─ отвод p[1762] · 192 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 810 ← см. A23
   ├─ отвод p[1125] · 155 ← см. A16
   └─ отвод p[1144] · 2 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 885 ← см. A1
└─ отвод p[48] · 112 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-43",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Gain when signal is high, gain on release, hold position, period, lane spacing.
static constexpr GateSpec gate={29,0,388,178,7,6,{
    {184,185,189,190,195,196,201,202,208,218},
    {450,451,455,456,461,462,467,468,474,481},
    {572,573,577,578,582,583,588,589,595,607},
    {1210,1211,1215,1216,1221,1222,1227,1228,1234,1244},
    {1404,1405,1409,1410,1414,1415,1420,1421,1427,1439},
    {1516,1517,1521,1522,1526,1527,1532,1533,1539,1550},
}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={353,559236,{14,21,35,42,50,57,71,78,92,99,107,114},{{352,1,560734,561627},{512,1,563229,558069},{512,1,563229,558069},{192,3,563376,560542},{208,3,561164,558897},{512,1,563229,558069},{336,3,560734,557559,40},{512,1,563229,558069},{416,2,562642,557017},{144,3,562036,560276}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-43",
        {},
        {4,3,1092,5888,2,3},
        {16,16,16,16,16,16,16,16,16,16,16,16},12,0,0,roomGains,&service,&gate,
        // RT MID scale Q8, short decay period and two feedback limits.
        {49020,3,16,16}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,505,"SIZE 14.2 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,388,"GATE  72 MS"), Graph, GateTime, {}},
    {dial(5,385,638,398,"PDELAY  26 MS"), Graph, Normal, {
        {14, Predelay70, {{398,49279}}},
        {1017, Predelay70, {{398,49279}}},
    }},
    {dial(6,497,527,523,"HC 10.0 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,525,"RT LOW   4.4 S"), Graph, RoomRT, {}},
    {dial(11,496,527,525,"RT MID   4.4 S"), Graph, RoomRT, {}},
    {dial(12,497,527,504,"XOVER 1.55 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,525,"RT HC 12.3 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .10 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .10 S"), Controller, Normal, {}},
    {dial(20,462,561,527,"DIFFUSION 65"), Graph, RoomFilter, {}},
    {dial(21,462,561,532,"ATTACK 70"), Controller, Normal, {}},
    {dial(22,462,561,482,"DEFINITION 20"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,661,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,661,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,661,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,661,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,661,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,661,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-43",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-43","2-43 GATED CHAMBER",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
