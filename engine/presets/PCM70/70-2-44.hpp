#pragma once
// PCM70 · 70-2-44 · 2-44 INF REVERB
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_44 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-44 INF REVERB
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      545   FX ADJ - 6 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      531   SIZE 32.6 M             Graph · RoomSize
   4     496 … 528      527   REV TIME 32 S           Controller
   5     385 … 390      385   PDELAY   0 MS           Graph
   6     497 … 527      524   HC 11.1 KHZ             Graph · RoomFilter
  10     462 … 561      512   DIFFUSION 50            Graph · RoomFilter
  11     462 … 561      469   ATTACK  7               Controller
  12     462 … 561      462   DEFINITION  0           Controller
  20     477 … 547      512   LVL MST     0           Controller
  21     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  22     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  23     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  24     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  25     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  26     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  30     206 … 818      512   DLY MST     0           Controller
  31     400 … 452      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  32     400 … 452      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  33     400 … 452      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  34     400 … 452      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  35     400 … 452      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  36     400 … 452      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 144 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 741 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 426 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 6 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 258 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 1 ← см. A1
│  │  │  │  └─ отвод p[100] · 426 ← ↩ A4
│  │  │  ├─ отвод p[118] · 6 ← см. A3
│  │  │  ├─ отвод p[173] · 2427 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 2461 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 3588 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 2461 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 3588 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 1294 ← см. A20
│  │  │  │     └─ отвод p[1393] · 4917 ← см. A19
│  │  │  └─ отвод p[272] · 741 ← ↩ A5
│  │  ├─ отвод p[100] · 426 ← см. A4
│  │  ├─ отвод p[118] · 6 ← см. A3
│  │  └─ отвод p[173] · 2427 ← см. A23
│  ├─ отвод p[709] · 1881 ← см. A6
│  ├─ отвод p[723] · 3537 ← см. A6
│  ├─ отвод p[734] · 1254 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410]
│  │  │  └─ отвод p[343] · 4146 ← см. A6
│  │  └─ отвод p[490] · 1311 ← ↩ A9
│  ├─ отвод p[745] · 2231 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 1311 ← см. A9
│  │  └─ отвод p[381] · 1 ← см. A7
│  ├─ отвод p[756] · 350 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 3577 ← см. A10
│  │  └─ отвод p[599] · 1638 ← ↩ A11
│  ├─ отвод p[767] · 1007 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 1638 ← см. A11
│  │  └─ отвод p[561] · 3577 ← см. A10
│  ├─ отвод p[778] · 385 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 2548 ← см. A12
│  │  ├─ отвод p[1125] · 357 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 5 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 225 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 1 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 225 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 357 ← ↩ A16
│  │  ├─ отвод p[1144] · 5 ← см. A15
│  │  └─ отвод p[1323] · 672 ← ↩ A18
│  ├─ отвод p[789] · 1697 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 672 ← см. A18
│  │  ├─ отвод p[1199] · 2548 ← см. A12
│  │  ├─ отвод p[1125] · 357 ← см. A16
│  │  └─ отвод p[1144] · 5 ← см. A15
│  ├─ отвод p[800] · 3732 ← см. A19
│  ├─ отвод p[811] · 437 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 4917 ← см. A19
│  │  └─ отвод p[1431] · 1294 ← ↩ A20
│  ├─ отвод p[822] · 1156 ← см. A21
│  ├─ отвод p[833] · 3220 ← см. A21
│  ├─ отвод p[844] · 1397 ← см. A22
│  ├─ отвод p[855] · 1018 ← см. A23
│  ├─ отвод p[100] · 426 ← см. A4
│  └─ отвод p[118] · 6 ← см. A3
├─ отвод p[673] · 144 ← см. A6
├─ отвод p[709] · 1881 ← см. A6
├─ отвод p[723] · 3537 ← см. A6
├─ отвод p[734] · 1254 ← см. A9
├─ отвод p[745] · 2231 ← см. A10
├─ отвод p[756] · 350 ← см. A11
├─ отвод p[767] · 1007 ← см. A12
├─ отвод p[778] · 385 ← см. A18
├─ отвод p[789] · 1697 ← см. A19
├─ отвод p[800] · 3732 ← см. A19
├─ отвод p[811] · 437 ← см. A20
├─ отвод p[822] · 1156 ← см. A21
├─ отвод p[833] · 3220 ← см. A21
├─ отвод p[844] · 1397 ← см. A22
├─ отвод p[855] · 1018 ← см. A23
├─ отвод p[100] · 426 ← см. A4
└─ отвод p[118] · 6 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 1191 ← см. A6
   │  ├─ отвод p[1649] · 2714 ← см. A6
   │  ├─ отвод p[1662] · 374 ← см. A9
   │  ├─ отвод p[1672] · 828 ← см. A10
   │  ├─ отвод p[1682] · 3479 ← см. A10
   │  ├─ отвод p[1692] · 1558 ← см. A11
   │  ├─ отвод p[1702] · 2036 ← см. A12
   │  ├─ отвод p[1712] · 506 ← см. A19
   │  ├─ отвод p[1722] · 2588 ← см. A19
   │  ├─ отвод p[1732] · 4756 ← см. A19
   │  ├─ отвод p[1742] · 167 ← см. A21
   │  ├─ отвод p[1752] · 2231 ← см. A21
   │  ├─ отвод p[1762] · 443 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 1863 ← см. A23
   │  ├─ отвод p[1125] · 357 ← см. A16
   │  └─ отвод p[1144] · 5 ← см. A15
   ├─ отвод p[1613] · 1191 ← см. A6
   ├─ отвод p[1649] · 2714 ← см. A6
   ├─ отвод p[1662] · 374 ← см. A9
   ├─ отвод p[1672] · 828 ← см. A10
   ├─ отвод p[1682] · 3479 ← см. A10
   ├─ отвод p[1692] · 1558 ← см. A11
   ├─ отвод p[1702] · 2036 ← см. A12
   ├─ отвод p[1712] · 506 ← см. A19
   ├─ отвод p[1722] · 2588 ← см. A19
   ├─ отвод p[1732] · 4756 ← см. A19
   ├─ отвод p[1742] · 167 ← см. A21
   ├─ отвод p[1752] · 2231 ← см. A21
   ├─ отвод p[1762] · 443 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 1863 ← см. A23
   ├─ отвод p[1125] · 357 ← см. A16
   └─ отвод p[1144] · 5 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 1 ← см. A1
└─ отвод p[48] · 258 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-44",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={497,553874,{14,21,35,42,50,57,71,78,92,99,107,114}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-44",
        {},
        {2,20,149,5888,14,20},
        {16,16,16,16,16,16,16,16,16,16,16,16},12,0,0,roomGains,&service,nullptr,{},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {489,7,false,false},
        // Factory duration calculation in controller cycles.
        1797};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,545,"FX ADJ - 6 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,531,"SIZE 32.6 M"), Graph, RoomSize, {}},
    {dial(4,496,528,527,"REV TIME 32 S"), Controller, Normal, {}},
    {dial(5,385,390,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,33585}}},
        {1017, Predelay70, {{385,33585}}},
    }},
    {dial(6,497,527,524,"HC 11.1 KHZ"), Graph, RoomFilter, {}},
    {dial(10,462,561,512,"DIFFUSION 50"), Graph, RoomFilter, {}},
    {dial(11,462,561,469,"ATTACK  7"), Controller, Normal, {}},
    {dial(12,462,561,462,"DEFINITION  0"), Controller, Normal, {}},
    {dial(20,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(21,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(22,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(23,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(24,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(25,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(26,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(30,206,818,512,"DLY MST     0"), Controller, Normal, {}},
    {dial(31,400,452,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(32,400,452,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(33,400,452,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(34,400,452,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(35,400,452,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(36,400,452,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-44",24,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-44","2-44 INF REVERB",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberInfiniteDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
