#pragma once
// 300L · 300-100 · 11.1 DM:REV/REV
// Один пресет. Общая арифметика в algorithms/300L/studio1_6_6.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_6_6(Dsp &,uint32_t,int,int);
namespace p300_100 {

static constexpr Patch dsp{kernel_300L_studio1_6_6, "300L/studio1_6_6", R"DSP(300L · 11.1 DM:REV/REV
48000 Гц · входов 2 · выходов 2 · 358 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ Пошаговое изменение отводов
Развёрток · 2.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 63        52   RTM MID RT              Graph · StudioRT
   2       0 … 9          5   BAS BASS RT             Graph · PairBass
   1       0 … 62         6   XOV BASS XOVER          Graph
   0       0 … 111       43   SIZ SIZE                Graph · PairSize
   3       0 … 15         3   TDC TREBLE DECAY        Graph
   4       0 … 500        3   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        96   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        66   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255       20   SHP SHAPE               Graph
   7       0 … 255      136   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  52       0 … 127        0   BAL Input balance       Graph · DualInput
  58       0 … 25        25   LVL Input level         Graph · DualInput
  56       0 … 127      127   MIX Effect mix          Graph
  29       0 … 63        43   RTM MID RT              Graph · StudioRT
  26       0 … 9          6   BAS BASS RT             Graph · PairBass
  25       0 … 62         4   XOV BASS XOVER          Graph
  24       0 … 111       71   SIZ SIZE                Graph · PairSize
  27       0 … 15         1   TDC TREBLE DECAY        Graph
  28       0 … 500        9   PDLY PRE DELAY          Graph · PairRoomControl
  30       0 … 99        90   RAN RANDOMNESS          Graph · PairRandomness300
  34       0 … 99        61   DIF DIFFUSION           Graph · Diffusion
  32       0 … 255      122   SHP SHAPE               Graph
  31       0 … 255      229   SPR SPREAD              Graph · PairRoomControl
  33       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  53       0 … 127      127   BAL Input balance       Graph · DualInput
  59       0 … 25        25   LVL Input level         Graph · DualInput
  57       0 … 127      127   MIX Effect mix          Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Двойная схема DM. Реверберация в первой секции.
Память · записей A = 18, B = 18. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z0 · сумма
   ├─ отвод p[304] · 1073 ← A18 · p[206] · сумма
   │  ├─ отвод p[186] · 1578 ← A17 · p[196] · сумма
   │  │  ├─ отвод p[186] · 1578 ← ↩ A17
   │  │  └─ отвод p[182] · 2301 ← A16 · p[188] · сумма
   │  │     ├─ отвод p[160] · 833 ← A15 · p[174] · сумма
   │  │     │  ├─ отвод p[160] · 833 ← ↩ A15
   │  │     │  ├─ отвод p[156] · 289 ← см. A3
   │  │     │  └─ отвод p[152] · 3153 ← см. A13
   │  │     ├─ отвод p[156] · 289 ← A3 · p[42] · сумма
   │  │     │  ├─ отвод p[18] · 273 ← см. A2
   │  │     │  ├─ отвод p[4] · 166 ← см. A1
   │  │     │  ├─ кадр −1 ← см. Z9
   │  │     │  └─ кадр −1 ← см. Z4
   │  │     └─ отвод p[152] · 3153 ← A13 · p[162] · сумма
   │  │        ├─ отвод p[134] · 992 ← см. A12
   │  │        ├─ отвод p[122] · 1634 ← см. A10
   │  │        └─ отвод p[112] · 1 ← см. A11
   │  └─ отвод p[182] · 2301 ← см. A16
   ├─ отвод p[300] · 1202 ← см. A17
   ├─ отвод p[296] · 1674 ← см. A16
   ├─ отвод p[292] · 545 ← см. A15
   ├─ отвод p[288] · 1456 ← см. A13
   ├─ отвод p[284] · 77 ← см. A13
   ├─ отвод p[280] · 1420 ← A10 · p[126] · сумма
   │  ├─ отвод p[102] · 1051 ← A9 · p[114] · сумма
   │  │  ├─ отвод p[102] · 1051 ← ↩ A9
   │  │  ├─ отвод p[98] · 1167 ← см. A3
   │  │  └─ отвод p[94] · 2293 ← A8 · p[104] · сумма
   │  │     ├─ отвод p[80] · 841 ← A7 · p[86] · сумма
   │  │     │  ├─ отвод p[80] · 841 ← ↩ A7
   │  │     │  ├─ отвод p[50] · 1 ← см. A6
   │  │     │  └─ отвод p[61] · 2659 ← см. A5
   │  │     ├─ отвод p[50] · 1 ← A6 · p[74] · сумма
   │  │     │  ├─ отвод p[50] · 1 ← ↩ A6
   │  │     │  └─ отвод p[61] · 2659 ← см. A5
   │  │     └─ отвод p[61] · 2659 ← A5 · p[66] · сумма
   │  │        ├─ отвод p[40] · 475 ← см. A4
   │  │        ├─ отвод p[36] · 1556 ← см. A18
   │  │        └─ отвод p[32] · 1881 ← см. A3
   │  ├─ отвод p[98] · 1167 ← см. A3
   │  └─ отвод p[94] · 2293 ← см. A8
   ├─ отвод p[276] · 716 ← см. A9
   ├─ отвод p[272] · 1869 ← см. A8
   ├─ отвод p[268] · 280 ← см. A8
   ├─ отвод p[264] · 2312 ← см. A5
   ├─ отвод p[258] · 716 ← см. A5
   ├─ отвод p[254] · 174 ← см. A18
   ├─ отвод p[250] · 774 ← см. A17
   ├─ отвод p[246] · 1062 ← см. A16
   ├─ отвод p[242] · 85 ← см. A16
   ├─ отвод p[238] · 2135 ← см. A13
   ├─ отвод p[234] · 1125 ← см. A13
   ├─ отвод p[230] · 217 ← A12 · p[144] · сумма
   │  ├─ отвод p[134] · 992 ← ↩ A12
   │  ├─ отвод p[122] · 1634 ← см. A10
   │  └─ отвод p[112] · 1 ← A11 · p[136] · сумма
   │     ├─ отвод p[122] · 1634 ← см. A10
   │     └─ отвод p[112] · 1 ← ↩ A11
   ├─ отвод p[226] · 362 ← см. A10
   ├─ отвод p[222] · 225 ← см. A9
   ├─ отвод p[218] · 988 ← см. A8
   ├─ отвод p[214] · 2242 ← см. A5
   └─ отвод p[204] · 458 ← см. A5
Выход R
└─ кадр −1 ← Z11 · сумма
   ├─ отвод p[306] · 1583 ← B18 · p[210] · сумма
   │  ├─ отвод p[187] · 2327 ← B17 · p[200] · сумма
   │  │  ├─ отвод p[187] · 2327 ← ↩ B17
   │  │  └─ отвод p[184] · 3393 ← B16 · p[192] · сумма
   │  │     ├─ отвод p[161] · 1229 ← B15 · p[178] · сумма
   │  │     │  ├─ отвод p[161] · 1229 ← ↩ B15
   │  │     │  ├─ отвод p[158] · 865 ← см. B3
   │  │     │  └─ отвод p[154] · 4649 ← см. B13
   │  │     ├─ отвод p[158] · 865 ← B3 · p[46] · сумма
   │  │     │  ├─ отвод p[19] · 403 ← см. B2
   │  │     │  ├─ отвод p[5] · 245 ← см. B1
   │  │     │  ├─ кадр −1 ← см. Z10
   │  │     │  └─ кадр −1 ← см. Z8
   │  │     └─ отвод p[154] · 4649 ← B13 · p[166] · сумма
   │  │        ├─ отвод p[135] · 1463 ← см. B12
   │  │        ├─ отвод p[124] · 2408 ← см. B10
   │  │        └─ отвод p[113] · 1 ← см. B11
   │  └─ отвод p[184] · 3393 ← см. B16
   ├─ отвод p[302] · 1773 ← см. B17
   ├─ отвод p[298] · 2469 ← см. B16
   ├─ отвод p[294] · 805 ← см. B15
   ├─ отвод p[290] · 2148 ← см. B13
   ├─ отвод p[286] · 114 ← см. B13
   ├─ отвод p[282] · 2093 ← B10 · p[129] · сумма
   │  ├─ отвод p[103] · 1550 ← B9 · p[118] · сумма
   │  │  ├─ отвод p[103] · 1550 ← ↩ B9
   │  │  ├─ отвод p[100] · 3043 ← см. B3
   │  │  └─ отвод p[96] · 3382 ← B8 · p[108] · сумма
   │  │     ├─ отвод p[81] · 1240 ← B7 · p[90] · сумма
   │  │     │  ├─ отвод p[81] · 1240 ← ↩ B7
   │  │     │  ├─ отвод p[51] · 1 ← см. B6
   │  │     │  └─ отвод p[64] · 3920 ← см. B5
   │  │     ├─ отвод p[51] · 1 ← B6 · p[77] · сумма
   │  │     │  ├─ отвод p[51] · 1 ← ↩ B6
   │  │     │  └─ отвод p[64] · 3920 ← см. B5
   │  │     └─ отвод p[64] · 3920 ← B5 · p[69] · сумма
   │  │        ├─ отвод p[41] · 702 ← см. B4
   │  │        ├─ отвод p[38] · 2295 ← см. B18
   │  │        └─ отвод p[34] · 4814 ← см. B3
   │  ├─ отвод p[100] · 3043 ← см. B3
   │  └─ отвод p[96] · 3382 ← см. B8
   ├─ отвод p[278] · 1055 ← см. B9
   ├─ отвод p[274] · 2757 ← см. B8
   ├─ отвод p[270] · 413 ← см. B8
   ├─ отвод p[266] · 3409 ← см. B5
   ├─ отвод p[260] · 1054 ← см. B5
   ├─ отвод p[256] · 256 ← см. B18
   ├─ отвод p[252] · 1142 ← см. B17
   ├─ отвод p[248] · 1566 ← см. B16
   ├─ отвод p[244] · 125 ← см. B16
   ├─ отвод p[240] · 3148 ← см. B13
   ├─ отвод p[236] · 1659 ← см. B13
   ├─ отвод p[232] · 321 ← B12 · p[148] · сумма
   │  ├─ отвод p[135] · 1463 ← ↩ B12
   │  ├─ отвод p[124] · 2408 ← см. B10
   │  └─ отвод p[113] · 1 ← B11 · p[140] · сумма
   │     ├─ отвод p[124] · 2408 ← см. B10
   │     └─ отвод p[113] · 1 ← ↩ B11
   ├─ отвод p[228] · 532 ← см. B10
   ├─ отвод p[224] · 332 ← см. B9
   ├─ отвод p[220] · 1457 ← см. B8
   ├─ отвод p[216] · 3306 ← см. B5
   └─ отвод p[205] · 674 ← см. B5
Ветвь A2 · p[24]
├─ отвод p[18] · 273 ← ↩ A2
├─ отвод p[4] · 166 ← A1 · p[10] · сумма
│  ├─ отвод p[4] · 166 ← ↩ A1
│  ├─ кадр −1 ← Z9
│  │  └─ вход L
│  └─ кадр −1 ← Z4
│     └─ вход L
├─ кадр −1 ← см. Z9
└─ кадр −1 ← см. Z4
Ветвь A4 · p[52]
├─ отвод p[40] · 475 ← ↩ A4
├─ отвод p[36] · 1556 ← см. A18
└─ отвод p[32] · 1881 ← см. A3
Ветвь B2 · p[28]
├─ отвод p[19] · 403 ← ↩ B2
├─ отвод p[5] · 245 ← B1 · p[14] · сумма
│  ├─ отвод p[5] · 245 ← ↩ B1
│  ├─ кадр −1 ← Z10
│  │  └─ вход R
│  └─ кадр −1 ← Z8
│     └─ вход R
├─ кадр −1 ← см. Z10
└─ кадр −1 ← см. Z8
Ветвь B4 · p[56]
├─ отвод p[41] · 702 ← ↩ B4
├─ отвод p[38] · 2295 ← см. B18
└─ отвод p[34] · 4814 ← см. B3
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Sweep sweep[]={
{144,32,6,{{44,54},{82,88},{106,116},{138,146},{164,176},{190,198}}},
{144,77,6,{{48,58},{84,92},{110,120},{142,150},{168,180},{194,202}}}
};

static constexpr Model movement={"300-100",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,63,52,"RTM MID RT"), Graph, StudioRT, {
        {37, StudioMid, {}},
        {72, StudioMid, {}},
        {76, StudioBass, {}},
        {95, StudioMid, {}},
        {123, StudioMid, {}},
        {153, StudioMid, {}},
        {183, StudioMid, {}},
    }},
    {dial(2,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,6,"XOV BASS XOVER"), Graph, Normal, {
        {60, PairXoverAdd300, {}},
        {62, PairXoverGain300, {}},
        {68, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,43,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualLeft},
    {dial(3,0,15,3,"TDC TREBLE DECAY"), Graph, Normal, {
        {128, TrebleHistory300, {}},
        {132, TrebleInput300, {}},
    }},
    {dial(4,0,500,3,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,96,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,66,"DIF DIFFUSION"), Graph, Diffusion, {
        {6, DiffuseHalf, {}},
        {12, DiffuseFull, {}},
        {20, DiffuseHalf, {}},
        {26, DiffuseFull, {}},
    }},
    {dial(8,0,255,20,"SHP SHAPE"), Graph, Normal, {
        {33, ShapeRise300, {}},
        {99, ShapeStep300, {}},
        {157, ShapeFall300, {}},
    }},
    {dial(7,0,255,136,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(58,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {342, DryByte300, {}},
        {343, DryUnity300, {}},
        {348, WetGain300, {}},
    }},
    {dial(29,0,63,43,"RTM MID RT"), Graph, StudioRT, {
        {39, StudioMid, {}},
        {73, StudioMid, {}},
        {79, StudioBass, {}},
        {97, StudioMid, {}},
        {125, StudioMid, {}},
        {155, StudioMid, {}},
        {185, StudioMid, {}},
    }},
    {dial(26,0,9,6,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(25,0,62,4,"XOV BASS XOVER"), Graph, Normal, {
        {63, PairXoverAdd300, {}},
        {65, PairXoverGain300, {}},
        {71, PairXoverReturn300, {}},
    }},
    {dial(24,0,111,71,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualRight},
    {dial(27,0,15,1,"TDC TREBLE DECAY"), Graph, Normal, {
        {131, TrebleHistory300, {}},
        {133, TrebleInput300, {}},
    }},
    {dial(28,0,500,9,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(30,0,99,90,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(34,0,99,61,"DIF DIFFUSION"), Graph, Diffusion, {
        {8, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {30, DiffuseFull, {}},
    }},
    {dial(32,0,255,122,"SHP SHAPE"), Graph, Normal, {
        {35, ShapeRise300, {}},
        {101, ShapeStep300, {}},
        {159, ShapeFall300, {}},
    }},
    {dial(31,0,255,229,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(33,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(59,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {344, DryByte300, {}},
        {345, DryUnity300, {}},
        {350, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-100",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-100","11.1 DM:REV/REV",300,48000,2,358,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio1_6_6, factory::layout300L_studio1_6_6Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
