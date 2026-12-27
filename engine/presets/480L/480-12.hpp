#pragma once
// 480L · 480-12 · 2.2 LARGE ROOM
// Один пресет. Общая арифметика в algorithms/480L/room_plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_room_plate(Dsp &,uint32_t,int,int);
namespace p480_12 {

static constexpr Patch dsp{kernel_480L_room_plate, "480L/room_plate", R"DSP(480L · 2.2 LARGE ROOM
48000 Гц · входов 2 · выходов 2 · 233 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Детектор уровня → DECAY OPT и сканирование

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        31   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255       52   SHP SHAPE               Graph · RoomShape480
   5       0 … 255      168   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        14   SIZ SIZE METERS         Graph · RoomSize480
  19       0 … 63        37   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        25   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        65   DIF DIFFUSION           Graph · Network480
  23       0 … 19         7   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26         0   [PDE ECHO LEVEL 1 L>L   Graph · PreEchoLevel480
  10       0 … 26         0   PDE ECHO LEVEL 2 R>R    Graph · PreEchoLevel480
   7       0 … 255        0   [PDL ECHO DELAY 1 MS    Graph · PreEchoDelay480
   9       0 … 255        0   PDL ECHO DELAY 2 MS     Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Комнаты и пластины с общим графом. Регуляторы SIZE и RT MID задают длительность спада в модели DCO.
Память · записей A = 15, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[104] · 1 ← A6 · p[119] · сумма
      ├─ отвод p[84] · 2187 ← A1 · p[0]
      │  └─ кадр −1 ← Z0 · сумма
      │     ├─ отвод p[218] · 1407 ← A15 · p[225] · сумма
      │     │  ├─ отвод p[218] · 1407 ← ↩ A15
      │     │  └─ отвод p[212] · 3070 ← см. A4
      │     └─ отвод p[212] · 3070 ← A4 · p[96] · сумма
      │        ├─ отвод p[43] · 1126 ← см. A3
      │        └─ отвод p[27] · 3561 ← см. A14
      ├─ отвод p[79] · 864 ← см. A1
      ├─ отвод p[75] · 302 ← см. A15
      ├─ отвод p[71] · 1916 ← см. A4
      ├─ отвод p[67] · 1076 ← A3 · p[50] · сумма
      │  ├─ отвод p[43] · 1126 ← ↩ A3
      │  └─ отвод p[27] · 3561 ← A14 · p[215] · сумма
      │     ├─ отвод p[198] · 637 ← A13 · p[207] · сумма
      │     │  ├─ отвод p[198] · 637 ← ↩ A13
      │     │  ├─ отвод p[194] · 1 ← см. A12
      │     │  ├─ отвод p[182] · 6370 ← см. A11
      │     │  ├─ отвод p[179] · 3159 ← см. A11
      │     │  ├─ отвод p[175] · 926 ← см. A11
      │     │  ├─ отвод p[167] · 1 ← см. A11
      │     │  └─ отвод p[145] · 2083 ← см. B16
      │     ├─ отвод p[194] · 1 ← A12 · p[200] · сумма
      │     │  ├─ отвод p[194] · 1 ← ↩ A12
      │     │  ├─ отвод p[182] · 6370 ← см. A11
      │     │  ├─ отвод p[179] · 3159 ← см. A11
      │     │  ├─ отвод p[175] · 926 ← см. A11
      │     │  ├─ отвод p[167] · 1 ← см. A11
      │     │  └─ отвод p[145] · 2083 ← см. B16
      │     ├─ отвод p[182] · 6370 ← A11 · p[170] · сумма
      │     │  ├─ отвод p[155] · 34 ← см. A10
      │     │  ├─ отвод p[143] · 366 ← см. A9
      │     │  ├─ отвод p[128] · 222 ← см. A8
      │     │  └─ вход L
      │     ├─ отвод p[179] · 3159 ← см. A11
      │     ├─ отвод p[175] · 926 ← см. A11
      │     ├─ отвод p[167] · 1 ← см. A11
      │     └─ отвод p[145] · 2083 ← B16 · p[227] · сумма
      │        ├─ отвод p[214] · 2114 ← см. B15
      │        └─ отвод p[206] · 3080 ← см. B3
      ├─ отвод p[63] · 3038 ← см. A14
      ├─ отвод p[59] · 1616 ← см. A14
      ├─ отвод p[53] · 125 ← см. A14
      ├─ отвод p[19] · 874 ← см. B16
      ├─ отвод p[15] · 1201 ← B15 · p[220] · сумма
      │  ├─ отвод p[214] · 2114 ← ↩ B15
      │  └─ отвод p[206] · 3080 ← B3 · p[81] · сумма
      │     ├─ отвод p[41] · 1116 ← B2 · p[45] · сумма
      │     │  ├─ отвод p[41] · 1116 ← ↩ B2
      │     │  └─ отвод p[23] · 4222 ← см. B14
      │     └─ отвод p[23] · 4222 ← B14 · p[209] · сумма
      │        ├─ отвод p[192] · 578 ← см. B13
      │        ├─ отвод p[190] · 1 ← см. B12
      │        ├─ отвод p[177] · 8032 ← см. B7
      │        ├─ отвод p[173] · 5225 ← см. B7
      │        ├─ отвод p[169] · 1742 ← см. B7
      │        ├─ отвод p[161] · 341 ← см. B7
      │        └─ отвод p[149] · 2186 ← см. A1
      ├─ отвод p[11] · 2765 ← см. B3
      ├─ отвод p[7] · 993 ← см. B3
      ├─ отвод p[3] · 381 ← см. B2
      ├─ кадр −1 ← Z3
      │  └─ отвод p[232] · 3204 ← см. B14
      ├─ кадр −1 ← Z2
      │  └─ отвод p[224] · 1456 ← см. B14
      └─ отвод p[99] · 1 ← A5 · p[110] · сумма
         ├─ отвод p[84] · 2187 ← см. A1
         ├─ отвод p[79] · 864 ← см. A1
         ├─ отвод p[75] · 302 ← см. A15
         ├─ отвод p[71] · 1916 ← см. A4
         ├─ отвод p[67] · 1076 ← см. A3
         ├─ отвод p[63] · 3038 ← см. A14
         ├─ отвод p[59] · 1616 ← см. A14
         ├─ отвод p[53] · 125 ← см. A14
         ├─ отвод p[19] · 874 ← см. B16
         ├─ отвод p[15] · 1201 ← см. B15
         ├─ отвод p[11] · 2765 ← см. B3
         ├─ отвод p[7] · 993 ← см. B3
         ├─ отвод p[3] · 381 ← см. B2
         ├─ кадр −1 ← см. Z3
         ├─ кадр −1 ← см. Z2
         └─ отвод p[99] · 1 ← ↩ A5
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[112] · 1 ← B5 · p[115] · сумма
      ├─ отвод p[77] · 1600 ← см. B16
      ├─ отвод p[73] · 1 ← см. B16
      ├─ отвод p[69] · 381 ← см. B15
      ├─ отвод p[65] · 1916 ← см. B3
      ├─ отвод p[61] · 143 ← см. B3
      ├─ отвод p[57] · 4084 ← см. B14
      ├─ отвод p[55] · 2223 ← см. B14
      ├─ отвод p[49] · 435 ← см. B14
      ├─ отвод p[25] · 1748 ← см. A1
      ├─ отвод p[21] · 1339 ← см. A15
      ├─ отвод p[17] · 2987 ← см. A4
      ├─ отвод p[13] · 711 ← см. A4
      ├─ отвод p[9] · 321 ← см. A3
      ├─ отвод p[5] · 2332 ← см. A14
      ├─ кадр −1 ← Z1
      │  └─ отвод p[230] · 1022 ← см. A14
      └─ отвод p[94] · 1 ← B4 · p[105] · сумма
         ├─ отвод p[77] · 1600 ← см. B16
         ├─ отвод p[73] · 1 ← см. B16
         ├─ отвод p[69] · 381 ← см. B15
         ├─ отвод p[65] · 1916 ← см. B3
         ├─ отвод p[61] · 143 ← см. B3
         ├─ отвод p[57] · 4084 ← см. B14
         ├─ отвод p[55] · 2223 ← см. B14
         ├─ отвод p[49] · 435 ← см. B14
         ├─ отвод p[25] · 1748 ← см. A1
         ├─ отвод p[21] · 1339 ← см. A15
         ├─ отвод p[17] · 2987 ← см. A4
         ├─ отвод p[13] · 711 ← см. A4
         ├─ отвод p[9] · 321 ← см. A3
         ├─ отвод p[5] · 2332 ← см. A14
         ├─ кадр −1 ← см. Z1
         └─ отвод p[94] · 1 ← ↩ B4
Ветвь A10 · p[162]
├─ отвод p[155] · 34 ← ↩ A10
├─ отвод p[143] · 366 ← A9 · p[152] · сумма
│  ├─ отвод p[143] · 366 ← ↩ A9
│  ├─ отвод p[128] · 222 ← A8 · p[138] · сумма
│  │  ├─ отвод p[128] · 222 ← ↩ A8
│  │  └─ вход L
│  └─ вход L
├─ отвод p[128] · 222 ← см. A8
└─ вход L
Ветвь B13 · p[202]
├─ отвод p[192] · 578 ← ↩ B13
├─ отвод p[190] · 1 ← B12 · p[195] · сумма
│  ├─ отвод p[190] · 1 ← ↩ B12
│  ├─ отвод p[177] · 8032 ← B7 · p[131] · сумма
│  │  ├─ отвод p[118] · 302 ← B6 · p[125] · сумма
│  │  │  ├─ отвод p[118] · 302 ← ↩ B6
│  │  │  └─ отвод p[121] · 1 ← B11 · p[164] · сумма
│  │  │     ├─ отвод p[151] · 49 ← B10 · p[157] · сумма
│  │  │     │  ├─ отвод p[151] · 49 ← ↩ B10
│  │  │     │  ├─ отвод p[137] · 193 ← см. B9
│  │  │     │  └─ вход R
│  │  │     ├─ отвод p[137] · 193 ← B9 · p[146] · сумма
│  │  │     │  ├─ отвод p[137] · 193 ← ↩ B9
│  │  │     │  └─ вход R
│  │  │     └─ вход R
│  │  └─ отвод p[121] · 1 ← см. B11
│  ├─ отвод p[173] · 5225 ← см. B7
│  ├─ отвод p[169] · 1742 ← см. B7
│  ├─ отвод p[161] · 341 ← см. B7
│  └─ отвод p[149] · 2186 ← см. A1
├─ отвод p[177] · 8032 ← см. B7
├─ отвод p[173] · 5225 ← см. B7
├─ отвод p[169] · 1742 ← см. B7
├─ отвод p[161] · 341 ← см. B7
└─ отвод p[149] · 2186 ← см. A1
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-12",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,47,52,222,229}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,63,31,"RTM RT MID SEC"), Graph, DecayTime, {
        {44, HalfGain, {}, 1},
        {48, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {219, HalfGain, {}, 1},
        {223, FullGain, {}, -1},
    }},
    {dial(6,0,255,52,"SHP SHAPE"), Graph, RoomShape480, {}},
    {dial(5,0,255,168,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,14,"SIZ SIZE METERS"), Graph, RoomSize480, {}},
    {dial(19,0,63,37,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {86,40962,0}, {88,40962,0}, {161,41301,0}, {167,40961,0}, {169,42702,0}, {173,46185,0}, {175,41886,0}, {177,48992,0}, {179,44119,0}, {182,47330,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,25,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,65,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(23,0,19,7,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,0,"[PDE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {95, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"PDE ECHO LEVEL 2 R>R"), Graph, Normal, {
        {93, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,0,"[PDL ECHO DELAY 1 MS"), Graph, Normal, {
        {92, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,0,"PDL ECHO DELAY 2 MS"), Graph, Normal, {
        {90, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-12",16,fields,nullptr,0,0,0,995};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={28,2054,8,0,18,31,18,5,3,0,false,127,15,6,3};

static constexpr Preset description{
    {"480-12","2.2 LARGE ROOM",480,48000,2,233,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_room_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
