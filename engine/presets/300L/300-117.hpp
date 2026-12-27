#pragma once
// 300L · 300-117 · 12.8 DM:REVPAN
// Один пресет. Общая арифметика в algorithms/300L/studio1_6_6.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_6_6(Dsp &,uint32_t,int,int);
namespace p300_117 {

static constexpr Patch dsp{kernel_300L_studio1_6_6, "300L/studio1_6_6", R"DSP(300L · 12.8 DM:REVPAN
48000 Гц · входов 2 · выходов 2 · 358 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
├─ Пошаговое изменение отводов
└─ Общий источник → две головки Q8
Развёрток · 2.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 63        49   RTM MID RT              Graph · StudioRT
   2       0 … 9          5   BAS BASS RT             Graph · PairBass
   1       0 … 62         5   XOV BASS XOVER          Graph
   0       0 … 111       50   SIZ SIZE                Graph · PairSize
   3       0 … 15         2   TDC TREBLE DECAY        Graph
   4       0 … 500        4   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        98   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        56   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255       83   SHP SHAPE               Graph
   7       0 … 255      148   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  52       0 … 127        0   BAL Input balance       Graph · SplitPan
  58       0 … 25        25   LVL Input level         Graph · SplitPan
  56       0 … 127      127   MIX Effect mix          Graph
  60       0 … 249        3   RATE LFO RATE           Graph · Rate
  29       0 … 63        49   RTM MID RT              Graph · StudioRT
  26       0 … 9          5   BAS BASS RT             Graph · PairBass
  25       0 … 62         5   XOV BASS XOVER          Graph
  24       0 … 111       45   SIZ SIZE                Graph · PairSize
  27       0 … 15         3   TDC TREBLE DECAY        Graph
  28       0 … 500        2   PDLY PRE DELAY          Graph · PairRoomControl
  30       0 … 99        98   RAN RANDOMNESS          Graph · PairRandomness300
  34       0 … 99        77   DIF DIFFUSION           Graph · Diffusion
  32       0 … 255      164   SHP SHAPE               Graph
  31       0 … 255       83   SPR SPREAD              Graph · PairRoomControl
  33       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  53       0 … 127      127   BAL Input balance       Graph · SplitPan
  59       0 … 25        25   LVL Input level         Graph · SplitPan
  57       0 … 127      127   MIX Effect mix          Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Двойная схема DM. Реверберация в первой секции.
Память · записей A = 18, B = 18. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z0 · сумма
   ├─ отвод p[304] · 1200 ← A18 · p[206] · сумма
   │  ├─ отвод p[186] · 1765 ← A17 · p[196] · сумма
   │  │  ├─ отвод p[186] · 1765 ← ↩ A17
   │  │  └─ отвод p[182] · 2574 ← A16 · p[188] · сумма
   │  │     ├─ отвод p[160] · 933 ← A15 · p[174] · сумма
   │  │     │  ├─ отвод p[160] · 933 ← ↩ A15
   │  │     │  ├─ отвод p[156] · 385 ← см. A3
   │  │     │  └─ отвод p[152] · 3527 ← см. A13
   │  │     ├─ отвод p[156] · 385 ← A3 · p[42] · сумма
   │  │     │  ├─ отвод p[18] · 305 ← см. A2
   │  │     │  ├─ отвод p[4] · 186 ← см. A1
   │  │     │  ├─ кадр −1 ← см. Z9
   │  │     │  └─ кадр −1 ← см. Z4
   │  │     └─ отвод p[152] · 3527 ← A13 · p[162] · сумма
   │  │        ├─ отвод p[134] · 1109 ← см. A12
   │  │        ├─ отвод p[122] · 1828 ← см. A10
   │  │        └─ отвод p[112] · 1 ← см. A11
   │  └─ отвод p[182] · 2574 ← см. A16
   ├─ отвод p[300] · 1344 ← см. A17
   ├─ отвод p[296] · 1872 ← см. A16
   ├─ отвод p[292] · 611 ← см. A15
   ├─ отвод p[288] · 1630 ← см. A13
   ├─ отвод p[284] · 87 ← см. A13
   ├─ отвод p[280] · 1589 ← A10 · p[126] · сумма
   │  ├─ отвод p[102] · 1175 ← A9 · p[114] · сумма
   │  │  ├─ отвод p[102] · 1175 ← ↩ A9
   │  │  ├─ отвод p[98] · 1456 ← см. A3
   │  │  └─ отвод p[94] · 2566 ← A8 · p[104] · сумма
   │  │     ├─ отвод p[80] · 940 ← A7 · p[86] · сумма
   │  │     │  ├─ отвод p[80] · 940 ← ↩ A7
   │  │     │  ├─ отвод p[50] · 1 ← см. A6
   │  │     │  └─ отвод p[61] · 2975 ← см. A5
   │  │     ├─ отвод p[50] · 1 ← A6 · p[74] · сумма
   │  │     │  ├─ отвод p[50] · 1 ← ↩ A6
   │  │     │  └─ отвод p[61] · 2975 ← см. A5
   │  │     └─ отвод p[61] · 2975 ← A5 · p[66] · сумма
   │  │        ├─ отвод p[40] · 532 ← см. A4
   │  │        ├─ отвод p[36] · 1741 ← см. A18
   │  │        └─ отвод p[32] · 2327 ← см. A3
   │  ├─ отвод p[98] · 1456 ← см. A3
   │  └─ отвод p[94] · 2566 ← см. A8
   ├─ отвод p[276] · 800 ← см. A9
   ├─ отвод p[272] · 2091 ← см. A8
   ├─ отвод p[268] · 314 ← см. A8
   ├─ отвод p[264] · 2587 ← см. A5
   ├─ отвод p[258] · 801 ← см. A5
   ├─ отвод p[254] · 194 ← см. A18
   ├─ отвод p[250] · 866 ← см. A17
   ├─ отвод p[246] · 1188 ← см. A16
   ├─ отвод p[242] · 94 ← см. A16
   ├─ отвод p[238] · 2389 ← см. A13
   ├─ отвод p[234] · 1259 ← см. A13
   ├─ отвод p[230] · 243 ← A12 · p[144] · сумма
   │  ├─ отвод p[134] · 1109 ← ↩ A12
   │  ├─ отвод p[122] · 1828 ← см. A10
   │  └─ отвод p[112] · 1 ← A11 · p[136] · сумма
   │     ├─ отвод p[122] · 1828 ← см. A10
   │     └─ отвод p[112] · 1 ← ↩ A11
   ├─ отвод p[226] · 405 ← см. A10
   ├─ отвод p[222] · 251 ← см. A9
   ├─ отвод p[218] · 1106 ← см. A8
   ├─ отвод p[214] · 2508 ← см. A5
   └─ отвод p[204] · 512 ← см. A5
Выход R
└─ кадр −1 ← Z11 · сумма
   ├─ отвод p[306] · 1109 ← B18 · p[210] · сумма
   │  ├─ отвод p[187] · 1632 ← B17 · p[200] · сумма
   │  │  ├─ отвод p[187] · 1632 ← ↩ B17
   │  │  └─ отвод p[184] · 2379 ← B16 · p[192] · сумма
   │  │     ├─ отвод p[161] · 862 ← B15 · p[178] · сумма
   │  │     │  ├─ отвод p[161] · 862 ← ↩ B15
   │  │     │  ├─ отвод p[158] · 193 ← см. B3
   │  │     │  └─ отвод p[154] · 3259 ← см. B13
   │  │     ├─ отвод p[158] · 193 ← B3 · p[46] · сумма
   │  │     │  ├─ отвод p[19] · 282 ← см. B2
   │  │     │  ├─ отвод p[5] · 171 ← см. B1
   │  │     │  ├─ кадр −1 ← см. Z10
   │  │     │  └─ кадр −1 ← см. Z8
   │  │     └─ отвод p[154] · 3259 ← B13 · p[166] · сумма
   │  │        ├─ отвод p[135] · 1026 ← см. B12
   │  │        ├─ отвод p[124] · 1689 ← см. B10
   │  │        └─ отвод p[113] · 1 ← см. B11
   │  └─ отвод p[184] · 2379 ← см. B16
   ├─ отвод p[302] · 1243 ← см. B17
   ├─ отвод p[298] · 1731 ← см. B16
   ├─ отвод p[294] · 565 ← см. B15
   ├─ отвод p[290] · 1506 ← см. B13
   ├─ отвод p[286] · 80 ← см. B13
   ├─ отвод p[282] · 1468 ← B10 · p[129] · сумма
   │  ├─ отвод p[103] · 1086 ← B9 · p[118] · сумма
   │  │  ├─ отвод p[103] · 1086 ← ↩ B9
   │  │  ├─ отвод p[100] · 737 ← см. B3
   │  │  └─ отвод p[96] · 2372 ← B8 · p[108] · сумма
   │  │     ├─ отвод p[81] · 869 ← B7 · p[90] · сумма
   │  │     │  ├─ отвод p[81] · 869 ← ↩ B7
   │  │     │  ├─ отвод p[51] · 1 ← см. B6
   │  │     │  └─ отвод p[64] · 2749 ← см. B5
   │  │     ├─ отвод p[51] · 1 ← B6 · p[77] · сумма
   │  │     │  ├─ отвод p[51] · 1 ← ↩ B6
   │  │     │  └─ отвод p[64] · 2749 ← см. B5
   │  │     └─ отвод p[64] · 2749 ← B5 · p[69] · сумма
   │  │        ├─ отвод p[41] · 492 ← см. B4
   │  │        ├─ отвод p[38] · 1609 ← см. B18
   │  │        └─ отвод p[34] · 1180 ← см. B3
   │  ├─ отвод p[100] · 737 ← см. B3
   │  └─ отвод p[96] · 2372 ← см. B8
   ├─ отвод p[278] · 739 ← см. B9
   ├─ отвод p[274] · 1933 ← см. B8
   ├─ отвод p[270] · 290 ← см. B8
   ├─ отвод p[266] · 2391 ← см. B5
   ├─ отвод p[260] · 740 ← см. B5
   ├─ отвод p[256] · 179 ← см. B18
   ├─ отвод p[252] · 801 ← см. B17
   ├─ отвод p[248] · 1098 ← см. B16
   ├─ отвод p[244] · 88 ← см. B16
   ├─ отвод p[240] · 2207 ← см. B13
   ├─ отвод p[236] · 1163 ← см. B13
   ├─ отвод p[232] · 225 ← B12 · p[148] · сумма
   │  ├─ отвод p[135] · 1026 ← ↩ B12
   │  ├─ отвод p[124] · 1689 ← см. B10
   │  └─ отвод p[113] · 1 ← B11 · p[140] · сумма
   │     ├─ отвод p[124] · 1689 ← см. B10
   │     └─ отвод p[113] · 1 ← ↩ B11
   ├─ отвод p[228] · 374 ← см. B10
   ├─ отвод p[224] · 232 ← см. B9
   ├─ отвод p[220] · 1022 ← см. B8
   ├─ отвод p[216] · 2318 ← см. B5
   └─ отвод p[205] · 473 ← см. B5
Ветвь A2 · p[24]
├─ отвод p[18] · 305 ← ↩ A2
├─ отвод p[4] · 186 ← A1 · p[10] · сумма
│  ├─ отвод p[4] · 186 ← ↩ A1
│  ├─ кадр −1 ← Z9
│  │  └─ вход L
│  └─ кадр −1 ← Z4
│     └─ вход L
├─ кадр −1 ← см. Z9
└─ кадр −1 ← см. Z4
Ветвь A4 · p[52]
├─ отвод p[40] · 532 ← ↩ A4
├─ отвод p[36] · 1741 ← см. A18
└─ отвод p[32] · 2327 ← см. A3
Ветвь B2 · p[28]
├─ отвод p[19] · 282 ← ↩ B2
├─ отвод p[5] · 171 ← B1 · p[14] · сумма
│  ├─ отвод p[5] · 171 ← ↩ B1
│  ├─ кадр −1 ← Z10
│  │  └─ вход R
│  └─ кадр −1 ← Z8
│     └─ вход R
├─ кадр −1 ← см. Z10
└─ кадр −1 ← см. Z8
Ветвь B4 · p[56]
├─ отвод p[41] · 492 ← ↩ B4
├─ отвод p[38] · 1609 ← см. B18
└─ отвод p[34] · 1180 ← см. B3
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Six swept diffusers per lane. The triangle independently pans both inputs.
static constexpr Sweep sweep[]={
    {144,17,6,{{44,54},{82,88},{106,116},{138,146},{164,176},{190,198}}},
    {144,17,6,{{48,58},{84,92},{110,120},{142,150},{168,180},{194,202}}}
};
static constexpr Osc300Spec lfo={false,3,{},{},52,{0,127},{32736,-32768},
                                 Envelope300::Off,0,318,true};
static constexpr Model movement={"300-117",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,&lfo};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,63,49,"RTM MID RT"), Graph, StudioRT, {
        {37, StudioMid, {}},
        {72, StudioMid, {}},
        {76, StudioBass, {}},
        {95, StudioMid, {}},
        {123, StudioMid, {}},
        {153, StudioMid, {}},
        {183, StudioMid, {}},
    }},
    {dial(2,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,5,"XOV BASS XOVER"), Graph, Normal, {
        {60, PairXoverAdd300, {}},
        {62, PairXoverGain300, {}},
        {68, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,50,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualLeft},
    {dial(3,0,15,2,"TDC TREBLE DECAY"), Graph, Normal, {
        {128, TrebleHistory300, {}},
        {132, TrebleInput300, {}},
    }},
    {dial(4,0,500,4,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,98,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,56,"DIF DIFFUSION"), Graph, Diffusion, {
        {6, DiffuseHalf, {}},
        {12, DiffuseFull, {}},
        {20, DiffuseHalf, {}},
        {26, DiffuseFull, {}},
    }},
    {dial(8,0,255,83,"SHP SHAPE"), Graph, Normal, {
        {33, ShapeRise300, {}},
        {99, ShapeStep300, {}},
        {157, ShapeFall300, {}},
    }},
    {dial(7,0,255,148,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(58,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {342, DryByte300, {}},
        {343, DryUnity300, {}},
        {348, WetGain300, {}},
    }},
    {dial(60,0,249,3,"RATE LFO RATE"), Graph, Rate, {}},
    {dial(29,0,63,49,"RTM MID RT"), Graph, StudioRT, {
        {39, StudioMid, {}},
        {73, StudioMid, {}},
        {79, StudioBass, {}},
        {97, StudioMid, {}},
        {125, StudioMid, {}},
        {155, StudioMid, {}},
        {185, StudioMid, {}},
    }},
    {dial(26,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(25,0,62,5,"XOV BASS XOVER"), Graph, Normal, {
        {63, PairXoverAdd300, {}},
        {65, PairXoverGain300, {}},
        {71, PairXoverReturn300, {}},
    }},
    {dial(24,0,111,45,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualRight},
    {dial(27,0,15,3,"TDC TREBLE DECAY"), Graph, Normal, {
        {131, TrebleHistory300, {}},
        {133, TrebleInput300, {}},
    }},
    {dial(28,0,500,2,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(30,0,99,98,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(34,0,99,77,"DIF DIFFUSION"), Graph, Diffusion, {
        {8, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {30, DiffuseFull, {}},
    }},
    {dial(32,0,255,164,"SHP SHAPE"), Graph, Normal, {
        {35, ShapeRise300, {}},
        {101, ShapeStep300, {}},
        {159, ShapeFall300, {}},
    }},
    {dial(31,0,255,83,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(33,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(59,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {344, DryByte300, {}},
        {345, DryUnity300, {}},
        {350, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-117",29,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-117","12.8 DM:REVPAN",300,48000,2,358,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio1_6_6, factory::layout300L_studio1_6_6Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
