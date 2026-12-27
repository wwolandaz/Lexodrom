#pragma once
// PCM70 · 70-3-61 · 3-61 INVERSE 2
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_61 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-61 INVERSE 2
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      556   FX ADJ + 5 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      511   DURATION 347            Graph
   4     385 … 578      385   PDELAY   0 MS           Graph
   5     497 … 527      527   HC 15.0 KHZ             Graph · HighCut70
  10     496 … 527      512   LO SLOPE + 0%           Controller
  11     496 … 527      514   MD SLOPE + 8%           Controller
  12     497 … 527      505   XOVER 1.78 KHZ          Controller
  13     496 … 527      516   RT HC 5.28 KHZ          Controller
  20     462 … 561      506   DIFFUSION 44            Controller
  21     462 … 561      561   ATTACK 99               Controller
  22     462 … 561      538   DEFINITION 76           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 645      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 645      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 645      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 645      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 645      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 645      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 81 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 419 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 241 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 3 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 146 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 1 ← см. A1
│  │  │  │  └─ отвод p[100] · 241 ← ↩ A4
│  │  │  ├─ отвод p[118] · 3 ← см. A3
│  │  │  └─ отвод p[272] · 419 ← ↩ A5
│  │  ├─ отвод p[100] · 241 ← см. A4
│  │  └─ отвод p[118] · 3 ← см. A3
│  ├─ отвод p[709] · 1063 ← см. A6
│  ├─ отвод p[723] · 1999 ← см. A6
│  ├─ отвод p[734] · 709 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 2343 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  ├─ отвод p[429] · 1 ← A8 · p[478] · сумма
│  │  │  ├─ отвод p[381] · 1 ← см. A7
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 741 ← ↩ A9
│  ├─ отвод p[745] · 1261 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 741 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 198 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 2022 ← см. A10
│  │  └─ отвод p[599] · 926 ← ↩ A11
│  ├─ отвод p[767] · 569 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 926 ← см. A11
│  │  └─ отвод p[561] · 2022 ← см. A10
│  ├─ отвод p[778] · 217 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1125] · 201 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 3 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 127 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 1 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 127 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 201 ← ↩ A16
│  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1125] · 201 ← см. A16
│  │  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 380 ← ↩ A18
│  ├─ отвод p[789] · 959 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 380 ← см. A18
│  │  ├─ отвод p[1125] · 201 ← см. A16
│  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 2109 ← см. A19
│  ├─ отвод p[811] · 247 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 2779 ← см. A19
│  │  └─ отвод p[1431] · 731 ← ↩ A20
│  ├─ отвод p[822] · 653 ← A21 · p[1524] · сумма
│  │  ├─ отвод p[1431] · 731 ← см. A20
│  │  └─ отвод p[1393] · 2779 ← см. A19
│  ├─ отвод p[833] · 1820 ← см. A21
│  ├─ отвод p[844] · 790 ← A22 · p[1593] · сумма
│  │  ├─ отвод p[1505] · 2028 ← см. A21
│  │  └─ отвод p[1543] · 1391 ← ↩ A22
│  └─ отвод p[855] · 575 ← A23 · p[1629] · сумма
│     ├─ отвод p[1543] · 1391 ← см. A22
│     └─ отвод p[1505] · 2028 ← см. A21
├─ отвод p[673] · 81 ← см. A6
├─ отвод p[709] · 1063 ← см. A6
├─ отвод p[723] · 1999 ← см. A6
├─ отвод p[734] · 709 ← см. A9
├─ отвод p[745] · 1261 ← см. A10
├─ отвод p[756] · 198 ← см. A11
├─ отвод p[767] · 569 ← см. A12
├─ отвод p[778] · 217 ← см. A18
├─ отвод p[789] · 959 ← см. A19
├─ отвод p[800] · 2109 ← см. A19
├─ отвод p[811] · 247 ← см. A20
├─ отвод p[822] · 653 ← см. A21
├─ отвод p[833] · 1820 ← см. A21
├─ отвод p[844] · 790 ← см. A22
└─ отвод p[855] · 575 ← см. A23
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 673 ← см. A6
   │  ├─ отвод p[1649] · 1534 ← см. A6
   │  ├─ отвод p[1662] · 211 ← см. A9
   │  ├─ отвод p[1672] · 468 ← см. A10
   │  ├─ отвод p[1682] · 1966 ← см. A10
   │  ├─ отвод p[1692] · 880 ← см. A11
   │  ├─ отвод p[1702] · 1150 ← см. A12
   │  ├─ отвод p[1712] · 286 ← см. A19
   │  ├─ отвод p[1722] · 1462 ← см. A19
   │  ├─ отвод p[1732] · 2688 ← см. A19
   │  ├─ отвод p[1742] · 94 ← см. A21
   │  ├─ отвод p[1752] · 1261 ← см. A21
   │  ├─ отвод p[1762] · 250 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  └─ отвод p[1782] · 1053 ← см. A23
   ├─ отвод p[1613] · 673 ← см. A6
   ├─ отвод p[1649] · 1534 ← см. A6
   ├─ отвод p[1662] · 211 ← см. A9
   ├─ отвод p[1672] · 468 ← см. A10
   ├─ отвод p[1682] · 1966 ← см. A10
   ├─ отвод p[1692] · 880 ← см. A11
   ├─ отвод p[1702] · 1150 ← см. A12
   ├─ отвод p[1712] · 286 ← см. A19
   ├─ отвод p[1722] · 1462 ← см. A19
   ├─ отвод p[1732] · 2688 ← см. A19
   ├─ отвод p[1742] · 94 ← см. A21
   ├─ отвод p[1752] · 1261 ← см. A21
   ├─ отвод p[1762] · 250 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   └─ отвод p[1782] · 1053 ← см. A23
Ветвь A2 · p[81]
├─ отвод p[14] · 1 ← см. A1
└─ отвод p[48] · 146 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-61",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,556,"FX ADJ + 5 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,493,531,511,"DURATION 347"), Graph, Normal, {
        {14, Duration, {}, 7720},
        {26, Duration, {}, 7719},
        {48, Duration, {}, 184},
        {100, Duration, {}, 259},
        {118, Duration, {}, 185},
        {139, Duration, {}, 184},
        {154, Duration, {}, 185},
        {173, Duration, {}, 7717},
        {272, Duration, {}, 2746},
        {343, Duration, {}, 3467},
        {362, Duration, {}, 2746},
        {490, Duration, {}, 3695},
        {542, Duration, {}, 3467},
        {561, Duration, {}, 4317},
        {580, Duration, {}, 3695},
        {599, Duration, {}, 4602},
        {654, Duration, {}, 4317},
        {673, Duration, {}, 2771},
        {690, Duration, {}, 4602},
        {709, Duration, {}, 3073},
        {723, Duration, {}, 3361},
        {734, Duration, {}, 3685},
        {745, Duration, {}, 4083},
        {756, Duration, {}, 4378},
        {767, Duration, {}, 4777},
        {778, Duration, {}, 5112},
        {789, Duration, {}, 5457},
        {800, Duration, {}, 5811},
        {811, Duration, {}, 6094},
        {822, Duration, {}, 6444},
        {833, Duration, {}, 6803},
        {844, Duration, {}, 7110},
        {855, Duration, {}, 7472},
        {866, Duration, {}, 7720},
        {877, Duration, {}, 7720},
        {888, Duration, {}, 7720},
        {1017, Duration, {}, 7720},
        {1051, Duration, {}, 299},
        {1106, Duration, {}, 260},
        {1125, Duration, {}, 362},
        {1144, Duration, {}, 300},
        {1165, Duration, {}, 299},
        {1180, Duration, {}, 300},
        {1199, Duration, {}, 5045},
        {1323, Duration, {}, 5162},
        {1374, Duration, {}, 5045},
        {1393, Duration, {}, 6017},
        {1412, Duration, {}, 5162},
        {1431, Duration, {}, 6243},
        {1486, Duration, {}, 6018},
        {1505, Duration, {}, 6867},
        {1524, Duration, {}, 6243},
        {1543, Duration, {}, 7295},
        {1593, Duration, {}, 6867},
        {1613, Duration, {}, 2953},
        {1629, Duration, {}, 7295},
        {1649, Duration, {}, 3218},
        {1662, Duration, {}, 3532},
        {1672, Duration, {}, 3839},
        {1682, Duration, {}, 4300},
        {1692, Duration, {}, 4588},
        {1702, Duration, {}, 4956},
        {1712, Duration, {}, 5250},
        {1722, Duration, {}, 5612},
        {1732, Duration, {}, 5989},
        {1742, Duration, {}, 6272},
        {1752, Duration, {}, 6631},
        {1762, Duration, {}, 6944},
        {1772, Duration, {}, 7295},
        {1782, Duration, {}, 7619},
        {1792, Duration, {}, 7720},
        {1802, Duration, {}, 7720},
        {1812, Duration, {}, 7720},
    }},
    {dial(4,385,578,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,46337}}},
        {1017, Predelay70, {{385,46337}}},
    }},
    {dial(5,497,527,527,"HC 15.0 KHZ"), Graph, HighCut70, {}},
    {dial(10,496,527,512,"LO SLOPE + 0%"), Controller, Normal, {}},
    {dial(11,496,527,514,"MD SLOPE + 8%"), Controller, Normal, {}},
    {dial(12,497,527,505,"XOVER 1.78 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,516,"RT HC 5.28 KHZ"), Controller, Normal, {}},
    {dial(20,462,561,506,"DIFFUSION 44"), Controller, Normal, {}},
    {dial(21,462,561,561,"ATTACK 99"), Controller, Normal, {}},
    {dial(22,462,561,538,"DEFINITION 76"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,645,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,645,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,645,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,645,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,645,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,645,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-61",27,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-61","3-61 INVERSE 2",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberInverseDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
