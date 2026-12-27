#pragma once
// 480L · 480-2 · 1.2 LARGE+STAGE
// Один пресет. Общая арифметика в algorithms/480L/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_hall(Dsp &,uint32_t,int,int);
namespace p480_2 {

static constexpr Patch dsp{kernel_480L_hall, "480L/hall", R"DSP(480L · 1.2 LARGE+STAGE
48000 Гц · входов 2 · выходов 2 · 237 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Детектор уровня → DECAY OPT и сканирование

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        41   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255      126   SHP SHAPE               Graph · HallShape480
   5       0 … 255      190   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        30   SIZ SIZE METERS         Graph · HallSize480
  19       0 … 63        20   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255       12   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          5   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        27   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        99   DIF DIFFUSION           Graph · Network480
  23       0 … 19         7   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        14   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        15   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        17   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26        17   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26        16   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26        16   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255        8   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255       11   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255       32   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255       28   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255       56   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255       51   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Зал со стереофонической обратной связью. В пресетах с DCO детектор пиков управляет шестью коэффициентами.
Память · записей A = 14, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z3
   └─ отвод p[110] · 1 ← A6 · p[125] · сумма
      ├─ отвод p[103] · 5378 ← A10 · p[169] · сумма
      │  ├─ отвод p[152] · 698 ← A9 · p[161] · сумма
      │  │  ├─ отвод p[152] · 698 ← ↩ A9
      │  │  ├─ отвод p[137] · 424 ← A8 · p[147] · сумма
      │  │  │  ├─ отвод p[137] · 424 ← ↩ A8
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[137] · 424 ← см. A8
      │  └─ вход L
      ├─ отвод p[99] · 770 ← см. A10
      ├─ отвод p[91] · 4181 ← A4 · p[26] · сумма
      │  ├─ отвод p[11] · 2690 ← A3 · p[18] · сумма
      │  │  ├─ отвод p[11] · 2690 ← ↩ A3
      │  │  └─ отвод p[5] · 5870 ← A2 · p[8] · сумма
      │  │     ├─ кадр −1 ← см. Z0
      │  │     └─ кадр −1 ← см. Z5
      │  └─ отвод p[5] · 5870 ← см. A2
      ├─ отвод p[49] · 3074 ← B8 · p[140] · сумма
      │  ├─ отвод p[124] · 577 ← B7 · p[134] · сумма
      │  │  ├─ отвод p[124] · 577 ← ↩ B7
      │  │  └─ отвод p[127] · 1 ← B11 · p[163] · сумма
      │  │     ├─ отвод p[146] · 368 ← см. B10
      │  │     └─ вход R
      │  └─ отвод p[127] · 1 ← см. B11
      ├─ отвод p[45] · 1670 ← B3 · p[20] · сумма
      │  ├─ отвод p[7] · 4039 ← B2 · p[13] · сумма
      │  │  ├─ отвод p[7] · 4039 ← ↩ B2
      │  │  └─ кадр −1 ← Z2
      │  │     └─ отвод p[236] · 5888 ← см. B1
      │  └─ кадр −1 ← см. Z2
      ├─ отвод p[41] · 2293 ← см. B2
      ├─ отвод p[37] · 5266 ← B1 · p[2]
      │  └─ кадр −1 ← Z1 · сумма
      │     ├─ отвод p[228] · 2133 ← B16 · p[232] · сумма
      │     │  ├─ отвод p[228] · 2133 ← ↩ B16
      │     │  ├─ отвод p[214] · 1 ← см. B15
      │     │  └─ отвод p[206] · 8069 ← см. B14
      │     ├─ отвод p[214] · 1 ← B15 · p[222] · сумма
      │     │  ├─ отвод p[214] · 1 ← ↩ B15
      │     │  └─ отвод p[206] · 8069 ← см. B14
      │     └─ отвод p[206] · 8069 ← B14 · p[209] · сумма
      │        ├─ отвод p[192] · 1105 ← см. B13
      │        ├─ отвод p[190] · 1 ← см. B12
      │        ├─ отвод p[176] · 16266 ← см. B8
      │        ├─ отвод p[172] · 10984 ← см. B8
      │        ├─ отвод p[168] · 4430 ← см. B8
      │        ├─ отвод p[160] · 1792 ← см. B8
      │        └─ отвод p[158] · 4180 ← см. A4
      ├─ отвод p[33] · 1896 ← см. B1
      ├─ отвод p[29] · 727 ← см. B16
      ├─ отвод p[25] · 6126 ← см. B14
      ├─ отвод p[17] · 2785 ← см. B14
      ├─ отвод p[82] · 1651 ← см. A4
      ├─ отвод p[79] · 576 ← см. A3
      ├─ отвод p[75] · 3662 ← см. A2
      ├─ отвод p[71] · 2058 ← A1 · p[0]
      │  └─ кадр −1 ← Z0 · сумма
      │     ├─ отвод p[230] · 2151 ← ↩ A1
      │     ├─ отвод p[218] · 1 ← A14 · p[225] · сумма
      │     │  ├─ отвод p[218] · 1 ← ↩ A14
      │     │  └─ отвод p[212] · 6804 ← см. A13
      │     └─ отвод p[212] · 6804 ← A13 · p[215] · сумма
      │        ├─ отвод p[198] · 1218 ← см. A12
      │        ├─ отвод p[194] · 1 ← см. A11
      │        ├─ отвод p[181] · 13138 ← см. A10
      │        ├─ отвод p[178] · 7096 ← см. A10
      │        ├─ отвод p[174] · 2895 ← см. A10
      │        ├─ отвод p[166] · 1153 ← см. A10
      │        └─ отвод p[154] · 3981 ← см. B3
      ├─ отвод p[67] · 5805 ← см. A13
      ├─ отвод p[63] · 3087 ← см. A13
      ├─ отвод p[57] · 237 ← см. A13
      └─ отвод p[105] · 1 ← A5 · p[116] · сумма
         ├─ отвод p[103] · 5378 ← см. A10
         ├─ отвод p[99] · 770 ← см. A10
         ├─ отвод p[91] · 4181 ← см. A4
         ├─ отвод p[49] · 3074 ← см. B8
         ├─ отвод p[45] · 1670 ← см. B3
         ├─ отвод p[41] · 2293 ← см. B2
         ├─ отвод p[37] · 5266 ← см. B1
         ├─ отвод p[33] · 1896 ← см. B1
         ├─ отвод p[29] · 727 ← см. B16
         ├─ отвод p[25] · 6126 ← см. B14
         ├─ отвод p[17] · 2785 ← см. B14
         ├─ отвод p[82] · 1651 ← см. A4
         ├─ отвод p[79] · 576 ← см. A3
         ├─ отвод p[75] · 3662 ← см. A2
         ├─ отвод p[71] · 2058 ← см. A1
         ├─ отвод p[67] · 5805 ← см. A13
         ├─ отвод p[63] · 3087 ← см. A13
         ├─ отвод p[57] · 237 ← см. A13
         └─ отвод p[105] · 1 ← ↩ A5
Выход R
└─ кадр −1 ← Z4
   └─ отвод p[118] · 1 ← B5 · p[121] · сумма
      ├─ отвод p[97] · 4898 ← см. B8
      ├─ отвод p[93] · 1058 ← см. B8
      ├─ отвод p[86] · 3058 ← см. B3
      ├─ отвод p[55] · 2690 ← см. A10
      ├─ отвод p[51] · 3341 ← см. A4
      ├─ отвод p[47] · 2558 ← см. A3
      ├─ отвод p[43] · 5710 ← см. A2
      ├─ отвод p[39] · 1359 ← см. A2
      ├─ отвод p[35] · 614 ← см. A1
      ├─ отвод p[31] · 4455 ← см. A13
      ├─ отвод p[23] · 1954 ← см. A13
      ├─ отвод p[77] · 0 ← см. B3
      ├─ отвод p[73] · 726 ← см. B2
      ├─ отвод p[69] · 3661 ← см. B1
      ├─ отвод p[65] · 273 ← см. B1
      ├─ отвод p[61] · 7805 ← см. B14
      ├─ отвод p[59] · 4247 ← см. B14
      ├─ отвод p[53] · 831 ← см. B14
      └─ отвод p[101] · 1 ← B4 · p[111] · сумма
         ├─ отвод p[97] · 4898 ← см. B8
         ├─ отвод p[93] · 1058 ← см. B8
         ├─ отвод p[86] · 3058 ← см. B3
         ├─ отвод p[55] · 2690 ← см. A10
         ├─ отвод p[51] · 3341 ← см. A4
         ├─ отвод p[47] · 2558 ← см. A3
         ├─ отвод p[43] · 5710 ← см. A2
         ├─ отвод p[39] · 1359 ← см. A2
         ├─ отвод p[35] · 614 ← см. A1
         ├─ отвод p[31] · 4455 ← см. A13
         ├─ отвод p[23] · 1954 ← см. A13
         ├─ отвод p[77] · 0 ← см. B3
         ├─ отвод p[73] · 726 ← см. B2
         ├─ отвод p[69] · 3661 ← см. B1
         ├─ отвод p[65] · 273 ← см. B1
         ├─ отвод p[61] · 7805 ← см. B14
         ├─ отвод p[59] · 4247 ← см. B14
         ├─ отвод p[53] · 831 ← см. B14
         └─ отвод p[101] · 1 ← ↩ B4
Ветвь Z5
└─ отвод p[230] · 2151 ← см. A1
Ветвь B10 · p[155]
├─ отвод p[146] · 368 ← ↩ B10
└─ вход R
Ветвь B13 · p[202]
├─ отвод p[192] · 1105 ← ↩ B13
├─ отвод p[190] · 1 ← B12 · p[195] · сумма
│  ├─ отвод p[190] · 1 ← ↩ B12
│  ├─ отвод p[176] · 16266 ← см. B8
│  ├─ отвод p[172] · 10984 ← см. B8
│  ├─ отвод p[168] · 4430 ← см. B8
│  ├─ отвод p[160] · 1792 ← см. B8
│  └─ отвод p[158] · 4180 ← см. A4
├─ отвод p[176] · 16266 ← см. B8
├─ отвод p[172] · 10984 ← см. B8
├─ отвод p[168] · 4430 ← см. B8
├─ отвод p[160] · 1792 ← см. B8
└─ отвод p[158] · 4180 ← см. A4
Ветвь A12 · p[207]
├─ отвод p[198] · 1218 ← ↩ A12
├─ отвод p[194] · 1 ← A11 · p[200] · сумма
│  ├─ отвод p[194] · 1 ← ↩ A11
│  ├─ отвод p[181] · 13138 ← см. A10
│  ├─ отвод p[178] · 7096 ← см. A10
│  ├─ отвод p[174] · 2895 ← см. A10
│  ├─ отвод p[166] · 1153 ← см. A10
│  └─ отвод p[154] · 3981 ← см. B3
├─ отвод p[181] · 13138 ← см. A10
├─ отвод p[178] · 7096 ← см. A10
├─ отвод p[174] · 2895 ← см. A10
├─ отвод p[166] · 1153 ← см. A10
└─ отвод p[154] · 3981 ← см. B3
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-2",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,234,4,15,22}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(2,0,63,41,"RTM RT MID SEC"), Graph, DecayTime, {
        {12, HalfGain, {}, 1},
        {16, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {231, HalfGain, {}, 1},
        {235, FullGain, {}, -1},
    }},
    {dial(6,0,255,126,"SHP SHAPE"), Graph, HallShape480, {}},
    {dial(5,0,255,190,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,30,"SIZ SIZE METERS"), Graph, HallSize480, {}},
    {dial(19,0,63,20,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,12,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {89,40962,0}, {95,40962,0}, {160,41600,0}, {166,40961,0}, {168,44238,0}, {172,50792,0}, {174,42703,0}, {176,56074,0}, {178,46904,0}, {181,52946,0}
    }},
    {dial(3,0,9,5,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,27,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,99,"DIF DIFFUSION"), Graph, Network480, {
        {128, DiffuserGain, {}, -160},
        {138, DiffuserGain, {}, 160},
        {142, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 192},
        {153, DiffuserGain, {}, -96},
        {157, DiffuserGain, {}, -80},
        {159, DiffuserGain, {}, 192},
        {165, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,7,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,14,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,15,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {96, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,17,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {52, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,17,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {56, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,16,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {104, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,16,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {100, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,8,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {99, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,11,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {93, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,32,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {49, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,28,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {55, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,56,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {103, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,51,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {97, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-2",24,fields,nullptr,0,0,0,860};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={41,2026,19,0,0,145,18,10,2,11,false,122,16,11,2};

static constexpr Preset description{
    {"480-2","1.2 LARGE+STAGE",480,48000,2,237,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_hall, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
