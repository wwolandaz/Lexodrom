#pragma once
// 480L · 480-132 · 14.2 LIVING ROOM
// Один пресет. Общая арифметика в algorithms/480L/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_hall(Dsp &,uint32_t,int,int);
namespace p480_132 {

static constexpr Patch dsp{kernel_480L_hall, "480L/hall", R"DSP(480L · 14.2 LIVING ROOM
48000 Гц · входов 2 · выходов 2 · 237 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Детектор уровня → DECAY OPT и сканирование

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63         0   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255       24   SHP SHAPE               Graph · HallShape480
   5       0 … 255      245   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31         6   SIZ SIZE METERS         Graph · HallSize480
  19       0 … 63        30   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        3   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        31   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        38   DIF DIFFUSION           Graph · Network480
  23       0 … 19        14   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        21   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        21   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        21   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26        21   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26        21   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26        21   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255        4   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255        6   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255        5   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255        7   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255        6   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255        4   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Зал со стереофонической обратной связью. В пресетах с DCO детектор пиков управляет шестью коэффициентами.
Память · записей A = 14, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z3
   └─ отвод p[110] · 1 ← A6 · p[125] · сумма
      ├─ отвод p[103] · 578 ← A10 · p[169] · сумма
      │  ├─ отвод p[152] · 199 ← A9 · p[161] · сумма
      │  │  ├─ отвод p[152] · 199 ← ↩ A9
      │  │  ├─ отвод p[137] · 120 ← A8 · p[147] · сумма
      │  │  │  ├─ отвод p[137] · 120 ← ↩ A8
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[137] · 120 ← см. A8
      │  └─ вход L
      ├─ отвод p[99] · 386 ← см. A10
      ├─ отвод p[95] · 290 ← см. A10
      ├─ отвод p[91] · 1190 ← A4 · p[26]
      │  └─ отвод p[11] · 766 ← A3 · p[18]
      │     └─ отвод p[5] · 1672 ← A2 · p[8]
      │        └─ кадр −1 ← см. Z5
      ├─ отвод p[49] · 482 ← B8 · p[140] · сумма
      │  ├─ отвод p[124] · 165 ← B7 · p[134] · сумма
      │  │  ├─ отвод p[124] · 165 ← ↩ B7
      │  │  └─ отвод p[127] · 1 ← B11 · p[163] · сумма
      │  │     ├─ отвод p[146] · 104 ← см. B10
      │  │     └─ вход R
      │  └─ отвод p[127] · 1 ← см. B11
      ├─ отвод p[45] · 475 ← B3 · p[20]
      │  └─ отвод p[7] · 1150 ← B2 · p[13]
      │     └─ кадр −1 ← Z2
      │        └─ отвод p[236] · 1676 ← см. B1
      ├─ отвод p[41] · 653 ← см. B2
      ├─ отвод p[37] · 1499 ← B1 · p[2]
      │  └─ кадр −1 ← Z1
      │     └─ отвод p[228] · 608 ← B16 · p[232]
      │        └─ отвод p[206] · 2298 ← см. B14
      ├─ отвод p[33] · 540 ← см. B1
      ├─ отвод p[29] · 208 ← см. B16
      ├─ отвод p[25] · 1746 ← B14 · p[209]
      │  └─ отвод p[192] · 314 ← B13 · p[202] · сумма
      │     ├─ отвод p[190] · 1 ← B12 · p[195] · сумма
      │     │  ├─ отвод p[190] · 1 ← ↩ B12
      │     │  ├─ отвод p[168] · 4611 ← см. B8
      │     │  ├─ отвод p[160] · 1132 ← см. B8
      │     │  └─ отвод p[158] · 1189 ← см. A4
      │     ├─ отвод p[168] · 4611 ← см. B8
      │     ├─ отвод p[160] · 1132 ← см. B8
      │     └─ отвод p[158] · 1189 ← см. A4
      ├─ отвод p[17] · 794 ← см. B14
      ├─ отвод p[82] · 470 ← см. A4
      ├─ отвод p[79] · 164 ← см. A3
      ├─ отвод p[75] · 1043 ← см. A2
      ├─ отвод p[71] · 586 ← A1 · p[0]
      │  └─ кадр −1 ← Z0
      │     └─ отвод p[212] · 1937 ← A13 · p[215]
      │        └─ отвод p[198] · 347 ← см. A12
      ├─ отвод p[67] · 1653 ← см. A13
      ├─ отвод p[63] · 879 ← см. A13
      ├─ отвод p[57] · 68 ← см. A13
      └─ отвод p[105] · 1 ← A5 · p[116] · сумма
         ├─ отвод p[103] · 578 ← см. A10
         ├─ отвод p[99] · 386 ← см. A10
         ├─ отвод p[95] · 290 ← см. A10
         ├─ отвод p[91] · 1190 ← см. A4
         ├─ отвод p[49] · 482 ← см. B8
         ├─ отвод p[45] · 475 ← см. B3
         ├─ отвод p[41] · 653 ← см. B2
         ├─ отвод p[37] · 1499 ← см. B1
         ├─ отвод p[33] · 540 ← см. B1
         ├─ отвод p[29] · 208 ← см. B16
         ├─ отвод p[25] · 1746 ← см. B14
         ├─ отвод p[17] · 794 ← см. B14
         ├─ отвод p[82] · 470 ← см. A4
         ├─ отвод p[79] · 164 ← см. A3
         ├─ отвод p[75] · 1043 ← см. A2
         ├─ отвод p[71] · 586 ← см. A1
         ├─ отвод p[67] · 1653 ← см. A13
         ├─ отвод p[63] · 879 ← см. A13
         ├─ отвод p[57] · 68 ← см. A13
         └─ отвод p[105] · 1 ← ↩ A5
Выход R
└─ кадр −1 ← Z4
   └─ отвод p[118] · 1 ← B5 · p[121] · сумма
      ├─ отвод p[97] · 386 ← см. B8
      ├─ отвод p[93] · 578 ← см. B8
      ├─ отвод p[89] · 290 ← см. B8
      ├─ отвод p[86] · 871 ← см. B3
      ├─ отвод p[55] · 674 ← см. A10
      ├─ отвод p[51] · 951 ← см. A4
      ├─ отвод p[47] · 728 ← см. A3
      ├─ отвод p[43] · 1626 ← см. A2
      ├─ отвод p[39] · 387 ← см. A2
      ├─ отвод p[35] · 175 ← см. A1
      ├─ отвод p[31] · 1269 ← см. A13
      ├─ отвод p[23] · 557 ← см. A13
      ├─ отвод p[77] · 0 ← см. B3
      ├─ отвод p[73] · 206 ← см. B2
      ├─ отвод p[69] · 1042 ← см. B1
      ├─ отвод p[65] · 77 ← см. B1
      ├─ отвод p[61] · 2224 ← см. B14
      ├─ отвод p[59] · 1211 ← см. B14
      ├─ отвод p[53] · 238 ← см. B14
      └─ отвод p[101] · 1 ← B4 · p[111] · сумма
         ├─ отвод p[97] · 386 ← см. B8
         ├─ отвод p[93] · 578 ← см. B8
         ├─ отвод p[89] · 290 ← см. B8
         ├─ отвод p[86] · 871 ← см. B3
         ├─ отвод p[55] · 674 ← см. A10
         ├─ отвод p[51] · 951 ← см. A4
         ├─ отвод p[47] · 728 ← см. A3
         ├─ отвод p[43] · 1626 ← см. A2
         ├─ отвод p[39] · 387 ← см. A2
         ├─ отвод p[35] · 175 ← см. A1
         ├─ отвод p[31] · 1269 ← см. A13
         ├─ отвод p[23] · 557 ← см. A13
         ├─ отвод p[77] · 0 ← см. B3
         ├─ отвод p[73] · 206 ← см. B2
         ├─ отвод p[69] · 1042 ← см. B1
         ├─ отвод p[65] · 77 ← см. B1
         ├─ отвод p[61] · 2224 ← см. B14
         ├─ отвод p[59] · 1211 ← см. B14
         ├─ отвод p[53] · 238 ← см. B14
         └─ отвод p[101] · 1 ← ↩ B4
Ветвь Z5
└─ отвод p[230] · 612 ← см. A1
Ветвь B10 · p[155]
├─ отвод p[146] · 104 ← ↩ B10
└─ вход R
Ветвь A12 · p[207]
├─ отвод p[194] · 1 ← A11 · p[200] · сумма
│  ├─ отвод p[194] · 1 ← ↩ A11
│  ├─ отвод p[174] · 2586 ← см. A10
│  ├─ отвод p[166] · 289 ← см. A10
│  └─ отвод p[154] · 1133 ← см. B3
├─ отвод p[174] · 2586 ← см. A10
├─ отвод p[166] · 289 ← см. A10
└─ отвод p[154] · 1133 ← см. B3
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-132",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,234,4,15,22}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(2,0,63,0,"RTM RT MID SEC"), Graph, DecayTime, {
        {12, HalfGain, {}, 1},
        {16, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {231, HalfGain, {}, 1},
        {235, FullGain, {}, -1},
    }},
    {dial(6,0,255,24,"SHP SHAPE"), Graph, HallShape480, {}},
    {dial(5,0,255,245,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,6,"SIZ SIZE METERS"), Graph, HallSize480, {}},
    {dial(19,0,63,30,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,3,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {89,40962,0}, {95,40962,0}, {160,41804,0}, {166,40961,0}, {168,45283,0}, {172,53926,0}, {174,43258,0}, {176,60893,0}, {178,48799,0}, {181,56768,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,31,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,38,"DIF DIFFUSION"), Graph, Network480, {
        {128, DiffuserGain, {}, -160},
        {138, DiffuserGain, {}, 160},
        {142, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 192},
        {153, DiffuserGain, {}, -96},
        {157, DiffuserGain, {}, -80},
        {159, DiffuserGain, {}, 192},
        {165, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,14,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,21,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,21,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {96, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,21,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {52, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,21,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {56, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,21,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {104, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,21,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {100, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,4,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {99, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,6,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {93, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,5,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {49, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,7,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {55, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,6,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {103, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,4,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {97, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-132",24,fields,nullptr,0,0,0,860};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={42,2524,18,4,24,145,4,12,2,11,false,124,0,13,2};

static constexpr Preset description{
    {"480-132","14.2 LIVING ROOM",480,48000,2,237,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_hall, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
