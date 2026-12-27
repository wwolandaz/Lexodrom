#pragma once
// 300L · 300-115 · 12.6 DM:TWO HALLS
// Один пресет. Общая арифметика в algorithms/300L/studio1_6_6.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_6_6(Dsp &,uint32_t,int,int);
namespace p300_115 {

static constexpr Patch dsp{kernel_300L_studio1_6_6, "300L/studio1_6_6", R"DSP(300L · 12.6 DM:TWO HALLS
48000 Гц · входов 2 · выходов 2 · 358 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ Пошаговое изменение отводов
Развёрток · 2.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 63        50   RTM MID RT              Graph · StudioRT
   2       0 … 9          5   BAS BASS RT             Graph · PairBass
   1       0 … 62         7   XOV BASS XOVER          Graph
   0       0 … 111       72   SIZ SIZE                Graph · PairSize
   3       0 … 15         2   TDC TREBLE DECAY        Graph
   4       0 … 500       15   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        96   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        60   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255      125   SHP SHAPE               Graph
   7       0 … 255      109   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  52       0 … 127        0   BAL Input balance       Graph · DualInput
  58       0 … 25        25   LVL Input level         Graph · DualInput
  56       0 … 127      127   MIX Effect mix          Graph
  29       0 … 63        50   RTM MID RT              Graph · StudioRT
  26       0 … 9          6   BAS BASS RT             Graph · PairBass
  25       0 … 62         5   XOV BASS XOVER          Graph
  24       0 … 111       79   SIZ SIZE                Graph · PairSize
  27       0 … 15         1   TDC TREBLE DECAY        Graph
  28       0 … 500       22   PDLY PRE DELAY          Graph · PairRoomControl
  30       0 … 99        93   RAN RANDOMNESS          Graph · PairRandomness300
  34       0 … 99        68   DIF DIFFUSION           Graph · Diffusion
  32       0 … 255      109   SHP SHAPE               Graph
  31       0 … 255      238   SPR SPREAD              Graph · PairRoomControl
  33       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  53       0 … 127      127   BAL Input balance       Graph · DualInput
  59       0 … 25        25   LVL Input level         Graph · DualInput
  57       0 … 127      127   MIX Effect mix          Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Двойная схема DM. Реверберация в первой секции.
Память · записей A = 18, B = 18. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z0 · сумма
   ├─ отвод p[304] · 1600 ← A18 · p[206] · сумма
   │  ├─ отвод p[186] · 2354 ← A17 · p[196] · сумма
   │  │  ├─ отвод p[186] · 2354 ← ↩ A17
   │  │  └─ отвод p[182] · 3432 ← A16 · p[188] · сумма
   │  │     ├─ отвод p[160] · 1243 ← A15 · p[174] · сумма
   │  │     │  ├─ отвод p[160] · 1243 ← ↩ A15
   │  │     │  ├─ отвод p[156] · 1441 ← см. A3
   │  │     │  └─ отвод p[152] · 4703 ← см. A13
   │  │     ├─ отвод p[156] · 1441 ← A3 · p[42] · сумма
   │  │     │  ├─ отвод p[18] · 407 ← см. A2
   │  │     │  ├─ отвод p[4] · 247 ← см. A1
   │  │     │  ├─ кадр −1 ← см. Z9
   │  │     │  └─ кадр −1 ← см. Z4
   │  │     └─ отвод p[152] · 4703 ← A13 · p[162] · сумма
   │  │        ├─ отвод p[134] · 1479 ← см. A12
   │  │        ├─ отвод p[122] · 2437 ← см. A10
   │  │        └─ отвод p[112] · 1 ← см. A11
   │  └─ отвод p[182] · 3432 ← см. A16
   ├─ отвод p[300] · 1793 ← см. A17
   ├─ отвод p[296] · 2497 ← см. A16
   ├─ отвод p[292] · 814 ← см. A15
   ├─ отвод p[288] · 2173 ← см. A13
   ├─ отвод p[284] · 116 ← см. A13
   ├─ отвод p[280] · 2118 ← A10 · p[126] · сумма
   │  ├─ отвод p[102] · 1567 ← A9 · p[114] · сумма
   │  │  ├─ отвод p[102] · 1567 ← ↩ A9
   │  │  ├─ отвод p[98] · 2477 ← см. A3
   │  │  └─ отвод p[94] · 3421 ← A8 · p[104] · сумма
   │  │     ├─ отвод p[80] · 1254 ← A7 · p[86] · сумма
   │  │     │  ├─ отвод p[80] · 1254 ← ↩ A7
   │  │     │  ├─ отвод p[50] · 1 ← см. A6
   │  │     │  └─ отвод p[61] · 3966 ← см. A5
   │  │     ├─ отвод p[50] · 1 ← A6 · p[74] · сумма
   │  │     │  ├─ отвод p[50] · 1 ← ↩ A6
   │  │     │  └─ отвод p[61] · 3966 ← см. A5
   │  │     └─ отвод p[61] · 3966 ← A5 · p[66] · сумма
   │  │        ├─ отвод p[40] · 709 ← см. A4
   │  │        ├─ отвод p[36] · 2321 ← см. A18
   │  │        └─ отвод p[32] · 3320 ← см. A3
   │  ├─ отвод p[98] · 2477 ← см. A3
   │  └─ отвод p[94] · 3421 ← см. A8
   ├─ отвод p[276] · 1067 ← см. A9
   ├─ отвод p[272] · 2788 ← см. A8
   ├─ отвод p[268] · 418 ← см. A8
   ├─ отвод p[264] · 3449 ← см. A5
   ├─ отвод p[258] · 1067 ← см. A5
   ├─ отвод p[254] · 258 ← см. A18
   ├─ отвод p[250] · 1155 ← см. A17
   ├─ отвод p[246] · 1584 ← см. A16
   ├─ отвод p[242] · 126 ← см. A16
   ├─ отвод p[238] · 3185 ← см. A13
   ├─ отвод p[234] · 1678 ← см. A13
   ├─ отвод p[230] · 324 ← A12 · p[144] · сумма
   │  ├─ отвод p[134] · 1479 ← ↩ A12
   │  ├─ отвод p[122] · 2437 ← см. A10
   │  └─ отвод p[112] · 1 ← A11 · p[136] · сумма
   │     ├─ отвод p[122] · 2437 ← см. A10
   │     └─ отвод p[112] · 1 ← ↩ A11
   ├─ отвод p[226] · 539 ← см. A10
   ├─ отвод p[222] · 335 ← см. A9
   ├─ отвод p[218] · 1474 ← см. A8
   ├─ отвод p[214] · 3344 ← см. A5
   └─ отвод p[204] · 682 ← см. A5
Выход R
└─ кадр −1 ← Z11 · сумма
   ├─ отвод p[306] · 1728 ← B18 · p[210] · сумма
   │  ├─ отвод p[187] · 2541 ← B17 · p[200] · сумма
   │  │  ├─ отвод p[187] · 2541 ← ↩ B17
   │  │  └─ отвод p[184] · 3705 ← B16 · p[192] · сумма
   │  │     ├─ отвод p[161] · 1342 ← B15 · p[178] · сумма
   │  │     │  ├─ отвод p[161] · 1342 ← ↩ B15
   │  │     │  ├─ отвод p[158] · 2113 ← см. B3
   │  │     │  └─ отвод p[154] · 5076 ← см. B13
   │  │     ├─ отвод p[158] · 2113 ← B3 · p[46] · сумма
   │  │     │  ├─ отвод p[19] · 440 ← см. B2
   │  │     │  ├─ отвод p[5] · 267 ← см. B1
   │  │     │  ├─ кадр −1 ← см. Z10
   │  │     │  └─ кадр −1 ← см. Z8
   │  │     └─ отвод p[154] · 5076 ← B13 · p[166] · сумма
   │  │        ├─ отвод p[135] · 1598 ← см. B12
   │  │        ├─ отвод p[124] · 2630 ← см. B10
   │  │        └─ отвод p[113] · 1 ← см. B11
   │  └─ отвод p[184] · 3705 ← см. B16
   ├─ отвод p[302] · 1936 ← см. B17
   ├─ отвод p[298] · 2696 ← см. B16
   ├─ отвод p[294] · 879 ← см. B15
   ├─ отвод p[290] · 2345 ← см. B13
   ├─ отвод p[286] · 124 ← см. B13
   ├─ отвод p[282] · 2286 ← B10 · p[129] · сумма
   │  ├─ отвод p[103] · 1692 ← B9 · p[118] · сумма
   │  │  ├─ отвод p[103] · 1692 ← ↩ B9
   │  │  ├─ отвод p[100] · 4589 ← см. B3
   │  │  └─ отвод p[96] · 3693 ← B8 · p[108] · сумма
   │  │     ├─ отвод p[81] · 1354 ← B7 · p[90] · сумма
   │  │     │  ├─ отвод p[81] · 1354 ← ↩ B7
   │  │     │  ├─ отвод p[51] · 1 ← см. B6
   │  │     │  └─ отвод p[64] · 4281 ← см. B5
   │  │     ├─ отвод p[51] · 1 ← B6 · p[77] · сумма
   │  │     │  ├─ отвод p[51] · 1 ← ↩ B6
   │  │     │  └─ отвод p[64] · 4281 ← см. B5
   │  │     └─ отвод p[64] · 4281 ← B5 · p[69] · сумма
   │  │        ├─ отвод p[41] · 766 ← см. B4
   │  │        ├─ отвод p[38] · 2506 ← см. B18
   │  │        └─ отвод p[34] · 6604 ← см. B3
   │  ├─ отвод p[100] · 4589 ← см. B3
   │  └─ отвод p[96] · 3693 ← см. B8
   ├─ отвод p[278] · 1152 ← см. B9
   ├─ отвод p[274] · 3010 ← см. B8
   ├─ отвод p[270] · 451 ← см. B8
   ├─ отвод p[266] · 3723 ← см. B5
   ├─ отвод p[260] · 1152 ← см. B5
   ├─ отвод p[256] · 279 ← см. B18
   ├─ отвод p[252] · 1247 ← см. B17
   ├─ отвод p[248] · 1710 ← см. B16
   ├─ отвод p[244] · 137 ← см. B16
   ├─ отвод p[240] · 3437 ← см. B13
   ├─ отвод p[236] · 1811 ← см. B13
   ├─ отвод p[232] · 351 ← B12 · p[148] · сумма
   │  ├─ отвод p[135] · 1598 ← ↩ B12
   │  ├─ отвод p[124] · 2630 ← см. B10
   │  └─ отвод p[113] · 1 ← B11 · p[140] · сумма
   │     ├─ отвод p[124] · 2630 ← см. B10
   │     └─ отвод p[113] · 1 ← ↩ B11
   ├─ отвод p[228] · 582 ← см. B10
   ├─ отвод p[224] · 362 ← см. B9
   ├─ отвод p[220] · 1591 ← см. B8
   ├─ отвод p[216] · 3610 ← см. B5
   └─ отвод p[205] · 736 ← см. B5
Ветвь A2 · p[24]
├─ отвод p[18] · 407 ← ↩ A2
├─ отвод p[4] · 247 ← A1 · p[10] · сумма
│  ├─ отвод p[4] · 247 ← ↩ A1
│  ├─ кадр −1 ← Z9
│  │  └─ вход L
│  └─ кадр −1 ← Z4
│     └─ вход L
├─ кадр −1 ← см. Z9
└─ кадр −1 ← см. Z4
Ветвь A4 · p[52]
├─ отвод p[40] · 709 ← ↩ A4
├─ отвод p[36] · 2321 ← см. A18
└─ отвод p[32] · 3320 ← см. A3
Ветвь B2 · p[28]
├─ отвод p[19] · 440 ← ↩ B2
├─ отвод p[5] · 267 ← B1 · p[14] · сумма
│  ├─ отвод p[5] · 267 ← ↩ B1
│  ├─ кадр −1 ← Z10
│  │  └─ вход R
│  └─ кадр −1 ← Z8
│     └─ вход R
├─ кадр −1 ← см. Z10
└─ кадр −1 ← см. Z8
Ветвь B4 · p[56]
├─ отвод p[41] · 766 ← ↩ B4
├─ отвод p[38] · 2506 ← см. B18
└─ отвод p[34] · 6604 ← см. B3
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Sweep sweep[]={
{144,32,6,{{44,54},{82,88},{106,116},{138,146},{164,176},{190,198}}},
{144,53,6,{{48,58},{84,92},{110,120},{142,150},{168,180},{194,202}}}
};

static constexpr Model movement={"300-115",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,63,50,"RTM MID RT"), Graph, StudioRT, {
        {37, StudioMid, {}},
        {72, StudioMid, {}},
        {76, StudioBass, {}},
        {95, StudioMid, {}},
        {123, StudioMid, {}},
        {153, StudioMid, {}},
        {183, StudioMid, {}},
    }},
    {dial(2,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,7,"XOV BASS XOVER"), Graph, Normal, {
        {60, PairXoverAdd300, {}},
        {62, PairXoverGain300, {}},
        {68, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,72,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualLeft},
    {dial(3,0,15,2,"TDC TREBLE DECAY"), Graph, Normal, {
        {128, TrebleHistory300, {}},
        {132, TrebleInput300, {}},
    }},
    {dial(4,0,500,15,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,96,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,60,"DIF DIFFUSION"), Graph, Diffusion, {
        {6, DiffuseHalf, {}},
        {12, DiffuseFull, {}},
        {20, DiffuseHalf, {}},
        {26, DiffuseFull, {}},
    }},
    {dial(8,0,255,125,"SHP SHAPE"), Graph, Normal, {
        {33, ShapeRise300, {}},
        {99, ShapeStep300, {}},
        {157, ShapeFall300, {}},
    }},
    {dial(7,0,255,109,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(58,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {342, DryByte300, {}},
        {343, DryUnity300, {}},
        {348, WetGain300, {}},
    }},
    {dial(29,0,63,50,"RTM MID RT"), Graph, StudioRT, {
        {39, StudioMid, {}},
        {73, StudioMid, {}},
        {79, StudioBass, {}},
        {97, StudioMid, {}},
        {125, StudioMid, {}},
        {155, StudioMid, {}},
        {185, StudioMid, {}},
    }},
    {dial(26,0,9,6,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(25,0,62,5,"XOV BASS XOVER"), Graph, Normal, {
        {63, PairXoverAdd300, {}},
        {65, PairXoverGain300, {}},
        {71, PairXoverReturn300, {}},
    }},
    {dial(24,0,111,79,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualRight},
    {dial(27,0,15,1,"TDC TREBLE DECAY"), Graph, Normal, {
        {131, TrebleHistory300, {}},
        {133, TrebleInput300, {}},
    }},
    {dial(28,0,500,22,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(30,0,99,93,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(34,0,99,68,"DIF DIFFUSION"), Graph, Diffusion, {
        {8, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {30, DiffuseFull, {}},
    }},
    {dial(32,0,255,109,"SHP SHAPE"), Graph, Normal, {
        {35, ShapeRise300, {}},
        {101, ShapeStep300, {}},
        {159, ShapeFall300, {}},
    }},
    {dial(31,0,255,238,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(33,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(59,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {344, DryByte300, {}},
        {345, DryUnity300, {}},
        {350, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-115",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-115","12.6 DM:TWO HALLS",300,48000,2,358,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio1_6_6, factory::layout300L_studio1_6_6Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
