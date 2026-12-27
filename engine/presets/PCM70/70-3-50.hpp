#pragma once
// PCM70 · 70-3-50 · 3-50 VOX PLATE
// Один пресет. Общая арифметика в algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_3_50 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 3-50 VOX PLATE
33854 Гц · входов 1 · выходов 2 · 1947 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      553   FX ADJ + 2 DB           Graph · Trim
   2     448 … 575      458   SOFT KNOB  10           Graph · SoftKnob70 → RT LOW, RT MID
   3     491 … 532      520   SIZE 26.2 M             Graph · PlateSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 550      388   PDELAY   6 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     486 … 517      509   RT LOW   2.9 S          Graph · RoomRT
  11     486 … 517      507   RT MID   2.3 S          Graph · RoomRT
  12     497 … 527      504   XOVER 1.55 KHZ          Controller
  13     496 … 527      521   RT HC 8.19 KHZ          Controller
  14     496 … 527      496   RTL STOP .22 S          Controller
  15     496 … 527      496   RTM STOP .22 S          Controller
  20     462 … 561      544   DIFFUSION 82            Graph · RoomFilter
  21     462 … 561      506   ATTACK 44               Controller
  22     462 … 561      504   DEFINITION 42           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 631      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 631      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 631      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 631      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 631      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 631      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Пластина. Амплитуда входа управляет аттенюаторами обратной связи через детектор пиков.
Память · записей A = 27, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[872] · 1 ← A14 · p[960] · сумма
│  ├─ отвод p[872] · 1 ← ↩ A14
│  ├─ отвод p[635] · 217 ← A9 · p[436] · сумма
│  │  ├─ отвод p[346] · 513 ← A8 · p[398] · сумма
│  │  │  ├─ отвод p[174] · 255 ← A7 · p[228] · сумма
│  │  │  │  ├─ отвод p[102] · 101 ← A5 · p[155] · сумма
│  │  │  │  │  ├─ отвод p[48] · 32 ← см. A3
│  │  │  │  │  ├─ отвод p[14] · 205 ← см. A1
│  │  │  │  │  └─ отвод p[102] · 101 ← ↩ A5
│  │  │  │  ├─ отвод p[48] · 32 ← A3 · p[83] · сумма
│  │  │  │  │  ├─ отвод p[14] · 205 ← см. A1
│  │  │  │  │  └─ отвод p[48] · 32 ← ↩ A3
│  │  │  │  ├─ отвод p[14] · 205 ← A1 · p[26]
│  │  │  │  │  └─ вход L
│  │  │  │  └─ отвод p[174] · 255 ← ↩ A7
│  │  │  ├─ отвод p[102] · 101 ← см. A5
│  │  │  ├─ отвод p[48] · 32 ← см. A3
│  │  │  ├─ отвод p[14] · 205 ← см. A1
│  │  │  ├─ отвод p[247] · 1833 ← A24 · p[1535] · сумма
│  │  │  │  ├─ отвод p[1446] · 2040 ← A23 · p[1497] · сумма
│  │  │  │  │  ├─ отвод p[1358] · 3932 ← см. A21
│  │  │  │  │  ├─ отвод p[1432] · 1 ← см. A22
│  │  │  │  │  └─ отвод p[1446] · 2040 ← ↩ A23
│  │  │  │  ├─ отвод p[1358] · 3932 ← A21 · p[1377] · сумма
│  │  │  │  │  ├─ отвод p[1287] · 564 ← см. A20
│  │  │  │  │  ├─ отвод p[1234] · 1568 ← см. A26
│  │  │  │  │  ├─ отвод p[1161] · 213 ← см. A19
│  │  │  │  │  ├─ отвод p[1088] · 125 ← см. A17
│  │  │  │  │  ├─ отвод p[1014] · 37 ← см. A15
│  │  │  │  │  └─ отвод p[980] · 205 ← см. A1
│  │  │  │  └─ отвод p[1432] · 1 ← A22 · p[1462] · сумма
│  │  │  │     ├─ отвод p[1358] · 3932 ← см. A21
│  │  │  │     └─ отвод p[1432] · 1 ← ↩ A22
│  │  │  └─ отвод p[346] · 513 ← ↩ A8
│  │  ├─ отвод p[174] · 255 ← см. A7
│  │  ├─ отвод p[102] · 101 ← см. A5
│  │  ├─ отвод p[48] · 32 ← см. A3
│  │  ├─ отвод p[14] · 205 ← см. A1
│  │  └─ отвод p[247] · 1833 ← см. A24
│  ├─ отвод p[671] · 1475 ← см. A9
│  ├─ отвод p[685] · 2738 ← см. A9
│  ├─ отвод p[696] · 541 ← A12 · p[616] · сумма
│  │  ├─ отвод p[455] · 1 ← A10 · p[484] · сумма
│  │  │  ├─ отвод p[417] · 3418 ← см. A9
│  │  │  └─ отвод p[455] · 1 ← ↩ A10
│  │  ├─ отвод p[503] · 1 ← A11 · p[552] · сумма
│  │  │  ├─ отвод p[455] · 1 ← см. A10
│  │  │  └─ отвод p[503] · 1 ← ↩ A11
│  │  └─ отвод p[564] · 1073 ← ↩ A12
│  ├─ отвод p[707] · 814 ← A13 · p[652] · сумма
│  │  ├─ отвод p[564] · 1073 ← см. A12
│  │  ├─ отвод p[455] · 1 ← см. A10
│  │  └─ отвод p[503] · 1 ← см. A11
│  ├─ отвод p[718] · 2243 ← см. A13
│  ├─ отвод p[729] · 546 ← A25 · p[1605] · сумма
│  │  ├─ отвод p[1516] · 2858 ← см. A13
│  │  └─ отвод p[1555] · 1799 ← ↩ A25
│  ├─ отвод p[740] · 171 ← A26 · p[1641] · сумма
│  │  ├─ отвод p[1555] · 1799 ← см. A25
│  │  └─ отвод p[1516] · 2858 ← см. A13
│  ├─ отвод p[751] · 1503 ← см. A26
│  ├─ отвод p[762] · 763 ← см. A21
│  ├─ отвод p[773] · 1897 ← см. A21
│  ├─ отвод p[784] · 3173 ← см. A21
│  ├─ отвод p[795] · 759 ← см. A23
│  ├─ отвод p[806] · 1952 ← см. A23
│  ├─ отвод p[817] · 1193 ← см. A24
│  ├─ отвод p[174] · 255 ← см. A7
│  ├─ отвод p[102] · 101 ← см. A5
│  ├─ отвод p[48] · 32 ← см. A3
│  └─ отвод p[14] · 205 ← см. A1
├─ отвод p[635] · 217 ← см. A9
├─ отвод p[671] · 1475 ← см. A9
├─ отвод p[685] · 2738 ← см. A9
├─ отвод p[696] · 541 ← см. A12
├─ отвод p[707] · 814 ← см. A13
├─ отвод p[718] · 2243 ← см. A13
├─ отвод p[729] · 546 ← см. A25
├─ отвод p[740] · 171 ← см. A26
├─ отвод p[751] · 1503 ← см. A26
├─ отвод p[762] · 763 ← см. A21
├─ отвод p[773] · 1897 ← см. A21
├─ отвод p[784] · 3173 ← см. A21
├─ отвод p[795] · 759 ← см. A23
├─ отвод p[806] · 1952 ← см. A23
├─ отвод p[817] · 1193 ← см. A24
├─ отвод p[174] · 255 ← см. A7
├─ отвод p[102] · 101 ← см. A5
├─ отвод p[48] · 32 ← см. A3
└─ отвод p[14] · 205 ← см. A1
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1843] · 1 ← A27 · p[1931] · сумма
   │  ├─ отвод p[1843] · 1 ← ↩ A27
   │  ├─ отвод p[1625] · 893 ← см. A9
   │  ├─ отвод p[1661] · 2003 ← см. A9
   │  ├─ отвод p[1674] · 3335 ← см. A9
   │  ├─ отвод p[1684] · 139 ← см. A13
   │  ├─ отвод p[1694] · 1549 ← см. A13
   │  ├─ отвод p[1704] · 2812 ← см. A13
   │  ├─ отвод p[1714] · 1364 ← см. A25
   │  ├─ отвод p[1724] · 884 ← см. A26
   │  ├─ отвод p[1734] · 463 ← A20 · p[1339] · сумма
   │  │  ├─ отвод p[1234] · 1568 ← см. A26
   │  │  ├─ отвод p[1161] · 213 ← A19 · p[1215] · сумма
   │  │  │  ├─ отвод p[1088] · 125 ← A17 · p[1142] · сумма
   │  │  │  │  ├─ отвод p[1014] · 37 ← см. A15
   │  │  │  │  ├─ отвод p[980] · 205 ← см. A1
   │  │  │  │  └─ отвод p[1088] · 125 ← ↩ A17
   │  │  │  ├─ отвод p[1014] · 37 ← A15 · p[1069] · сумма
   │  │  │  │  ├─ отвод p[980] · 205 ← см. A1
   │  │  │  │  └─ отвод p[1014] · 37 ← ↩ A15
   │  │  │  ├─ отвод p[980] · 205 ← см. A1
   │  │  │  └─ отвод p[1161] · 213 ← ↩ A19
   │  │  ├─ отвод p[1088] · 125 ← см. A17
   │  │  ├─ отвод p[1014] · 37 ← см. A15
   │  │  ├─ отвод p[980] · 205 ← см. A1
   │  │  └─ отвод p[1287] · 564 ← ↩ A20
   │  ├─ отвод p[1744] · 1420 ← см. A21
   │  ├─ отвод p[1754] · 2701 ← см. A21
   │  ├─ отвод p[1764] · 3890 ← см. A21
   │  ├─ отвод p[1774] · 1277 ← см. A23
   │  ├─ отвод p[1784] · 485 ← см. A24
   │  ├─ отвод p[1794] · 1817 ← см. A24
   │  ├─ отвод p[1161] · 213 ← см. A19
   │  ├─ отвод p[1088] · 125 ← см. A17
   │  ├─ отвод p[1014] · 37 ← см. A15
   │  └─ отвод p[980] · 205 ← см. A1
   ├─ отвод p[1625] · 893 ← см. A9
   ├─ отвод p[1661] · 2003 ← см. A9
   ├─ отвод p[1674] · 3335 ← см. A9
   ├─ отвод p[1684] · 139 ← см. A13
   ├─ отвод p[1694] · 1549 ← см. A13
   ├─ отвод p[1704] · 2812 ← см. A13
   ├─ отвод p[1714] · 1364 ← см. A25
   ├─ отвод p[1724] · 884 ← см. A26
   ├─ отвод p[1734] · 463 ← см. A20
   ├─ отвод p[1744] · 1420 ← см. A21
   ├─ отвод p[1754] · 2701 ← см. A21
   ├─ отвод p[1764] · 3890 ← см. A21
   ├─ отвод p[1774] · 1277 ← см. A23
   ├─ отвод p[1784] · 485 ← см. A24
   ├─ отвод p[1794] · 1817 ← см. A24
   ├─ отвод p[1161] · 213 ← см. A19
   ├─ отвод p[1088] · 125 ← см. A17
   ├─ отвод p[1014] · 37 ← см. A15
   └─ отвод p[980] · 205 ← см. A1
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-50",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={446,558481,{14,21,29,36,43,50,58,65,73,80,88,95},{{480,9,559413,557831},{176,9,560291,561931}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-50",
        {},
        {8,18,2048,3840,2,18},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {109230,18,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {417,10,false,false},
        // Factory duration calculation in controller cycles.
        1845};

// SOFT KNOB → RT LOW, RT MID. Slopes in 1/256 step from knob zero.
static constexpr SoftRoute70 soft[]={{10,256},{11,256}};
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
    {dial(2,448,575,458,"SOFT KNOB  10"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,520,"SIZE 26.2 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,550,388,"PDELAY   6 MS"), Graph, Normal, {
        {14, Predelay70, {{388,43851}}},
        {980, Predelay70, {{388,43851}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,486,517,509,"RT LOW   2.9 S"), Graph, RoomRT, {}},
    {dial(11,486,517,507,"RT MID   2.3 S"), Graph, RoomRT, {}},
    {dial(12,497,527,504,"XOVER 1.55 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,521,"RT HC 8.19 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .22 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .22 S"), Controller, Normal, {}},
    {dial(20,462,561,544,"DIFFUSION 82"), Graph, RoomFilter, {}},
    {dial(21,462,561,506,"ATTACK 44"), Controller, Normal, {}},
    {dial(22,462,561,504,"DEFINITION 42"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,631,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,631,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,631,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,631,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,631,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,631,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-50",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-50","3-50 VOX PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
