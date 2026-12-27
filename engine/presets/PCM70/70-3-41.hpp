#pragma once
// PCM70 · 70-3-41 · 3-41 LOCKER ROOM
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_41 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-41 LOCKER ROOM
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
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

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 75 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 387 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 222 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 3 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 135 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 885 ← см. A1
│  │  │  │  └─ отвод p[100] · 222 ← ↩ A4
│  │  │  ├─ отвод p[118] · 3 ← см. A3
│  │  │  ├─ отвод p[173] · 1266 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 1284 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 1872 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 1284 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 1872 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 675 ← см. A20
│  │  │  │     └─ отвод p[1393] · 2565 ← см. A19
│  │  │  └─ отвод p[272] · 387 ← ↩ A5
│  │  ├─ отвод p[100] · 222 ← см. A4
│  │  ├─ отвод p[118] · 3 ← см. A3
│  │  └─ отвод p[173] · 1266 ← см. A23
│  ├─ отвод p[709] · 981 ← см. A6
│  ├─ отвод p[723] · 1845 ← см. A6
│  ├─ отвод p[734] · 654 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 2163 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  ├─ отвод p[429] · 1 ← A8 · p[478] · сумма
│  │  │  ├─ отвод p[381] · 1 ← см. A7
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 684 ← ↩ A9
│  ├─ отвод p[745] · 1164 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 684 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 183 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 1866 ← см. A10
│  │  └─ отвод p[599] · 855 ← ↩ A11
│  ├─ отвод p[767] · 525 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 855 ← см. A11
│  │  └─ отвод p[561] · 1866 ← см. A10
│  ├─ отвод p[778] · 201 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 1329 ← см. A12
│  │  ├─ отвод p[1125] · 186 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 3 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 117 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 885 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 117 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 885 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 186 ← ↩ A16
│  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1199] · 1329 ← см. A12
│  │  │  ├─ отвод p[1125] · 186 ← см. A16
│  │  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 351 ← ↩ A18
│  ├─ отвод p[789] · 885 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 351 ← см. A18
│  │  ├─ отвод p[1199] · 1329 ← см. A12
│  │  ├─ отвод p[1125] · 186 ← см. A16
│  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 1947 ← см. A19
│  ├─ отвод p[811] · 228 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 2565 ← см. A19
│  │  └─ отвод p[1431] · 675 ← ↩ A20
│  ├─ отвод p[822] · 603 ← см. A21
│  ├─ отвод p[833] · 1680 ← см. A21
│  ├─ отвод p[844] · 729 ← см. A22
│  ├─ отвод p[855] · 531 ← см. A23
│  ├─ отвод p[866] · 441 ← см. A1
│  ├─ отвод p[877] · 1084 ← см. A1
│  ├─ отвод p[100] · 222 ← см. A4
│  └─ отвод p[118] · 3 ← см. A3
├─ отвод p[673] · 75 ← см. A6
├─ отвод p[709] · 981 ← см. A6
├─ отвод p[723] · 1845 ← см. A6
├─ отвод p[734] · 654 ← см. A9
├─ отвод p[745] · 1164 ← см. A10
├─ отвод p[756] · 183 ← см. A11
├─ отвод p[767] · 525 ← см. A12
├─ отвод p[778] · 201 ← см. A18
├─ отвод p[789] · 885 ← см. A19
├─ отвод p[800] · 1947 ← см. A19
├─ отвод p[811] · 228 ← см. A20
├─ отвод p[822] · 603 ← см. A21
├─ отвод p[833] · 1680 ← см. A21
├─ отвод p[844] · 729 ← см. A22
├─ отвод p[855] · 531 ← см. A23
├─ отвод p[866] · 441 ← см. A1
├─ отвод p[877] · 1084 ← см. A1
├─ отвод p[100] · 222 ← см. A4
└─ отвод p[118] · 3 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 621 ← см. A6
   │  ├─ отвод p[1649] · 1416 ← см. A6
   │  ├─ отвод p[1662] · 195 ← см. A9
   │  ├─ отвод p[1672] · 432 ← см. A10
   │  ├─ отвод p[1682] · 1815 ← см. A10
   │  ├─ отвод p[1692] · 813 ← см. A11
   │  ├─ отвод p[1702] · 1062 ← см. A12
   │  ├─ отвод p[1712] · 264 ← см. A19
   │  ├─ отвод p[1722] · 1350 ← см. A19
   │  ├─ отвод p[1732] · 2481 ← см. A19
   │  ├─ отвод p[1742] · 87 ← см. A21
   │  ├─ отвод p[1752] · 1164 ← см. A21
   │  ├─ отвод p[1762] · 231 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 972 ← см. A23
   │  ├─ отвод p[1792] · 630 ← см. A1
   │  ├─ отвод p[1802] · 1862 ← см. A1
   │  ├─ отвод p[1125] · 186 ← см. A16
   │  └─ отвод p[1144] · 3 ← см. A15
   ├─ отвод p[1613] · 621 ← см. A6
   ├─ отвод p[1649] · 1416 ← см. A6
   ├─ отвод p[1662] · 195 ← см. A9
   ├─ отвод p[1672] · 432 ← см. A10
   ├─ отвод p[1682] · 1815 ← см. A10
   ├─ отвод p[1692] · 813 ← см. A11
   ├─ отвод p[1702] · 1062 ← см. A12
   ├─ отвод p[1712] · 264 ← см. A19
   ├─ отвод p[1722] · 1350 ← см. A19
   ├─ отвод p[1732] · 2481 ← см. A19
   ├─ отвод p[1742] · 87 ← см. A21
   ├─ отвод p[1752] · 1164 ← см. A21
   ├─ отвод p[1762] · 231 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 972 ← см. A23
   ├─ отвод p[1792] · 630 ← см. A1
   ├─ отвод p[1802] · 1862 ← см. A1
   ├─ отвод p[1125] · 186 ← см. A16
   └─ отвод p[1144] · 3 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 885 ← см. A1
└─ отвод p[48] · 135 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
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

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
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
