#pragma once
// PCM70 · 70-3-40 · 3-40 SOFT AMBIENCE
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_40 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-40 SOFT AMBIENCE
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     493 … 531      514   SIZE 20.5 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 555      387   PDELAY   4 MS           Graph
   6     497 … 527      522   HC 9.02 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      518   RT LOW   1.6 S          Graph · RoomRT
  11     496 … 527      502   RT MID   .36 S          Graph · RoomRT
  12     497 … 527      515   XOVER 4.85 KHZ          Controller
  13     496 … 527      518   RT HC 6.27 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.6 S          Controller
  15     496 … 527      518   RTM STOP 1.6 S          Controller
  20     462 … 561      518   DIFFUSION 56            Graph · RoomFilter
  21     462 … 561      555   ATTACK 93               Controller
  22     462 … 561      522   DEFINITION 60           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      508   L1 RFL -12 DB           Graph · ReflectLevel70
  32     495 … 530      505   L2 RFL -15 DB           Graph · ReflectLevel70
  33     495 … 530      512   L3 RFL -9.0 DB          Graph · ReflectLevel70
  34     495 … 530      505   R1 RFL -15 DB           Graph · ReflectLevel70
  35     495 … 530      506   R2 RFL -14 DB           Graph · ReflectLevel70
  36     495 … 530      517   R3 RFL -6.5 DB          Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 633      549   L1 RFL 102 MS           Graph · ReflectTime70
  42     400 … 633      551   L2 RFL 106 MS           Graph · ReflectTime70
  43     400 … 633      472   L3 RFL 27.2 MS          Graph · ReflectTime70
  44     400 … 633      552   R1 RFL 108 MS           Graph · ReflectTime70
  45     400 … 633      550   R2 RFL 104 MS           Graph · ReflectTime70
  46     400 … 633      412   R3 RFL 0.98 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 91 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 467 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 269 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 3 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 163 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 137 ← см. A1
│  │  │  │  └─ отвод p[100] · 269 ← ↩ A4
│  │  │  ├─ отвод p[118] · 3 ← см. A3
│  │  │  ├─ отвод p[173] · 1530 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 1551 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 2262 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 1551 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 2262 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 816 ← см. A20
│  │  │  │     └─ отвод p[1393] · 3100 ← см. A19
│  │  │  └─ отвод p[272] · 467 ← ↩ A5
│  │  ├─ отвод p[100] · 269 ← см. A4
│  │  ├─ отвод p[118] · 3 ← см. A3
│  │  └─ отвод p[173] · 1530 ← см. A23
│  ├─ отвод p[709] · 1186 ← см. A6
│  ├─ отвод p[723] · 2230 ← см. A6
│  ├─ отвод p[734] · 790 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 2614 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  ├─ отвод p[429] · 1 ← A8 · p[478] · сумма
│  │  │  ├─ отвод p[381] · 1 ← см. A7
│  │  │  └─ отвод p[429] · 1 ← ↩ A8
│  │  └─ отвод p[490] · 826 ← ↩ A9
│  ├─ отвод p[745] · 1407 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 826 ← см. A9
│  │  ├─ отвод p[381] · 1 ← см. A7
│  │  └─ отвод p[429] · 1 ← см. A8
│  ├─ отвод p[756] · 221 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 2255 ← см. A10
│  │  └─ отвод p[599] · 1033 ← ↩ A11
│  ├─ отвод p[767] · 635 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 1033 ← см. A11
│  │  └─ отвод p[561] · 2255 ← см. A10
│  ├─ отвод p[778] · 243 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 1606 ← см. A12
│  │  ├─ отвод p[1125] · 225 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 3 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 142 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 137 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 142 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 137 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 225 ← ↩ A16
│  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1199] · 1606 ← см. A12
│  │  │  ├─ отвод p[1125] · 225 ← см. A16
│  │  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 424 ← ↩ A18
│  ├─ отвод p[789] · 1070 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 424 ← см. A18
│  │  ├─ отвод p[1199] · 1606 ← см. A12
│  │  ├─ отвод p[1125] · 225 ← см. A16
│  │  ├─ отвод p[1144] · 3 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 2353 ← см. A19
│  ├─ отвод p[811] · 276 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 3100 ← см. A19
│  │  └─ отвод p[1431] · 816 ← ↩ A20
│  ├─ отвод p[822] · 728 ← см. A21
│  ├─ отвод p[833] · 2030 ← см. A21
│  ├─ отвод p[844] · 881 ← см. A22
│  ├─ отвод p[855] · 642 ← см. A23
│  ├─ отвод p[866] · 3454 ← см. A1
│  ├─ отвод p[877] · 3589 ← см. A1
│  ├─ отвод p[888] · 928 ← см. A1
│  ├─ отвод p[100] · 269 ← см. A4
│  └─ отвод p[118] · 3 ← см. A3
├─ отвод p[673] · 91 ← см. A6
├─ отвод p[709] · 1186 ← см. A6
├─ отвод p[723] · 2230 ← см. A6
├─ отвод p[734] · 790 ← см. A9
├─ отвод p[745] · 1407 ← см. A10
├─ отвод p[756] · 221 ← см. A11
├─ отвод p[767] · 635 ← см. A12
├─ отвод p[778] · 243 ← см. A18
├─ отвод p[789] · 1070 ← см. A19
├─ отвод p[800] · 2353 ← см. A19
├─ отвод p[811] · 276 ← см. A20
├─ отвод p[822] · 728 ← см. A21
├─ отвод p[833] · 2030 ← см. A21
├─ отвод p[844] · 881 ← см. A22
├─ отвод p[855] · 642 ← см. A23
├─ отвод p[866] · 3454 ← см. A1
├─ отвод p[877] · 3589 ← см. A1
├─ отвод p[888] · 928 ← см. A1
├─ отвод p[100] · 269 ← см. A4
└─ отвод p[118] · 3 ← см. A3
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 751 ← см. A6
   │  ├─ отвод p[1649] · 1711 ← см. A6
   │  ├─ отвод p[1662] · 235 ← см. A9
   │  ├─ отвод p[1672] · 522 ← см. A10
   │  ├─ отвод p[1682] · 2193 ← см. A10
   │  ├─ отвод p[1692] · 982 ← см. A11
   │  ├─ отвод p[1702] · 1283 ← см. A12
   │  ├─ отвод p[1712] · 319 ← см. A19
   │  ├─ отвод p[1722] · 1631 ← см. A19
   │  ├─ отвод p[1732] · 2998 ← см. A19
   │  ├─ отвод p[1742] · 105 ← см. A21
   │  ├─ отвод p[1752] · 1406 ← см. A21
   │  ├─ отвод p[1762] · 279 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 1175 ← см. A23
   │  ├─ отвод p[1792] · 3657 ← см. A1
   │  ├─ отвод p[1802] · 3522 ← см. A1
   │  ├─ отвод p[1812] · 34 ← см. A1
   │  ├─ отвод p[1125] · 225 ← см. A16
   │  └─ отвод p[1144] · 3 ← см. A15
   ├─ отвод p[1613] · 751 ← см. A6
   ├─ отвод p[1649] · 1711 ← см. A6
   ├─ отвод p[1662] · 235 ← см. A9
   ├─ отвод p[1672] · 522 ← см. A10
   ├─ отвод p[1682] · 2193 ← см. A10
   ├─ отвод p[1692] · 982 ← см. A11
   ├─ отвод p[1702] · 1283 ← см. A12
   ├─ отвод p[1712] · 319 ← см. A19
   ├─ отвод p[1722] · 1631 ← см. A19
   ├─ отвод p[1732] · 2998 ← см. A19
   ├─ отвод p[1742] · 105 ← см. A21
   ├─ отвод p[1752] · 1406 ← см. A21
   ├─ отвод p[1762] · 279 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 1175 ← см. A23
   ├─ отвод p[1792] · 3657 ← см. A1
   ├─ отвод p[1802] · 3522 ← см. A1
   ├─ отвод p[1812] · 34 ← см. A1
   ├─ отвод p[1125] · 225 ← см. A16
   └─ отвод p[1144] · 3 ← см. A15
Ветвь A2 · p[81]
├─ отвод p[14] · 137 ← см. A1
└─ отвод p[48] · 163 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-40",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={198,564374,{14,21,36,44,53,60,74,82,97,104,113,120},{{32,4,562764,556690},{528,3,561908,560000}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-40",
        {},
        {7,4,13107,5888,1,4},
        {7,7,4,4,4,4,7,7,4,4,4,4},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {70012,4,15,9},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {1064,43,false,false},
        // Factory duration calculation in controller cycles.
        1783};

// SOFT KNOB → RT LOW, RT MID, RT HC (signed Q8).
static constexpr SoftRoute70 soft[]={{10,36},{11,80},{13,64}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,514,"SIZE 20.5 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,555,387,"PDELAY   4 MS"), Graph, Normal, {
        {14, Predelay70, {{387,44288}}},
        {1017, Predelay70, {{387,44288}}},
    }},
    {dial(6,497,527,522,"HC 9.02 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,518,"RT LOW   1.6 S"), Graph, RoomRT, {}},
    {dial(11,496,527,502,"RT MID   .36 S"), Graph, RoomRT, {}},
    {dial(12,497,527,515,"XOVER 4.85 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,518,"RT HC 6.27 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.6 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.6 S"), Controller, Normal, {}},
    {dial(20,462,561,518,"DIFFUSION 56"), Graph, RoomFilter, {}},
    {dial(21,462,561,555,"ATTACK 93"), Controller, Normal, {}},
    {dial(22,462,561,522,"DEFINITION 60"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,508,"L1 RFL -12 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,505,"L2 RFL -15 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,512,"L3 RFL -9.0 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,505,"R1 RFL -15 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,506,"R2 RFL -14 DB"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,517,"R3 RFL -6.5 DB"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,633,549,"L1 RFL 102 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,633,551,"L2 RFL 106 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,633,472,"L3 RFL 27.2 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,633,552,"R1 RFL 108 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,633,550,"R2 RFL 104 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,633,412,"R3 RFL 0.98 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-40",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-40","3-40 SOFT AMBIENCE",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
