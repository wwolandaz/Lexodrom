#pragma once
// 480L · 480-29 · 3.9 RICOCHET
// Один пресет. Общая арифметика в algorithms/480L/room_plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_room_plate(Dsp &,uint32_t,int,int);
namespace p480_29 {

static constexpr Patch dsp{kernel_480L_room_plate, "480L/room_plate", R"DSP(480L · 3.9 RICOCHET
48000 Гц · входов 2 · выходов 2 · 233 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Детектор уровня → DECAY OPT и сканирование

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        33   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255        0   SHP SHAPE               Graph · RoomShape480
   5       0 … 255        0   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        27   SIZ SIZE METERS         Graph · RoomSize480
  19       0 … 63        55   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        9   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          2   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63        13   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        47   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        90   DIF DIFFUSION           Graph · Network480
  23       0 … 19        17   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      254   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        14   [PDE ECHO LEVEL 1 L>L   Graph · PreEchoLevel480
  10       0 … 26        15   PDE ECHO LEVEL 2 R>R    Graph · PreEchoLevel480
   7       0 … 255      189   [PDL ECHO DELAY 1 MS    Graph · PreEchoDelay480
   9       0 … 255      161   PDL ECHO DELAY 2 MS     Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Комнаты и пластины с общим графом. Регуляторы SIZE и RT MID задают длительность спада в модели DCO.
Память · записей A = 15, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[104] · 1 ← A6 · p[119] · сумма
      ├─ отвод p[92] · 18146 ← A11 · p[170] · сумма
      │  ├─ отвод p[155] · 59 ← A10 · p[162] · сумма
      │  │  ├─ отвод p[155] · 59 ← ↩ A10
      │  │  ├─ отвод p[143] · 633 ← A9 · p[152] · сумма
      │  │  │  ├─ отвод p[143] · 633 ← ↩ A9
      │  │  │  ├─ отвод p[128] · 385 ← см. A8
      │  │  │  └─ вход L
      │  │  ├─ отвод p[128] · 385 ← A8 · p[138] · сумма
      │  │  │  ├─ отвод p[128] · 385 ← ↩ A8
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[143] · 633 ← см. A9
      │  ├─ отвод p[128] · 385 ← см. A8
      │  └─ вход L
      ├─ отвод p[88] · 866 ← см. A11
      ├─ отвод p[84] · 3794 ← A1 · p[0]
      │  └─ кадр −1 ← Z0 · сумма
      │     ├─ отвод p[218] · 2440 ← A15 · p[225] · сумма
      │     │  ├─ отвод p[218] · 2440 ← ↩ A15
      │     │  └─ отвод p[212] · 5325 ← см. A4
      │     └─ отвод p[212] · 5325 ← A4 · p[96] · сумма
      │        ├─ отвод p[43] · 1952 ← см. A3
      │        ├─ отвод p[31] · 1 ← см. A2
      │        └─ отвод p[27] · 6175 ← см. A14
      ├─ отвод p[79] · 1499 ← см. A1
      ├─ отвод p[75] · 523 ← см. A15
      ├─ отвод p[71] · 3323 ← см. A4
      ├─ отвод p[67] · 1867 ← A3 · p[50] · сумма
      │  ├─ отвод p[43] · 1952 ← ↩ A3
      │  ├─ отвод p[31] · 1 ← A2 · p[38] · сумма
      │  │  ├─ отвод p[31] · 1 ← ↩ A2
      │  │  └─ отвод p[27] · 6175 ← A14 · p[215] · сумма
      │  │     ├─ отвод p[198] · 1104 ← см. A13
      │  │     ├─ отвод p[194] · 1 ← см. A12
      │  │     ├─ отвод p[167] · 865 ← см. A11
      │  │     └─ отвод p[145] · 3613 ← см. B16
      │  └─ отвод p[27] · 6175 ← см. A14
      ├─ отвод p[63] · 5267 ← см. A14
      ├─ отвод p[59] · 2801 ← см. A14
      ├─ отвод p[53] · 216 ← см. A14
      ├─ отвод p[19] · 1516 ← B16 · p[227] · сумма
      │  ├─ отвод p[214] · 3665 ← B15 · p[220] · сумма
      │  │  ├─ отвод p[214] · 3665 ← ↩ B15
      │  │  └─ отвод p[206] · 5342 ← B3 · p[81] · сумма
      │  │     ├─ отвод p[41] · 1935 ← см. B2
      │  │     ├─ отвод p[29] · 1 ← см. B1
      │  │     └─ отвод p[23] · 7322 ← см. B14
      │  └─ отвод p[206] · 5342 ← см. B3
      ├─ отвод p[15] · 2081 ← см. B15
      ├─ отвод p[11] · 4795 ← см. B3
      ├─ отвод p[7] · 1721 ← см. B3
      ├─ отвод p[3] · 659 ← B2 · p[45] · сумма
      │  ├─ отвод p[41] · 1935 ← ↩ B2
      │  ├─ отвод p[29] · 1 ← B1 · p[35] · сумма
      │  │  ├─ отвод p[29] · 1 ← ↩ B1
      │  │  └─ отвод p[23] · 7322 ← B14 · p[209] · сумма
      │  │     ├─ отвод p[192] · 1002 ← см. B13
      │  │     ├─ отвод p[190] · 1 ← см. B12
      │  │     ├─ отвод p[161] · 951 ← см. B7
      │  │     └─ отвод p[149] · 3793 ← см. A1
      │  └─ отвод p[23] · 7322 ← см. B14
      ├─ кадр −1 ← Z3
      │  └─ отвод p[232] · 5557 ← см. B14
      ├─ кадр −1 ← Z2
      │  └─ отвод p[224] · 2526 ← см. B14
      ├─ отвод p[99] · 1 ← A5 · p[110] · сумма
      │  ├─ отвод p[92] · 18146 ← см. A11
      │  ├─ отвод p[88] · 866 ← см. A11
      │  ├─ отвод p[84] · 3794 ← см. A1
      │  ├─ отвод p[79] · 1499 ← см. A1
      │  ├─ отвод p[75] · 523 ← см. A15
      │  ├─ отвод p[71] · 3323 ← см. A4
      │  ├─ отвод p[67] · 1867 ← см. A3
      │  ├─ отвод p[63] · 5267 ← см. A14
      │  ├─ отвод p[59] · 2801 ← см. A14
      │  ├─ отвод p[53] · 216 ← см. A14
      │  ├─ отвод p[19] · 1516 ← см. B16
      │  ├─ отвод p[15] · 2081 ← см. B15
      │  ├─ отвод p[11] · 4795 ← см. B3
      │  ├─ отвод p[7] · 1721 ← см. B3
      │  ├─ отвод p[3] · 659 ← см. B2
      │  ├─ кадр −1 ← см. Z3
      │  ├─ кадр −1 ← см. Z2
      │  └─ отвод p[99] · 1 ← ↩ A5
      └─ отвод p[108] · 1 ← A7 · p[134]
         └─ вход L
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[112] · 1 ← B5 · p[115] · сумма
      ├─ отвод p[90] · 15458 ← B7 · p[131] · сумма
      │  ├─ отвод p[118] · 524 ← B6 · p[125] · сумма
      │  │  ├─ отвод p[118] · 524 ← ↩ B6
      │  │  └─ отвод p[121] · 1 ← B11 · p[164] · сумма
      │  │     ├─ отвод p[151] · 85 ← см. B10
      │  │     ├─ отвод p[137] · 334 ← см. B9
      │  │     └─ вход R
      │  └─ отвод p[121] · 1 ← см. B11
      ├─ отвод p[86] · 866 ← см. B7
      ├─ отвод p[77] · 2775 ← см. B16
      ├─ отвод p[73] · 1 ← см. B16
      ├─ отвод p[69] · 660 ← см. B15
      ├─ отвод p[65] · 3322 ← см. B3
      ├─ отвод p[61] · 248 ← см. B3
      ├─ отвод p[57] · 7082 ← см. B14
      ├─ отвод p[55] · 3854 ← см. B14
      ├─ отвод p[49] · 754 ← см. B14
      ├─ отвод p[25] · 3032 ← см. A1
      ├─ отвод p[21] · 2322 ← см. A15
      ├─ отвод p[17] · 5181 ← см. A4
      ├─ отвод p[13] · 1233 ← см. A4
      ├─ отвод p[9] · 557 ← см. A3
      ├─ отвод p[5] · 4043 ← см. A14
      ├─ кадр −1 ← Z1
      │  └─ отвод p[230] · 1773 ← см. A14
      ├─ отвод p[94] · 1 ← B4 · p[105] · сумма
      │  ├─ отвод p[90] · 15458 ← см. B7
      │  ├─ отвод p[86] · 866 ← см. B7
      │  ├─ отвод p[77] · 2775 ← см. B16
      │  ├─ отвод p[73] · 1 ← см. B16
      │  ├─ отвод p[69] · 660 ← см. B15
      │  ├─ отвод p[65] · 3322 ← см. B3
      │  ├─ отвод p[61] · 248 ← см. B3
      │  ├─ отвод p[57] · 7082 ← см. B14
      │  ├─ отвод p[55] · 3854 ← см. B14
      │  ├─ отвод p[49] · 754 ← см. B14
      │  ├─ отвод p[25] · 3032 ← см. A1
      │  ├─ отвод p[21] · 2322 ← см. A15
      │  ├─ отвод p[17] · 5181 ← см. A4
      │  ├─ отвод p[13] · 1233 ← см. A4
      │  ├─ отвод p[9] · 557 ← см. A3
      │  ├─ отвод p[5] · 4043 ← см. A14
      │  ├─ кадр −1 ← см. Z1
      │  └─ отвод p[94] · 1 ← ↩ B4
      └─ отвод p[103] · 1 ← B8 · p[140]
         └─ вход R
Ветвь A13 · p[207]
├─ отвод p[198] · 1104 ← ↩ A13
├─ отвод p[194] · 1 ← A12 · p[200] · сумма
│  ├─ отвод p[194] · 1 ← ↩ A12
│  ├─ отвод p[167] · 865 ← см. A11
│  └─ отвод p[145] · 3613 ← см. B16
├─ отвод p[167] · 865 ← см. A11
└─ отвод p[145] · 3613 ← см. B16
Ветвь B13 · p[202]
├─ отвод p[192] · 1002 ← ↩ B13
├─ отвод p[190] · 1 ← B12 · p[195] · сумма
│  ├─ отвод p[190] · 1 ← ↩ B12
│  ├─ отвод p[161] · 951 ← см. B7
│  └─ отвод p[149] · 3793 ← см. A1
├─ отвод p[161] · 951 ← см. B7
└─ отвод p[149] · 3793 ← см. A1
Ветвь B10 · p[157]
├─ отвод p[151] · 85 ← ↩ B10
├─ отвод p[137] · 334 ← B9 · p[146] · сумма
│  ├─ отвод p[137] · 334 ← ↩ B9
│  └─ вход R
└─ вход R
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-29",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,47,52,222,229}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(2,0,63,33,"RTM RT MID SEC"), Graph, DecayTime, {
        {44, HalfGain, {}, 1},
        {48, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {219, HalfGain, {}, 1},
        {223, FullGain, {}, -1},
    }},
    {dial(6,0,255,0,"SHP SHAPE"), Graph, RoomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,27,"SIZ SIZE METERS"), Graph, RoomSize480, {}},
    {dial(19,0,63,55,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,9,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {86,40962,0}, {88,40962,0}, {161,41047,0}, {167,40961,0}, {169,41404,0}, {173,42290,0}, {175,41196,0}, {177,43005,0}, {179,41764,0}, {182,42582,0}
    }},
    {dial(3,0,9,2,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,13,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,47,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,90,"DIF DIFFUSION"), Graph, Network480, {
        {122, DiffuserGain, {}, -160},
        {129, DiffuserGain, {}, 160},
        {133, DiffuserGain, {}, -96},
        {142, DiffuserGain, {}, 192},
        {144, DiffuserGain, {}, -96},
        {148, DiffuserGain, {}, -80},
        {150, DiffuserGain, {}, 192},
        {154, DiffuserGain, {}, 160},
        {156, DiffuserGain, {}, -100},
        {159, DiffuserGain, {}, -100},
        {160, DiffuserGain, {}, 200},
        {166, DiffuserGain, {}, 200},
    }},
    {dial(23,0,19,17,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,254,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,14,"[PDE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {95, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,15,"PDE ECHO LEVEL 2 R>R"), Graph, Normal, {
        {93, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,189,"[PDL ECHO DELAY 1 MS"), Graph, Normal, {
        {92, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,161,"PDL ECHO DELAY 2 MS"), Graph, Normal, {
        {90, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-29",16,fields,nullptr,0,0,0,995};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={6,2432,22,0,14,131,3,4,3,0,false,132,9,5,3};

static constexpr Preset description{
    {"480-29","3.9 RICOCHET",480,48000,2,233,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_room_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
