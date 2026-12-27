#pragma once
// PCM70 · 70-2-66 · 2-66 MIDI INF RVB
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_66 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-66 MIDI INF RVB
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      549   FX ADJ - 2 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      529   SIZE 31.2 M             Graph · ChamberSize70
   4     496 … 528      513   REV TIME 1.4 S          Controller
   5     385 … 413      385   PDELAY   0 MS           Graph
   6     497 … 527      524   HC 11.1 KHZ             Graph · RoomFilter
  10     462 … 561      512   DIFFUSION 50            Graph · RoomFilter
  11     462 … 561      482   ATTACK 20               Controller
  12     462 … 561      472   DEFINITION 10           Controller
  20     477 … 547      512   LVL MST     0           Graph
  21     495 … 530      530   L1 RFL FULL             Graph · ReflectLevel70
  22     495 … 530      524   L2 RFL -3.0 DB          Graph · ReflectLevel70
  23     495 … 530      518   L3 RFL -6.0 DB          Graph · ReflectLevel70
  24     495 … 530      530   R1 RFL FULL             Graph · ReflectLevel70
  25     495 … 530      524   R2 RFL -3.0 DB          Graph · ReflectLevel70
  26     495 … 530      518   R3 RFL -6.0 DB          Graph · ReflectLevel70
  30     206 … 818      512   DLY MST     0           Graph
  31     400 … 507      452   L1 RFL 14.5 MS          Graph · ReflectTime70
  32     400 … 507      473   L2 RFL 28.1 MS          Graph · ReflectTime70
  33     400 … 507      504   L3 RFL  56 MS           Graph · ReflectTime70
  34     400 … 507      438   R1 RFL 7.99 MS          Graph · ReflectTime70
  35     400 … 507      463   R2 RFL 21.0 MS          Graph · ReflectTime70
  36     400 … 507      427   R3 RFL 4.20 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 138 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 709 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 407 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 6 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 247 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 1 ← см. A1
│  │  │  │  └─ отвод p[100] · 407 ← ↩ A4
│  │  │  ├─ отвод p[118] · 6 ← см. A3
│  │  │  ├─ отвод p[173] · 2321 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 2354 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 3432 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 2354 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 3432 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 1238 ← см. A20
│  │  │  │     └─ отвод p[1393] · 4703 ← см. A19
│  │  │  └─ отвод p[272] · 709 ← ↩ A5
│  │  ├─ отвод p[100] · 407 ← см. A4
│  │  ├─ отвод p[118] · 6 ← см. A3
│  │  └─ отвод p[173] · 2321 ← см. A23
│  ├─ отвод p[709] · 1799 ← см. A6
│  ├─ отвод p[723] · 3383 ← см. A6
│  ├─ отвод p[734] · 1199 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410]
│  │  │  └─ отвод p[343] · 3966 ← см. A6
│  │  ├─ отвод p[429] · 1 ← A8 · p[478]
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 1254 ← ↩ A9
│  ├─ отвод p[745] · 2134 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 1254 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 335 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 3421 ← см. A10
│  │  └─ отвод p[599] · 1567 ← ↩ A11
│  ├─ отвод p[767] · 963 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 1567 ← см. A11
│  │  └─ отвод p[561] · 3421 ← см. A10
│  ├─ отвод p[778] · 368 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 2437 ← см. A12
│  │  ├─ отвод p[1125] · 341 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 5 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 215 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 1 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 215 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 341 ← ↩ A16
│  │  ├─ отвод p[1144] · 5 ← см. A15
│  │  └─ отвод p[1323] · 643 ← ↩ A18
│  ├─ отвод p[789] · 1623 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 643 ← см. A18
│  │  ├─ отвод p[1199] · 2437 ← см. A12
│  │  ├─ отвод p[1125] · 341 ← см. A16
│  │  └─ отвод p[1144] · 5 ← см. A15
│  ├─ отвод p[800] · 3570 ← см. A19
│  ├─ отвод p[811] · 418 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 4703 ← см. A19
│  │  └─ отвод p[1431] · 1238 ← ↩ A20
│  ├─ отвод p[822] · 1105 ← см. A21
│  ├─ отвод p[833] · 3080 ← см. A21
│  ├─ отвод p[844] · 1336 ← см. A22
│  ├─ отвод p[855] · 973 ← см. A23
│  ├─ отвод p[866] · 494 ← см. A1
│  ├─ отвод p[877] · 953 ← см. A1
│  ├─ отвод p[888] · 1896 ← см. A1
│  ├─ отвод p[100] · 407 ← см. A4
│  └─ отвод p[118] · 6 ← см. A3
├─ отвод p[673] · 138 ← см. A6
├─ отвод p[709] · 1799 ← см. A6
├─ отвод p[723] · 3383 ← см. A6
├─ отвод p[734] · 1199 ← см. A9
├─ отвод p[745] · 2134 ← см. A10
├─ отвод p[756] · 335 ← см. A11
├─ отвод p[767] · 963 ← см. A12
├─ отвод p[778] · 368 ← см. A18
├─ отвод p[789] · 1623 ← см. A19
├─ отвод p[800] · 3570 ← см. A19
├─ отвод p[811] · 418 ← см. A20
├─ отвод p[822] · 1105 ← см. A21
├─ отвод p[833] · 3080 ← см. A21
├─ отвод p[844] · 1336 ← см. A22
├─ отвод p[855] · 973 ← см. A23
├─ отвод p[866] · 494 ← см. A1
├─ отвод p[877] · 953 ← см. A1
├─ отвод p[888] · 1896 ← см. A1
├─ отвод p[100] · 407 ← см. A4
└─ отвод p[118] · 6 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 1139 ← см. A6
   │  ├─ отвод p[1649] · 2596 ← см. A6
   │  ├─ отвод p[1662] · 357 ← см. A9
   │  ├─ отвод p[1672] · 792 ← см. A10
   │  ├─ отвод p[1682] · 3327 ← см. A10
   │  ├─ отвод p[1692] · 1490 ← см. A11
   │  ├─ отвод p[1702] · 1947 ← см. A12
   │  ├─ отвод p[1712] · 484 ← см. A19
   │  ├─ отвод p[1722] · 2475 ← см. A19
   │  ├─ отвод p[1732] · 4549 ← см. A19
   │  ├─ отвод p[1742] · 159 ← см. A21
   │  ├─ отвод p[1752] · 2134 ← см. A21
   │  ├─ отвод p[1762] · 423 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 1782 ← см. A23
   │  ├─ отвод p[1792] · 271 ← см. A1
   │  ├─ отвод p[1802] · 716 ← см. A1
   │  ├─ отвод p[1812] · 143 ← см. A1
   │  ├─ отвод p[1125] · 341 ← см. A16
   │  └─ отвод p[1144] · 5 ← см. A15
   ├─ отвод p[1613] · 1139 ← см. A6
   ├─ отвод p[1649] · 2596 ← см. A6
   ├─ отвод p[1662] · 357 ← см. A9
   ├─ отвод p[1672] · 792 ← см. A10
   ├─ отвод p[1682] · 3327 ← см. A10
   ├─ отвод p[1692] · 1490 ← см. A11
   ├─ отвод p[1702] · 1947 ← см. A12
   ├─ отвод p[1712] · 484 ← см. A19
   ├─ отвод p[1722] · 2475 ← см. A19
   ├─ отвод p[1732] · 4549 ← см. A19
   ├─ отвод p[1742] · 159 ← см. A21
   ├─ отвод p[1752] · 2134 ← см. A21
   ├─ отвод p[1762] · 423 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 1782 ← см. A23
   ├─ отвод p[1792] · 271 ← см. A1
   ├─ отвод p[1802] · 716 ← см. A1
   ├─ отвод p[1812] · 143 ← см. A1
   ├─ отвод p[1125] · 341 ← см. A16
   └─ отвод p[1144] · 5 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 1 ← см. A1
└─ отвод p[48] · 247 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-66",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={517,554278,{14,21,35,42,50,57,71,78,92,99,107,114}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-66",
        {},
        {4,7,3276,5888,7,7},
        {16,16,12,12,12,12,16,16,12,12,12,12},12,0,0,roomGains,&service,nullptr,{},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {2265,3,true,false,true},
        // Factory duration calculation in controller cycles.
        1783};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,549,"FX ADJ - 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,529,"SIZE 31.2 M"), Graph, ChamberSize70, {}},
    {dial(4,496,528,513,"REV TIME 1.4 S"), Controller, Normal, {}},
    {dial(5,385,413,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,34860}}},
        {1017, Predelay70, {{385,34860}}},
    }},
    {dial(6,497,527,524,"HC 11.1 KHZ"), Graph, RoomFilter, {}},
    {dial(10,462,561,512,"DIFFUSION 50"), Graph, RoomFilter, {}},
    {dial(11,462,561,482,"ATTACK 20"), Controller, Normal, {}},
    {dial(12,462,561,472,"DEFINITION 10"), Controller, Normal, {}},
    {dial(20,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(21,495,530,530,"L1 RFL FULL"), Graph, ReflectLevel70, {}},
    {dial(22,495,530,524,"L2 RFL -3.0 DB"), Graph, ReflectLevel70, {}},
    {dial(23,495,530,518,"L3 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(24,495,530,530,"R1 RFL FULL"), Graph, ReflectLevel70, {}},
    {dial(25,495,530,524,"R2 RFL -3.0 DB"), Graph, ReflectLevel70, {}},
    {dial(26,495,530,518,"R3 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(30,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(31,400,507,452,"L1 RFL 14.5 MS"), Graph, ReflectTime70, {}},
    {dial(32,400,507,473,"L2 RFL 28.1 MS"), Graph, ReflectTime70, {}},
    {dial(33,400,507,504,"L3 RFL  56 MS"), Graph, ReflectTime70, {}},
    {dial(34,400,507,438,"R1 RFL 7.99 MS"), Graph, ReflectTime70, {}},
    {dial(35,400,507,463,"R2 RFL 21.0 MS"), Graph, ReflectTime70, {}},
    {dial(36,400,507,427,"R3 RFL 4.20 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-66",24,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-66","2-66 MIDI INF RVB",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberInfiniteDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
