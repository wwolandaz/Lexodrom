#pragma once
// PCM70 · 70-2-52 · 2-52 GATED PLATE
// Один пресет. Общая арифметика в algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_2_52 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 2-52 GATED PLATE
33854 Гц · входов 1 · выходов 2 · 1947 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ GATE → раздельные полосы LOW и MID → STOP
GATE · уровни 30 → 0, позиция 386, период 167, шаг 7, групп 5.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     491 … 532      497   SIZE  9.9 M             Graph · PlateSize70
   4     384 … 639      386   GATE  36 MS             Graph · GateTime
   5     385 … 638      397   PDELAY  24 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      526   RT LOW   5.6 S          Graph · RoomRT
  11     496 … 527      526   RT MID   5.6 S          Graph · RoomRT
  12     497 … 527      499   XOVER 530 HZ            Controller
  13     496 … 527      527   RT HC 15.0 KHZ          Controller
  14     496 … 527      498   RTL STOP .13 S          Controller
  15     496 … 527      496   RTM STOP .08 S          Controller
  20     462 … 561      561   DIFFUSION 99            Graph · RoomFilter
  21     462 … 561      504   ATTACK 42               Controller
  22     462 … 561      462   DEFINITION  0           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Controller
  41     400 … 682      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 682      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 682      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 682      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 682      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 682      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Пластина. Амплитуда входа управляет аттенюаторами обратной связи через детектор пиков.
Память · записей A = 27, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[872] · 1 ← A14 · p[960] · сумма
│  ├─ отвод p[872] · 1 ← ↩ A14
│  ├─ отвод p[635] · 82 ← A9 · p[436] · сумма
│  │  ├─ отвод p[346] · 194 ← A8 · p[398] · сумма
│  │  │  ├─ отвод p[174] · 96 ← A7 · p[228] · сумма
│  │  │  │  ├─ отвод p[102] · 38 ← A5 · p[155] · сумма
│  │  │  │  │  ├─ отвод p[48] · 12 ← см. A3
│  │  │  │  │  ├─ отвод p[14] · 817 ← см. A1
│  │  │  │  │  └─ отвод p[102] · 38 ← ↩ A5
│  │  │  │  ├─ отвод p[48] · 12 ← A3 · p[83] · сумма
│  │  │  │  │  ├─ отвод p[14] · 817 ← см. A1
│  │  │  │  │  └─ отвод p[48] · 12 ← ↩ A3
│  │  │  │  ├─ отвод p[14] · 817 ← A1 · p[26]
│  │  │  │  │  └─ вход L
│  │  │  │  └─ отвод p[174] · 96 ← ↩ A7
│  │  │  ├─ отвод p[102] · 38 ← см. A5
│  │  │  ├─ отвод p[48] · 12 ← см. A3
│  │  │  ├─ отвод p[14] · 817 ← см. A1
│  │  │  ├─ отвод p[247] · 704 ← A24 · p[1535] · сумма
│  │  │  │  ├─ отвод p[1446] · 772 ← A23 · p[1497] · сумма
│  │  │  │  │  ├─ отвод p[1358] · 1488 ← см. A21
│  │  │  │  │  └─ отвод p[1446] · 772 ← ↩ A23
│  │  │  │  └─ отвод p[1358] · 1488 ← A21 · p[1377] · сумма
│  │  │  │     ├─ отвод p[1287] · 213 ← см. A20
│  │  │  │     ├─ отвод p[1234] · 594 ← см. A26
│  │  │  │     ├─ отвод p[1161] · 80 ← см. A19
│  │  │  │     ├─ отвод p[1088] · 47 ← см. A17
│  │  │  │     ├─ отвод p[1014] · 14 ← см. A15
│  │  │  │     └─ отвод p[980] · 817 ← см. A1
│  │  │  └─ отвод p[346] · 194 ← ↩ A8
│  │  ├─ отвод p[174] · 96 ← см. A7
│  │  ├─ отвод p[102] · 38 ← см. A5
│  │  ├─ отвод p[48] · 12 ← см. A3
│  │  ├─ отвод p[14] · 817 ← см. A1
│  │  └─ отвод p[247] · 704 ← см. A24
│  ├─ отвод p[671] · 558 ← см. A9
│  ├─ отвод p[685] · 1036 ← см. A9
│  ├─ отвод p[696] · 205 ← A12 · p[616] · сумма
│  │  ├─ отвод p[455] · 1 ← A10 · p[484]
│  │  │  └─ отвод p[417] · 1293 ← см. A9
│  │  └─ отвод p[564] · 406 ← ↩ A12
│  ├─ отвод p[707] · 308 ← A13 · p[652] · сумма
│  │  ├─ отвод p[564] · 406 ← см. A12
│  │  └─ отвод p[455] · 1 ← см. A10
│  ├─ отвод p[718] · 849 ← см. A13
│  ├─ отвод p[729] · 206 ← A25 · p[1605] · сумма
│  │  ├─ отвод p[1516] · 1082 ← см. A13
│  │  └─ отвод p[1555] · 680 ← ↩ A25
│  ├─ отвод p[740] · 65 ← A26 · p[1641] · сумма
│  │  ├─ отвод p[1555] · 680 ← см. A25
│  │  └─ отвод p[1516] · 1082 ← см. A13
│  ├─ отвод p[751] · 569 ← см. A26
│  ├─ отвод p[762] · 289 ← см. A21
│  ├─ отвод p[773] · 718 ← см. A21
│  ├─ отвод p[784] · 1201 ← см. A21
│  ├─ отвод p[795] · 287 ← см. A23
│  ├─ отвод p[806] · 739 ← см. A23
│  ├─ отвод p[817] · 452 ← см. A24
│  ├─ отвод p[174] · 96 ← см. A7
│  ├─ отвод p[102] · 38 ← см. A5
│  ├─ отвод p[48] · 12 ← см. A3
│  └─ отвод p[14] · 817 ← см. A1
├─ отвод p[635] · 82 ← см. A9
├─ отвод p[671] · 558 ← см. A9
├─ отвод p[685] · 1036 ← см. A9
├─ отвод p[696] · 205 ← см. A12
├─ отвод p[707] · 308 ← см. A13
├─ отвод p[718] · 849 ← см. A13
├─ отвод p[729] · 206 ← см. A25
├─ отвод p[740] · 65 ← см. A26
├─ отвод p[751] · 569 ← см. A26
├─ отвод p[762] · 289 ← см. A21
├─ отвод p[773] · 718 ← см. A21
├─ отвод p[784] · 1201 ← см. A21
├─ отвод p[795] · 287 ← см. A23
├─ отвод p[806] · 739 ← см. A23
├─ отвод p[817] · 452 ← см. A24
├─ отвод p[174] · 96 ← см. A7
├─ отвод p[102] · 38 ← см. A5
├─ отвод p[48] · 12 ← см. A3
└─ отвод p[14] · 817 ← см. A1
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1843] · 1 ← A27 · p[1931] · сумма
   │  ├─ отвод p[1843] · 1 ← ↩ A27
   │  ├─ отвод p[1625] · 338 ← см. A9
   │  ├─ отвод p[1661] · 758 ← см. A9
   │  ├─ отвод p[1674] · 1262 ← см. A9
   │  ├─ отвод p[1684] · 53 ← см. A13
   │  ├─ отвод p[1694] · 586 ← см. A13
   │  ├─ отвод p[1704] · 1064 ← см. A13
   │  ├─ отвод p[1714] · 516 ← см. A25
   │  ├─ отвод p[1724] · 335 ← см. A26
   │  ├─ отвод p[1734] · 175 ← A20 · p[1339] · сумма
   │  │  ├─ отвод p[1234] · 594 ← см. A26
   │  │  ├─ отвод p[1161] · 80 ← A19 · p[1215] · сумма
   │  │  │  ├─ отвод p[1088] · 47 ← A17 · p[1142] · сумма
   │  │  │  │  ├─ отвод p[1014] · 14 ← см. A15
   │  │  │  │  ├─ отвод p[980] · 817 ← см. A1
   │  │  │  │  └─ отвод p[1088] · 47 ← ↩ A17
   │  │  │  ├─ отвод p[1014] · 14 ← A15 · p[1069] · сумма
   │  │  │  │  ├─ отвод p[980] · 817 ← см. A1
   │  │  │  │  └─ отвод p[1014] · 14 ← ↩ A15
   │  │  │  ├─ отвод p[980] · 817 ← см. A1
   │  │  │  └─ отвод p[1161] · 80 ← ↩ A19
   │  │  ├─ отвод p[1088] · 47 ← см. A17
   │  │  ├─ отвод p[1014] · 14 ← см. A15
   │  │  ├─ отвод p[980] · 817 ← см. A1
   │  │  └─ отвод p[1287] · 213 ← ↩ A20
   │  ├─ отвод p[1744] · 537 ← см. A21
   │  ├─ отвод p[1754] · 1022 ← см. A21
   │  ├─ отвод p[1764] · 1472 ← см. A21
   │  ├─ отвод p[1774] · 483 ← см. A23
   │  ├─ отвод p[1784] · 184 ← см. A24
   │  ├─ отвод p[1794] · 688 ← см. A24
   │  ├─ отвод p[1161] · 80 ← см. A19
   │  ├─ отвод p[1088] · 47 ← см. A17
   │  ├─ отвод p[1014] · 14 ← см. A15
   │  └─ отвод p[980] · 817 ← см. A1
   ├─ отвод p[1625] · 338 ← см. A9
   ├─ отвод p[1661] · 758 ← см. A9
   ├─ отвод p[1674] · 1262 ← см. A9
   ├─ отвод p[1684] · 53 ← см. A13
   ├─ отвод p[1694] · 586 ← см. A13
   ├─ отвод p[1704] · 1064 ← см. A13
   ├─ отвод p[1714] · 516 ← см. A25
   ├─ отвод p[1724] · 335 ← см. A26
   ├─ отвод p[1734] · 175 ← см. A20
   ├─ отвод p[1744] · 537 ← см. A21
   ├─ отвод p[1754] · 1022 ← см. A21
   ├─ отвод p[1764] · 1472 ← см. A21
   ├─ отвод p[1774] · 483 ← см. A23
   ├─ отвод p[1784] · 184 ← см. A24
   ├─ отвод p[1794] · 688 ← см. A24
   ├─ отвод p[1161] · 80 ← см. A19
   ├─ отвод p[1088] · 47 ← см. A17
   ├─ отвод p[1014] · 14 ← см. A15
   └─ отвод p[980] · 817 ← см. A1
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-52",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Gain when signal is high, gain on release, hold position, period, lane spacing.
static constexpr GateSpec gate={30,0,386,167,7,5,{
    {258,259,263,264,269,270,275,276,282,292},
    {524,525,529,530,535,536,541,542,548,555},
    {1245,1246,1250,1251,1256,1257,1262,1263,1269,1278},
    {1369,1370,1374,1375,1379,1380,1385,1386,1392,1402},
    {1527,1528,1532,1533,1538,1539,1544,1545,1551,1562},
}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={462,557332,{14,21,29,36,43,50,58,65,73,80,88,95},{{400,2,563229,557559},{256,2,564404,557831},{224,2,562642,555932},{176,2,563523,557831},{224,2,562642,555932},{256,2,564404,557831},{224,2,563376,557559},{256,2,564404,557831},{304,2,561908,554305,200},{480,2,562642,560276}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-52",
        {},
        {4,7,829,5888,1,7},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,&gate,
        // RT MID scale Q8, short decay period and two feedback limits.
        {40742,7,16,16}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,497,"SIZE  9.9 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,386,"GATE  36 MS"), Graph, GateTime, {}},
    {dial(5,385,638,397,"PDELAY  24 MS"), Graph, Normal, {
        {14, Predelay70, {{397,55414}}},
        {980, Predelay70, {{397,55414}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,526,"RT LOW   5.6 S"), Graph, RoomRT, {}},
    {dial(11,496,527,526,"RT MID   5.6 S"), Graph, RoomRT, {}},
    {dial(12,497,527,499,"XOVER 530 HZ"), Controller, Normal, {}},
    {dial(13,496,527,527,"RT HC 15.0 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,498,"RTL STOP .13 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .08 S"), Controller, Normal, {}},
    {dial(20,462,561,561,"DIFFUSION 99"), Graph, RoomFilter, {}},
    {dial(21,462,561,504,"ATTACK 42"), Controller, Normal, {}},
    {dial(22,462,561,462,"DEFINITION  0"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Controller, Normal, {}},
    {dial(41,400,682,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,682,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,682,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,682,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,682,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,682,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-52",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-52","2-52 GATED PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
