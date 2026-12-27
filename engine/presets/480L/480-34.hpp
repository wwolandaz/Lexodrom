#pragma once
// 480L · 480-34 · 4.4 THIN PLATE
// Один пресет. Общая арифметика в algorithms/480L/room_plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_room_plate(Dsp &,uint32_t,int,int);
namespace p480_34 {

static constexpr Patch dsp{kernel_480L_room_plate, "480L/room_plate", R"DSP(480L · 4.4 THIN PLATE
48000 Гц · входов 2 · выходов 2 · 233 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Детектор уровня → DECAY OPT и сканирование

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        50   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255        0   SHP SHAPE               Graph · RoomShape480
   5       0 … 255        0   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        10   SIZ SIZE METERS         Graph · RoomSize480
  19       0 … 63        63   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          2   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        56   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        85   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      254   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        19   [PDE ECHO LEVEL 1 L>L   Graph · PreEchoLevel480
  10       0 … 26        19   PDE ECHO LEVEL 2 R>R    Graph · PreEchoLevel480
   7       0 … 255        7   [PDL ECHO DELAY 1 MS    Graph · PreEchoDelay480
   9       0 … 255        9   PDL ECHO DELAY 2 MS     Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Комнаты и пластины с общим графом. Регуляторы SIZE и RT MID задают длительность спада в модели DCO.
Память · записей A = 15, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[104] · 1 ← A6 · p[119] · сумма
      ├─ отвод p[92] · 674 ← A11 · p[170] · сумма
      │  ├─ отвод p[155] · 26 ← A10 · p[162] · сумма
      │  │  ├─ отвод p[155] · 26 ← ↩ A10
      │  │  ├─ отвод p[143] · 282 ← A9 · p[152] · сумма
      │  │  │  ├─ отвод p[143] · 282 ← ↩ A9
      │  │  │  ├─ отвод p[128] · 171 ← см. A8
      │  │  │  └─ вход L
      │  │  ├─ отвод p[128] · 171 ← A8 · p[138] · сумма
      │  │  │  ├─ отвод p[128] · 171 ← ↩ A8
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[143] · 282 ← см. A9
      │  ├─ отвод p[128] · 171 ← см. A8
      │  └─ вход L
      ├─ отвод p[88] · 2 ← см. A11
      ├─ отвод p[84] · 1689 ← A1 · p[0]
      │  └─ кадр −1 ← Z0 · сумма
      │     ├─ отвод p[218] · 1086 ← A15 · p[225] · сумма
      │     │  ├─ отвод p[218] · 1086 ← ↩ A15
      │     │  └─ отвод p[212] · 2371 ← см. A4
      │     └─ отвод p[212] · 2371 ← A4 · p[96] · сумма
      │        ├─ отвод p[43] · 869 ← см. A3
      │        ├─ отвод p[31] · 1 ← см. A2
      │        └─ отвод p[27] · 2750 ← см. A14
      ├─ отвод p[79] · 667 ← см. A1
      ├─ отвод p[75] · 233 ← см. A15
      ├─ отвод p[71] · 1480 ← см. A4
      ├─ отвод p[67] · 831 ← A3 · p[50] · сумма
      │  ├─ отвод p[43] · 869 ← ↩ A3
      │  ├─ отвод p[31] · 1 ← A2 · p[38] · сумма
      │  │  ├─ отвод p[31] · 1 ← ↩ A2
      │  │  └─ отвод p[27] · 2750 ← A14 · p[215] · сумма
      │  │     ├─ отвод p[198] · 492 ← см. A13
      │  │     ├─ отвод p[194] · 1 ← см. A12
      │  │     ├─ отвод p[167] · 1 ← см. A11
      │  │     └─ отвод p[145] · 1608 ← см. B16
      │  └─ отвод p[27] · 2750 ← см. A14
      ├─ отвод p[63] · 2346 ← см. A14
      ├─ отвод p[59] · 1248 ← см. A14
      ├─ отвод p[53] · 97 ← см. A14
      ├─ отвод p[19] · 675 ← B16 · p[227] · сумма
      │  ├─ отвод p[214] · 1632 ← B15 · p[220] · сумма
      │  │  ├─ отвод p[214] · 1632 ← ↩ B15
      │  │  └─ отвод p[206] · 2378 ← B3 · p[81] · сумма
      │  │     ├─ отвод p[41] · 862 ← см. B2
      │  │     ├─ отвод p[29] · 1 ← см. B1
      │  │     └─ отвод p[23] · 3261 ← см. B14
      │  └─ отвод p[206] · 2378 ← см. B3
      ├─ отвод p[15] · 927 ← см. B15
      ├─ отвод p[11] · 2135 ← см. B3
      ├─ отвод p[7] · 766 ← см. B3
      ├─ отвод p[3] · 294 ← B2 · p[45] · сумма
      │  ├─ отвод p[41] · 862 ← ↩ B2
      │  ├─ отвод p[29] · 1 ← B1 · p[35] · сумма
      │  │  ├─ отвод p[29] · 1 ← ↩ B1
      │  │  └─ отвод p[23] · 3261 ← B14 · p[209] · сумма
      │  │     ├─ отвод p[192] · 446 ← см. B13
      │  │     ├─ отвод p[190] · 1 ← см. B12
      │  │     ├─ отвод p[161] · 87 ← см. B7
      │  │     └─ отвод p[149] · 1688 ← см. A1
      │  └─ отвод p[23] · 3261 ← см. B14
      ├─ кадр −1 ← Z3
      │  └─ отвод p[232] · 2475 ← см. B14
      ├─ кадр −1 ← Z2
      │  └─ отвод p[224] · 1125 ← см. B14
      ├─ отвод p[99] · 1 ← A5 · p[110] · сумма
      │  ├─ отвод p[92] · 674 ← см. A11
      │  ├─ отвод p[88] · 2 ← см. A11
      │  ├─ отвод p[84] · 1689 ← см. A1
      │  ├─ отвод p[79] · 667 ← см. A1
      │  ├─ отвод p[75] · 233 ← см. A15
      │  ├─ отвод p[71] · 1480 ← см. A4
      │  ├─ отвод p[67] · 831 ← см. A3
      │  ├─ отвод p[63] · 2346 ← см. A14
      │  ├─ отвод p[59] · 1248 ← см. A14
      │  ├─ отвод p[53] · 97 ← см. A14
      │  ├─ отвод p[19] · 675 ← см. B16
      │  ├─ отвод p[15] · 927 ← см. B15
      │  ├─ отвод p[11] · 2135 ← см. B3
      │  ├─ отвод p[7] · 766 ← см. B3
      │  ├─ отвод p[3] · 294 ← см. B2
      │  ├─ кадр −1 ← см. Z3
      │  ├─ кадр −1 ← см. Z2
      │  └─ отвод p[99] · 1 ← ↩ A5
      └─ отвод p[108] · 1 ← A7 · p[134]
         └─ вход L
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[112] · 1 ← B5 · p[115] · сумма
      ├─ отвод p[90] · 866 ← B7 · p[131] · сумма
      │  ├─ отвод p[118] · 234 ← B6 · p[125] · сумма
      │  │  ├─ отвод p[118] · 234 ← ↩ B6
      │  │  └─ отвод p[121] · 1 ← B11 · p[164] · сумма
      │  │     ├─ отвод p[151] · 38 ← см. B10
      │  │     ├─ отвод p[137] · 148 ← см. B9
      │  │     └─ вход R
      │  └─ отвод p[121] · 1 ← см. B11
      ├─ отвод p[86] · 2 ← см. B7
      ├─ отвод p[77] · 1236 ← см. B16
      ├─ отвод p[73] · 1 ← см. B16
      ├─ отвод p[69] · 294 ← см. B15
      ├─ отвод p[65] · 1479 ← см. B3
      ├─ отвод p[61] · 110 ← см. B3
      ├─ отвод p[57] · 3154 ← см. B14
      ├─ отвод p[55] · 1717 ← см. B14
      ├─ отвод p[49] · 337 ← см. B14
      ├─ отвод p[25] · 1350 ← см. A1
      ├─ отвод p[21] · 1034 ← см. A15
      ├─ отвод p[17] · 2307 ← см. A4
      ├─ отвод p[13] · 549 ← см. A4
      ├─ отвод p[9] · 248 ← см. A3
      ├─ отвод p[5] · 1801 ← см. A14
      ├─ кадр −1 ← Z1
      │  └─ отвод p[230] · 789 ← см. A14
      ├─ отвод p[94] · 1 ← B4 · p[105] · сумма
      │  ├─ отвод p[90] · 866 ← см. B7
      │  ├─ отвод p[86] · 2 ← см. B7
      │  ├─ отвод p[77] · 1236 ← см. B16
      │  ├─ отвод p[73] · 1 ← см. B16
      │  ├─ отвод p[69] · 294 ← см. B15
      │  ├─ отвод p[65] · 1479 ← см. B3
      │  ├─ отвод p[61] · 110 ← см. B3
      │  ├─ отвод p[57] · 3154 ← см. B14
      │  ├─ отвод p[55] · 1717 ← см. B14
      │  ├─ отвод p[49] · 337 ← см. B14
      │  ├─ отвод p[25] · 1350 ← см. A1
      │  ├─ отвод p[21] · 1034 ← см. A15
      │  ├─ отвод p[17] · 2307 ← см. A4
      │  ├─ отвод p[13] · 549 ← см. A4
      │  ├─ отвод p[9] · 248 ← см. A3
      │  ├─ отвод p[5] · 1801 ← см. A14
      │  ├─ кадр −1 ← см. Z1
      │  └─ отвод p[94] · 1 ← ↩ B4
      └─ отвод p[103] · 1 ← B8 · p[140]
         └─ вход R
Ветвь A13 · p[207]
├─ отвод p[198] · 492 ← ↩ A13
├─ отвод p[194] · 1 ← A12 · p[200] · сумма
│  ├─ отвод p[194] · 1 ← ↩ A12
│  ├─ отвод p[167] · 1 ← см. A11
│  └─ отвод p[145] · 1608 ← см. B16
├─ отвод p[167] · 1 ← см. A11
└─ отвод p[145] · 1608 ← см. B16
Ветвь B13 · p[202]
├─ отвод p[192] · 446 ← ↩ B13
├─ отвод p[190] · 1 ← B12 · p[195] · сумма
│  ├─ отвод p[190] · 1 ← ↩ B12
│  ├─ отвод p[161] · 87 ← см. B7
│  └─ отвод p[149] · 1688 ← см. A1
├─ отвод p[161] · 87 ← см. B7
└─ отвод p[149] · 1688 ← см. A1
Ветвь B10 · p[157]
├─ отвод p[151] · 38 ← ↩ B10
├─ отвод p[137] · 148 ← B9 · p[146] · сумма
│  ├─ отвод p[137] · 148 ← ↩ B9
│  └─ вход R
└─ вход R
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-34",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,47,52,222,229}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(2,0,63,50,"RTM RT MID SEC"), Graph, DecayTime, {
        {44, HalfGain, {}, 1},
        {48, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {219, HalfGain, {}, 1},
        {223, FullGain, {}, -1},
    }},
    {dial(6,0,255,0,"SHP SHAPE"), Graph, RoomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,10,"SIZ SIZE METERS"), Graph, RoomSize480, {}},
    {dial(19,0,63,63,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {86,40962,0}, {88,40962,0}, {161,41047,0}, {167,40961,0}, {169,41404,0}, {173,42290,0}, {175,41196,0}, {177,43005,0}, {179,41764,0}, {182,42582,0}
    }},
    {dial(3,0,9,2,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,56,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,85,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(23,0,19,0,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,254,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,19,"[PDE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {95, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,19,"PDE ECHO LEVEL 2 R>R"), Graph, Normal, {
        {93, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,7,"[PDL ECHO DELAY 1 MS"), Graph, Normal, {
        {92, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,9,"PDL ECHO DELAY 2 MS"), Graph, Normal, {
        {90, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-34",16,fields,nullptr,0,0,0,995};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={9,2260,11,3,19,126,8,2,3,0,false};

static constexpr Preset description{
    {"480-34","4.4 THIN PLATE",480,48000,2,233,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_room_plate, {}, {
    {124, 3},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
