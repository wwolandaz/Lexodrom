#pragma once
// PCM70 · 70-3-45 · 3-45 VOX CHAMBER
// Один пресет. Общая арифметика в algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_45 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-45 VOX CHAMBER
33854 Гц · входов 1 · выходов 2 · 1945 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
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

Дерево сигнала при заводских настройках · от выхода к источникам
Камера. Коэффициенты обратной связи зависят от огибающей и настройки DECAY OPT.
Память · записей A = 24, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[912] · 1 ← A13 · p[1008] · сумма
│  ├─ отвод p[912] · 1 ← ↩ A13
│  ├─ отвод p[673] · 131 ← A6 · p[362] · сумма
│  │  ├─ отвод p[272] · 677 ← A5 · p[324] · сумма
│  │  │  ├─ отвод p[100] · 389 ← A4 · p[154] · сумма
│  │  │  │  ├─ отвод p[118] · 5 ← A3 · p[139] · сумма
│  │  │  │  │  ├─ отвод p[48] · 236 ← см. A2
│  │  │  │  │  └─ отвод p[14] · 341 ← см. A1
│  │  │  │  └─ отвод p[100] · 389 ← ↩ A4
│  │  │  ├─ отвод p[118] · 5 ← см. A3
│  │  │  ├─ отвод p[173] · 2216 ← A23 · p[1629] · сумма
│  │  │  │  ├─ отвод p[1543] · 2247 ← A22 · p[1593] · сумма
│  │  │  │  │  ├─ отвод p[1505] · 3276 ← см. A21
│  │  │  │  │  └─ отвод p[1543] · 2247 ← ↩ A22
│  │  │  │  └─ отвод p[1505] · 3276 ← A21 · p[1524] · сумма
│  │  │  │     ├─ отвод p[1431] · 1181 ← см. A20
│  │  │  │     └─ отвод p[1393] · 4489 ← см. A19
│  │  │  └─ отвод p[272] · 677 ← ↩ A5
│  │  ├─ отвод p[100] · 389 ← см. A4
│  │  ├─ отвод p[118] · 5 ← см. A3
│  │  └─ отвод p[173] · 2216 ← см. A23
│  ├─ отвод p[709] · 1717 ← см. A6
│  ├─ отвод p[723] · 3229 ← см. A6
│  ├─ отвод p[734] · 1145 ← A9 · p[542] · сумма
│  │  ├─ отвод p[381] · 1 ← A7 · p[410] · сумма
│  │  │  ├─ отвод p[343] · 3785 ← см. A6
│  │  │  └─ отвод p[381] · 1 ← ↩ A7
│  │  └─ отвод p[490] · 1197 ← ↩ A9
│  ├─ отвод p[745] · 2037 ← A10 · p[580] · сумма
│  │  ├─ отвод p[490] · 1197 ← см. A9
│  │  └─ отвод p[381] · 1 ← см. A7
│  ├─ отвод p[756] · 320 ← A11 · p[654] · сумма
│  │  ├─ отвод p[561] · 3266 ← см. A10
│  │  └─ отвод p[599] · 1496 ← ↩ A11
│  ├─ отвод p[767] · 919 ← A12 · p[690] · сумма
│  │  ├─ отвод p[599] · 1496 ← см. A11
│  │  └─ отвод p[561] · 3266 ← см. A10
│  ├─ отвод p[778] · 351 ← A18 · p[1374] · сумма
│  │  ├─ отвод p[1199] · 2326 ← см. A12
│  │  ├─ отвод p[1125] · 325 ← A16 · p[1180] · сумма
│  │  │  ├─ отвод p[1144] · 5 ← A15 · p[1165] · сумма
│  │  │  │  ├─ отвод p[1051] · 205 ← A14 · p[1106] · сумма
│  │  │  │  │  ├─ отвод p[1017] · 341 ← см. A1
│  │  │  │  │  └─ отвод p[1051] · 205 ← ↩ A14
│  │  │  │  └─ отвод p[1017] · 341 ← A1 · p[26]
│  │  │  │     └─ вход L
│  │  │  └─ отвод p[1125] · 325 ← ↩ A16
│  │  ├─ отвод p[1144] · 5 ← см. A15
│  │  ├─ отвод p[1309] · 1 ← A17 · p[1339] · сумма
│  │  │  ├─ отвод p[1199] · 2326 ← см. A12
│  │  │  ├─ отвод p[1125] · 325 ← см. A16
│  │  │  ├─ отвод p[1144] · 5 ← см. A15
│  │  │  └─ отвод p[1309] · 1 ← ↩ A17
│  │  └─ отвод p[1323] · 614 ← ↩ A18
│  ├─ отвод p[789] · 1549 ← A19 · p[1412] · сумма
│  │  ├─ отвод p[1323] · 614 ← см. A18
│  │  ├─ отвод p[1199] · 2326 ← см. A12
│  │  ├─ отвод p[1125] · 325 ← см. A16
│  │  ├─ отвод p[1144] · 5 ← см. A15
│  │  └─ отвод p[1309] · 1 ← см. A17
│  ├─ отвод p[800] · 3407 ← см. A19
│  ├─ отвод p[811] · 399 ← A20 · p[1486] · сумма
│  │  ├─ отвод p[1393] · 4489 ← см. A19
│  │  └─ отвод p[1431] · 1181 ← ↩ A20
│  ├─ отвод p[822] · 1055 ← см. A21
│  ├─ отвод p[833] · 2940 ← см. A21
│  ├─ отвод p[844] · 1276 ← см. A22
│  ├─ отвод p[855] · 929 ← см. A23
│  ├─ отвод p[866] · 196 ← см. A1
│  ├─ отвод p[877] · 494 ← см. A1
│  └─ отвод p[888] · 359 ← см. A1
├─ отвод p[673] · 131 ← см. A6
├─ отвод p[709] · 1717 ← см. A6
├─ отвод p[723] · 3229 ← см. A6
├─ отвод p[734] · 1145 ← см. A9
├─ отвод p[745] · 2037 ← см. A10
├─ отвод p[756] · 320 ← см. A11
├─ отвод p[767] · 919 ← см. A12
├─ отвод p[778] · 351 ← см. A18
├─ отвод p[789] · 1549 ← см. A19
├─ отвод p[800] · 3407 ← см. A19
├─ отвод p[811] · 399 ← см. A20
├─ отвод p[822] · 1055 ← см. A21
├─ отвод p[833] · 2940 ← см. A21
├─ отвод p[844] · 1276 ← см. A22
├─ отвод p[855] · 929 ← см. A23
├─ отвод p[866] · 196 ← см. A1
├─ отвод p[877] · 494 ← см. A1
└─ отвод p[888] · 359 ← см. A1
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1830] · 1 ← A24 · p[1911] · сумма
   │  ├─ отвод p[1830] · 1 ← ↩ A24
   │  ├─ отвод p[1613] · 1087 ← см. A6
   │  ├─ отвод p[1649] · 2478 ← см. A6
   │  ├─ отвод p[1662] · 341 ← см. A9
   │  ├─ отвод p[1672] · 756 ← см. A10
   │  ├─ отвод p[1682] · 3176 ← см. A10
   │  ├─ отвод p[1692] · 1422 ← см. A11
   │  ├─ отвод p[1702] · 1858 ← см. A12
   │  ├─ отвод p[1712] · 462 ← см. A19
   │  ├─ отвод p[1722] · 2362 ← см. A19
   │  ├─ отвод p[1732] · 4342 ← см. A19
   │  ├─ отвод p[1742] · 152 ← см. A21
   │  ├─ отвод p[1752] · 2037 ← см. A21
   │  ├─ отвод p[1762] · 404 ← см. A22
   │  ├─ отвод p[1772] · 0 ← см. A23
   │  ├─ отвод p[1782] · 1701 ← см. A23
   │  ├─ отвод p[1792] · 476 ← см. A1
   │  ├─ отвод p[1802] · 424 ← см. A1
   │  └─ отвод p[1812] · 391 ← см. A1
   ├─ отвод p[1613] · 1087 ← см. A6
   ├─ отвод p[1649] · 2478 ← см. A6
   ├─ отвод p[1662] · 341 ← см. A9
   ├─ отвод p[1672] · 756 ← см. A10
   ├─ отвод p[1682] · 3176 ← см. A10
   ├─ отвод p[1692] · 1422 ← см. A11
   ├─ отвод p[1702] · 1858 ← см. A12
   ├─ отвод p[1712] · 462 ← см. A19
   ├─ отвод p[1722] · 2362 ← см. A19
   ├─ отвод p[1732] · 4342 ← см. A19
   ├─ отвод p[1742] · 152 ← см. A21
   ├─ отвод p[1752] · 2037 ← см. A21
   ├─ отвод p[1762] · 404 ← см. A22
   ├─ отвод p[1772] · 0 ← см. A23
   ├─ отвод p[1782] · 1701 ← см. A23
   ├─ отвод p[1792] · 476 ← см. A1
   ├─ отвод p[1802] · 424 ← см. A1
   └─ отвод p[1812] · 391 ← см. A1
Ветвь A2 · p[81]
├─ отвод p[14] · 341 ← см. A1
└─ отвод p[48] · 236 ← ↩ A2
)DSP"};

// Источники движения и их начальное состояние.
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

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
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
