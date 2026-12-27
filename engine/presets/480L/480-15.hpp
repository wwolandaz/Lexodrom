#pragma once
// 480L · 480-15 · 2.5 VERY SMALL
// Один пресет. Общая арифметика в algorithms/480L/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_hall(Dsp &,uint32_t,int,int);
namespace p480_15 {

static constexpr Patch dsp{kernel_480L_hall, "480L/hall", R"DSP(480L · 2.5 VERY SMALL
48000 Гц · входов 2 · выходов 2 · 237 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Детектор уровня → DECAY OPT и сканирование

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        29   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255        8   SHP SHAPE               Graph · HallShape480
   5       0 … 255        0   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31         0   SIZ SIZE METERS         Graph · HallSize480
  19       0 … 63        39   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        25   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        55   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26         0   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26         0   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26         0   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26         0   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26         0   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255        0   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255        0   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255        0   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255        0   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255        0   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Зал со стереофонической обратной связью. В пресетах с DCO детектор пиков управляет шестью коэффициентами.
Память · записей A = 14, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z3
   └─ отвод p[110] · 1 ← A6 · p[125] · сумма
      ├─ отвод p[95] · 2 ← A10 · p[169] · сумма
      │  ├─ отвод p[152] · 74 ← A9 · p[161] · сумма
      │  │  ├─ отвод p[152] · 74 ← ↩ A9
      │  │  ├─ отвод p[137] · 45 ← A8 · p[147] · сумма
      │  │  │  ├─ отвод p[137] · 45 ← ↩ A8
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[137] · 45 ← см. A8
      │  └─ вход L
      ├─ отвод p[91] · 443 ← A4 · p[26] · сумма
      │  ├─ отвод p[11] · 285 ← A3 · p[18] · сумма
      │  │  ├─ отвод p[11] · 285 ← ↩ A3
      │  │  └─ отвод p[5] · 622 ← A2 · p[8] · сумма
      │  │     ├─ кадр −1 ← см. Z0
      │  │     └─ кадр −1 ← см. Z5
      │  └─ отвод p[5] · 622 ← см. A2
      ├─ отвод p[45] · 177 ← B3 · p[20] · сумма
      │  ├─ отвод p[7] · 428 ← B2 · p[13] · сумма
      │  │  ├─ отвод p[7] · 428 ← ↩ B2
      │  │  └─ кадр −1 ← Z2
      │  │     └─ отвод p[236] · 623 ← см. B1
      │  └─ кадр −1 ← см. Z2
      ├─ отвод p[41] · 243 ← см. B2
      ├─ отвод p[37] · 558 ← B1 · p[2]
      │  └─ кадр −1 ← Z1 · сумма
      │     ├─ отвод p[228] · 226 ← B16 · p[232] · сумма
      │     │  ├─ отвод p[228] · 226 ← ↩ B16
      │     │  └─ отвод p[206] · 855 ← см. B14
      │     └─ отвод p[206] · 855 ← B14 · p[209] · сумма
      │        ├─ отвод p[192] · 117 ← см. B13
      │        ├─ отвод p[190] · 1 ← см. B12
      │        ├─ отвод p[160] · 87 ← см. B8
      │        └─ отвод p[158] · 442 ← см. A4
      ├─ отвод p[33] · 201 ← см. B1
      ├─ отвод p[29] · 78 ← см. B16
      ├─ отвод p[25] · 650 ← см. B14
      ├─ отвод p[17] · 296 ← см. B14
      ├─ отвод p[82] · 175 ← см. A4
      ├─ отвод p[79] · 61 ← см. A3
      ├─ отвод p[75] · 388 ← см. A2
      ├─ отвод p[71] · 218 ← A1 · p[0]
      │  └─ кадр −1 ← Z0 · сумма
      │     ├─ отвод p[230] · 227 ← ↩ A1
      │     └─ отвод p[212] · 721 ← A13 · p[215] · сумма
      │        ├─ отвод p[198] · 129 ← см. A12
      │        ├─ отвод p[194] · 1 ← см. A11
      │        ├─ отвод p[166] · 1 ← см. A10
      │        └─ отвод p[154] · 421 ← см. B3
      ├─ отвод p[67] · 616 ← см. A13
      ├─ отвод p[63] · 328 ← см. A13
      ├─ отвод p[57] · 26 ← см. A13
      └─ отвод p[105] · 1 ← A5 · p[116] · сумма
         ├─ отвод p[95] · 2 ← см. A10
         ├─ отвод p[91] · 443 ← см. A4
         ├─ отвод p[45] · 177 ← см. B3
         ├─ отвод p[41] · 243 ← см. B2
         ├─ отвод p[37] · 558 ← см. B1
         ├─ отвод p[33] · 201 ← см. B1
         ├─ отвод p[29] · 78 ← см. B16
         ├─ отвод p[25] · 650 ← см. B14
         ├─ отвод p[17] · 296 ← см. B14
         ├─ отвод p[82] · 175 ← см. A4
         ├─ отвод p[79] · 61 ← см. A3
         ├─ отвод p[75] · 388 ← см. A2
         ├─ отвод p[71] · 218 ← см. A1
         ├─ отвод p[67] · 616 ← см. A13
         ├─ отвод p[63] · 328 ← см. A13
         ├─ отвод p[57] · 26 ← см. A13
         └─ отвод p[105] · 1 ← ↩ A5
Выход R
└─ кадр −1 ← Z4
   └─ отвод p[118] · 1 ← B5 · p[121] · сумма
      ├─ отвод p[89] · 2 ← B8 · p[140] · сумма
      │  ├─ отвод p[124] · 62 ← B7 · p[134] · сумма
      │  │  ├─ отвод p[124] · 62 ← ↩ B7
      │  │  └─ отвод p[127] · 1 ← B11 · p[163] · сумма
      │  │     ├─ отвод p[146] · 39 ← см. B10
      │  │     └─ вход R
      │  └─ отвод p[127] · 1 ← см. B11
      ├─ отвод p[86] · 324 ← см. B3
      ├─ отвод p[51] · 354 ← см. A4
      ├─ отвод p[47] · 271 ← см. A3
      ├─ отвод p[43] · 605 ← см. A2
      ├─ отвод p[39] · 144 ← см. A2
      ├─ отвод p[35] · 65 ← см. A1
      ├─ отвод p[31] · 473 ← см. A13
      ├─ отвод p[23] · 208 ← см. A13
      ├─ отвод p[77] · 0 ← см. B3
      ├─ отвод p[73] · 77 ← см. B2
      ├─ отвод p[69] · 388 ← см. B1
      ├─ отвод p[65] · 29 ← см. B1
      ├─ отвод p[61] · 828 ← см. B14
      ├─ отвод p[59] · 451 ← см. B14
      ├─ отвод p[53] · 89 ← см. B14
      └─ отвод p[101] · 1 ← B4 · p[111] · сумма
         ├─ отвод p[89] · 2 ← см. B8
         ├─ отвод p[86] · 324 ← см. B3
         ├─ отвод p[51] · 354 ← см. A4
         ├─ отвод p[47] · 271 ← см. A3
         ├─ отвод p[43] · 605 ← см. A2
         ├─ отвод p[39] · 144 ← см. A2
         ├─ отвод p[35] · 65 ← см. A1
         ├─ отвод p[31] · 473 ← см. A13
         ├─ отвод p[23] · 208 ← см. A13
         ├─ отвод p[77] · 0 ← см. B3
         ├─ отвод p[73] · 77 ← см. B2
         ├─ отвод p[69] · 388 ← см. B1
         ├─ отвод p[65] · 29 ← см. B1
         ├─ отвод p[61] · 828 ← см. B14
         ├─ отвод p[59] · 451 ← см. B14
         ├─ отвод p[53] · 89 ← см. B14
         └─ отвод p[101] · 1 ← ↩ B4
Ветвь Z5
└─ отвод p[230] · 227 ← см. A1
Ветвь B13 · p[202]
├─ отвод p[192] · 117 ← ↩ B13
├─ отвод p[190] · 1 ← B12 · p[195] · сумма
│  ├─ отвод p[190] · 1 ← ↩ B12
│  ├─ отвод p[160] · 87 ← см. B8
│  └─ отвод p[158] · 442 ← см. A4
├─ отвод p[160] · 87 ← см. B8
└─ отвод p[158] · 442 ← см. A4
Ветвь A12 · p[207]
├─ отвод p[198] · 129 ← ↩ A12
├─ отвод p[194] · 1 ← A11 · p[200] · сумма
│  ├─ отвод p[194] · 1 ← ↩ A11
│  ├─ отвод p[166] · 1 ← см. A10
│  └─ отвод p[154] · 421 ← см. B3
├─ отвод p[166] · 1 ← см. A10
└─ отвод p[154] · 421 ← см. B3
Ветвь B10 · p[155]
├─ отвод p[146] · 39 ← ↩ B10
└─ вход R
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-15",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,234,4,15,22}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,63,29,"RTM RT MID SEC"), Graph, DecayTime, {
        {4, FullGain, {}, -1},
        {12, HalfGain, {}, 1},
        {15, HalfGain, {}, 1},
        {16, FullGain, {}, -1},
        {22, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {204, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {211, FullGain, {}, -1},
        {231, HalfGain, {}, 1},
        {234, HalfGain, {}, 1},
        {235, FullGain, {}, -1},
    }},
    {dial(6,0,255,8,"SHP SHAPE"), Graph, HallShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,0,"SIZ SIZE METERS"), Graph, HallSize480, {}},
    {dial(19,0,63,39,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {89,40962,0}, {95,40962,0}, {160,41047,0}, {166,40961,0}, {168,41404,0}, {172,42290,0}, {174,41196,0}, {176,43005,0}, {178,41764,0}, {181,42582,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,25,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,55,"DIF DIFFUSION"), Graph, Network480, {
        {128, DiffuserGain, {}, -160},
        {138, DiffuserGain, {}, 160},
        {142, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 192},
        {153, DiffuserGain, {}, -96},
        {157, DiffuserGain, {}, -80},
        {159, DiffuserGain, {}, 192},
        {165, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,0,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,0,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {96, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {52, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,0,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {56, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,0,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {104, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {100, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,0,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {99, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,0,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {93, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,0,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {49, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,0,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {55, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,0,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {103, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {97, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-15",24,fields,nullptr,0,0,0,860};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-15","2.5 VERY SMALL",480,48000,2,237,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_hall, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
