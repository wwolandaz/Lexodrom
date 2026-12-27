#pragma once
// 480L · 480-189 · 19.9 ECHO  PLATE
// Один пресет. Общая арифметика в algorithms/480L/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_plate(Dsp &,uint32_t,int,int);
namespace p480_189 {

static constexpr Patch dsp{kernel_480L_plate, "480L/plate", R"DSP(480L · 19.9 ECHO  PLATE
48000 Гц · входов 2 · выходов 2 · 227 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   3       0 … 7          5   RTL BASS MULTPLY        Graph · ConcertPlateBass480
   2       0 … 63        45   RTM RT MID SEC          Graph · ConcertPlateRT480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ConcertPlateCross480
  21       0 … 63        33   RTC RT HF CUT HZ        Graph · ConcertPlateLoop480
   6       0 … 99        31   ATK ATTACK              Graph · PlateAttack480
   4       0 … 255        9   PDLY PREDELAY MSEC      Graph · Predelay480
  19       0 … 63        51   HFC HF CUTOFF HZ        Graph · ConcertPlateCut480
  22       0 … 99        41   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · PlateMode480
   0       0 … 31        17   SIZ SIZE METERS         Graph · PlateSize480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · PlateMix480
   8       0 … 26        20   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        20   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        15   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26        15   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26         0   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255      115   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255      112   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255      230   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255      220   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255        0   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Пластины. Два банка задержек, коэффициенты затухания и смешение выходных каналов.
Память · записей A = 14, B = 13. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[122] · 1 ← A5 · p[129] · сумма
      ├─ отвод p[109] · 11042 ← A10 · p[168] · сумма
      │  ├─ отвод p[156] · 201 ← A9 · p[164] · сумма
      │  │  ├─ отвод p[156] · 201 ← ↩ A9
      │  │  ├─ отвод p[145] · 132 ← A8 · p[153] · сумма
      │  │  │  ├─ отвод p[145] · 132 ← ↩ A8
      │  │  │  ├─ отвод p[133] · 74 ← см. A7
      │  │  │  └─ вход L
      │  │  ├─ отвод p[133] · 74 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[133] · 74 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[145] · 132 ← см. A8
      │  ├─ отвод p[133] · 74 ← см. A7
      │  └─ вход L
      ├─ отвод p[104] · 1869 ← A4 · p[33] · сумма
      │  ├─ отвод p[17] · 2237 ← A3 · p[25] · сумма
      │  │  ├─ отвод p[17] · 2237 ← ↩ A3
      │  │  ├─ отвод p[13] · 866 ← см. A10
      │  │  └─ отвод p[8] · 3553 ← A2 · p[9] · сумма
      │  │     ├─ кадр −1 ← см. Z1
      │  │     ├─ кадр −1 ← см. Z0
      │  │     └─ кадр −1 ← см. Z6
      │  ├─ отвод p[13] · 866 ← см. A10
      │  └─ отвод p[8] · 3553 ← см. A2
      ├─ отвод p[100] · 213 ← см. A4
      ├─ отвод p[96] · 104 ← см. A3
      ├─ отвод p[92] · 2788 ← см. A2
      ├─ отвод p[89] · 1012 ← см. A2
      ├─ отвод p[86] · 672 ← A1 · p[3] · сумма
      │  ├─ кадр −1 ← Z1
      │  │  └─ отвод p[223] · 1333 ← ↩ A1
      │  └─ кадр −1 ← Z0 · сумма
      │     ├─ отвод p[221] · 2673 ← см. A10
      │     ├─ отвод p[206] · 1 ← A14 · p[217] · сумма
      │     │  ├─ отвод p[206] · 1 ← ↩ A14
      │     │  └─ отвод p[201] · 4250 ← см. A13
      │     └─ отвод p[201] · 4250 ← A13 · p[202] · сумма
      │        ├─ отвод p[190] · 638 ← см. A12
      │        ├─ отвод p[186] · 4512 ← см. A10
      │        ├─ отвод p[180] · 1395 ← см. A10
      │        ├─ отвод p[178] · 1 ← см. A11
      │        └─ отвод p[147] · 2345 ← см. B2
      ├─ отвод p[83] · 3405 ← см. A13
      ├─ отвод p[79] · 1836 ← см. A13
      ├─ отвод p[48] · 22082 ← B9 · p[174] · сумма
      │  ├─ отвод p[163] · 264 ← B8 · p[170] · сумма
      │  │  ├─ отвод p[163] · 264 ← ↩ B8
      │  │  ├─ отвод p[152] · 156 ← B7 · p[159] · сумма
      │  │  │  ├─ отвод p[152] · 156 ← ↩ B7
      │  │  │  ├─ отвод p[139] · 46 ← см. B6
      │  │  │  └─ вход R
      │  │  ├─ отвод p[139] · 46 ← B6 · p[148] · сумма
      │  │  │  ├─ отвод p[139] · 46 ← ↩ B6
      │  │  │  └─ вход R
      │  │  └─ вход R
      │  ├─ отвод p[152] · 156 ← см. B7
      │  ├─ отвод p[139] · 46 ← см. B6
      │  └─ вход R
      ├─ отвод p[44] · 2259 ← B2 · p[20] · сумма
      │  ├─ отвод p[6] · 2536 ← B1 · p[14] · сумма
      │  │  ├─ отвод p[6] · 2536 ← ↩ B1
      │  │  ├─ отвод p[2] · 1060 ← см. B9
      │  │  ├─ кадр −1 ← Z3 · сумма
      │  │  │  ├─ отвод p[215] · 1 ← см. B13
      │  │  │  └─ отвод p[210] · 4951 ← см. B12
      │  │  └─ кадр −1 ← Z2
      │  │     └─ отвод p[210] · 4951 ← см. B12
      │  ├─ отвод p[2] · 1060 ← см. B9
      │  ├─ кадр −1 ← см. Z3
      │  └─ кадр −1 ← см. Z2
      ├─ отвод p[40] · 603 ← см. B2
      ├─ отвод p[36] · 1587 ← см. B1
      ├─ отвод p[32] · 4894 ← B12 · p[212] · сумма
      │  ├─ отвод p[199] · 644 ← B11 · p[207] · сумма
      │  │  ├─ отвод p[199] · 644 ← ↩ B11
      │  │  ├─ отвод p[194] · 5464 ← см. B9
      │  │  ├─ отвод p[188] · 1862 ← см. B9
      │  │  ├─ отвод p[184] · 1 ← B10 · p[191] · сумма
      │  │  │  ├─ отвод p[184] · 1 ← ↩ B10
      │  │  │  └─ отвод p[158] · 1948 ← см. A4
      │  │  └─ отвод p[158] · 1948 ← см. A4
      │  ├─ отвод p[194] · 5464 ← см. B9
      │  ├─ отвод p[188] · 1862 ← см. B9
      │  ├─ отвод p[184] · 1 ← см. B10
      │  └─ отвод p[158] · 1948 ← см. A4
      ├─ отвод p[28] · 3417 ← см. B12
      ├─ отвод p[24] · 1824 ← см. B12
      ├─ отвод p[19] · 576 ← см. B11
      ├─ отвод p[69] · 272 ← см. A13
      └─ отвод p[115] · 4 ← см. A14
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[127] · 1 ← B4 · p[125] · сумма
      ├─ отвод p[94] · 10754 ← см. B9
      ├─ отвод p[65] · 21122 ← см. A10
      ├─ отвод p[61] · 1098 ← см. A4
      ├─ отвод p[57] · 1696 ← см. A3
      ├─ отвод p[54] · 3496 ← см. A2
      ├─ отвод p[50] · 1926 ← см. A2
      ├─ отвод p[46] · 172 ← см. A2
      ├─ отвод p[42] · 4147 ← см. A13
      ├─ отвод p[38] · 2491 ← см. A13
      ├─ отвод p[30] · 1111 ← см. A13
      ├─ отвод p[77] · 1314 ← см. B12
      ├─ отвод p[74] · 1483 ← см. B2
      ├─ отвод p[71] · 2426 ← см. B1
      ├─ отвод p[67] · 943 ← см. B1
      ├─ отвод p[63] · 4003 ← см. B12
      ├─ отвод p[59] · 2416 ← см. B12
      ├─ отвод p[52] · 1007 ← см. B12
      └─ отвод p[102] · 1 ← B3 · p[116] · сумма
         ├─ отвод p[94] · 10754 ← см. B9
         ├─ отвод p[65] · 21122 ← см. A10
         ├─ отвод p[61] · 1098 ← см. A4
         ├─ отвод p[57] · 1696 ← см. A3
         ├─ отвод p[54] · 3496 ← см. A2
         ├─ отвод p[50] · 1926 ← см. A2
         ├─ отвод p[46] · 172 ← см. A2
         ├─ отвод p[42] · 4147 ← см. A13
         ├─ отвод p[38] · 2491 ← см. A13
         ├─ отвод p[30] · 1111 ← см. A13
         ├─ отвод p[77] · 1314 ← см. B12
         ├─ отвод p[74] · 1483 ← см. B2
         ├─ отвод p[71] · 2426 ← см. B1
         ├─ отвод p[67] · 943 ← см. B1
         ├─ отвод p[63] · 4003 ← см. B12
         ├─ отвод p[59] · 2416 ← см. B12
         ├─ отвод p[52] · 1007 ← см. B12
         └─ отвод p[102] · 1 ← ↩ B3
Ветвь Z6
└─ отвод p[223] · 1333 ← см. A1
Ветвь A12 · p[196]
├─ отвод p[190] · 638 ← ↩ A12
├─ отвод p[186] · 4512 ← см. A10
├─ отвод p[180] · 1395 ← см. A10
├─ отвод p[178] · 1 ← A11 · p[181] · сумма
│  ├─ отвод p[178] · 1 ← ↩ A11
│  └─ отвод p[147] · 2345 ← см. B2
└─ отвод p[147] · 2345 ← см. B2
Ветвь B13 · p[225]
├─ отвод p[215] · 1 ← ↩ B13
└─ отвод p[210] · 4951 ← см. B12
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-189",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(3,0,7,5,"RTL BASS MULTPLY"), Graph, ConcertPlateBass480, {}},
    {dial(2,0,63,45,"RTM RT MID SEC"), Graph, ConcertPlateRT480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ConcertPlateCross480, {}},
    {dial(21,0,63,33,"RTC RT HF CUT HZ"), Graph, ConcertPlateLoop480, {}},
    {dial(6,0,99,31,"ATK ATTACK"), Graph, PlateAttack480, {}},
    {dial(4,0,255,9,"PDLY PREDELAY MSEC"), Graph, Predelay480, {}, {
        {2,41156,1}, {13,40962,0}, {81,40962,0}, {106,40962,0}, {180,41491,0}, {186,44608,0}, {188,41958,0}, {194,45560,0}, {221,42769,0}
    }},
    {dial(19,0,63,51,"HFC HF CUTOFF HZ"), Graph, ConcertPlateCut480, {}},
    {dial(22,0,99,41,"DIF DIFFUSION"), Graph, Network480, {
        {137, DiffuserGain, {}, -112},
        {144, DiffuserGain, {}, 224},
        {146, DiffuserGain, {}, -112},
        {150, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 224},
        {155, DiffuserGain, {}, 192},
        {157, DiffuserGain, {}, -96},
        {161, DiffuserGain, {}, -80},
        {162, DiffuserGain, {}, 192},
        {166, DiffuserGain, {}, 160},
        {167, DiffuserGain, {}, -80},
        {173, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,0,"DCO DECAY OPT"), Graph, PlateMode480, {}},
    {dial(0,0,31,17,"SIZ SIZE METERS"), Graph, PlateSize480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, PlateMix480, {}},
    {dial(8,0,26,20,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {110, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,20,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {97, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,15,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {51, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,15,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {68, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,0,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {114, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {101, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,115,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {109, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,112,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {94, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,230,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {48, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,220,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {65, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,0,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {111, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {98, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-189",23,fields,nullptr,0,0,0,741};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-189","19.9 ECHO  PLATE",480,48000,2,227,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
