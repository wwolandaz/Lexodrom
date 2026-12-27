#pragma once
// 300L · 300-125 · 13.6 CC:REV>DLY
// Один пресет. Общая арифметика в algorithms/300L/studio2_6_5.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio2_6_5(Dsp &,uint32_t,int,int);
namespace p300_125 {

static constexpr Patch dsp{kernel_300L_studio2_6_5, "300L/studio2_6_5", R"DSP(300L · 13.6 CC:REV>DLY
48000 Гц · входов 2 · выходов 2 · 318 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ Пошаговое изменение отводов
Развёрток · 1.
Стартовых событий · 5.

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
  56       0 … 127       90   AMIX Machine A mix      Graph
  57       0 … 127      127   BMIX Machine B mix      Graph
  55       0 … 127      127   OMIX Output mix         Graph
  54       0 … 198       99   FBK B to A feedback     Graph
  52       0 … 100       51   BAL Input balance       Graph · CascadeInput
  58       0 … 25        25   LVL Input level         Graph · CascadeInput
  24       0 … 959        0   FDL FLANGE DELAY        Graph · FlangeDelay
  25       0 … 959        0   FBD L BASE DELAY        Graph
  26       0 … 959        0   FBD R BASE DELAY        Graph
  27       0 … 198       99   LFG L FLNG GAIN         Graph
  28       0 … 198       99   RFG R FLNG GAIN         Graph
  33       0 … 29999    700   DL1 LEFT DELAY          Graph
  34       0 … 198      125   FB1 LEFT FBK            Graph
  35       0 … 29999    648   DL2 RIGHT DELAY         Graph
  36       0 … 198      128   FB2 RIGHT FBK           Graph
  30       0 … 191       19   AP1 L AP GAIN           Graph
  29       0 … 479      205   APD1 L AP DELAY         Graph
  32       0 … 191       18   AP2 R AP GAIN           Graph
  31       0 … 479      226   APD2 R AP DELAY         Graph
  37       0 … 29999      0   DL3 L TO R DLY          Graph
  38       0 … 198       99   FB3 L TO R FBK          Graph
  39       0 … 29999      0   DL4 R TO L DLY          Graph
  40       0 … 198       99   FB4 R TO L FBK          Graph
  41       0 … 29999    292   LDL L OUT DELAY         Graph
  43       0 … 127        0   LPAN L OUT PAN          Graph
  42       0 … 29999    540   RDL R OUT DELAY         Graph
  44       0 … 127      127   RPAN R OUT PAN          Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Последовательная схема CC. Реверберация в первой секции.
Память · записей A = 18, B = 10. Задержки указаны в отсчётах.
Выход L
└─ отвод p[198] · 1169 ← B6 · p[120] · сумма
   ├─ отвод p[100] · 0 ← B3 · p[65] · сумма
   │  ├─ отвод p[39] · 2 ← B10 · p[201]
   │  │  └─ кадр −1 ← Z10
   │  │     └─ кадр −1 ← Z11
   │  │        └─ кадр −1 ← см. Z13
   │  └─ отвод p[30] · 1 ← см. B10
   ├─ отвод p[86] · 279 ← B5 · p[102] · сумма
   │  ├─ отвод p[86] · 279 ← ↩ B5
   │  ├─ отвод p[72] · 250 ← B4 · p[78] · сумма
   │  │  ├─ отвод p[72] · 250 ← ↩ B4
   │  │  └─ отвод p[63] · 2801 ← ↩ B6
   │  └─ отвод p[63] · 2801 ← ↩ B6
   ├─ отвод p[72] · 250 ← см. B4
   └─ отвод p[63] · 2801 ← ↩ B6
Выход R
└─ отвод p[184] · 2161 ← B9 · p[176] · сумма
   ├─ отвод p[156] · 0 ← B2 · p[33] · сумма
   │  ├─ отвод p[11] · 2 ← B1 · p[5]
   │  │  └─ кадр −1 ← Z8
   │  │     └─ кадр −1 ← Z12
   │  │        └─ кадр −1 ← см. Z14
   │  └─ отвод p[3] · 1 ← см. B1
   ├─ отвод p[142] · 300 ← B8 · p[161] · сумма
   │  ├─ отвод p[142] · 300 ← ↩ B8
   │  ├─ отвод p[125] · 271 ← B7 · p[136] · сумма
   │  │  ├─ отвод p[125] · 271 ← ↩ B7
   │  │  └─ отвод p[118] · 2593 ← ↩ B9
   │  └─ отвод p[118] · 2593 ← ↩ B9
   ├─ отвод p[125] · 271 ← см. B7
   └─ отвод p[118] · 2593 ← ↩ B9
Ветвь Z13
├─ вход L
├─ отвод p[265] · 1073 ← A18 · p[188] · сумма
│  ├─ отвод p[168] · 1578 ← A17 · p[180] · сумма
│  │  ├─ отвод p[168] · 1578 ← ↩ A17
│  │  └─ отвод p[165] · 2301 ← A16 · p[171] · сумма
│  │     ├─ отвод p[147] · 833 ← A15 · p[157] · сумма
│  │     │  ├─ отвод p[147] · 833 ← ↩ A15
│  │     │  ├─ отвод p[143] · 289 ← A3 · p[43] · сумма
│  │     │  │  ├─ отвод p[19] · 273 ← см. A2
│  │     │  │  ├─ отвод p[4] · 166 ← см. A1
│  │     │  │  ├─ кадр −1 ← см. Z9
│  │     │  │  └─ кадр −1 ← см. Z4
│  │     │  └─ отвод p[140] · 3153 ← A13 · p[148] · сумма
│  │     │     ├─ отвод p[124] · 992 ← см. A12
│  │     │     ├─ отвод p[111] · 1634 ← см. A10
│  │     │     └─ отвод p[101] · 1 ← см. A11
│  │     ├─ отвод p[143] · 289 ← см. A3
│  │     └─ отвод p[140] · 3153 ← см. A13
│  └─ отвод p[165] · 2301 ← см. A16
├─ отвод p[262] · 1202 ← см. A17
├─ отвод p[259] · 1674 ← см. A16
├─ отвод p[256] · 545 ← см. A15
├─ отвод p[253] · 1456 ← см. A13
├─ отвод p[250] · 77 ← см. A13
├─ отвод p[247] · 1420 ← A10 · p[115] · сумма
│  ├─ отвод p[93] · 1051 ← A9 · p[106] · сумма
│  │  ├─ отвод p[93] · 1051 ← ↩ A9
│  │  ├─ отвод p[91] · 1167 ← см. A3
│  │  └─ отвод p[87] · 2293 ← A8 · p[96] · сумма
│  │     ├─ отвод p[73] · 841 ← A7 · p[82] · сумма
│  │     │  ├─ отвод p[73] · 841 ← ↩ A7
│  │     │  ├─ отвод p[48] · 1 ← A6 · p[69] · сумма
│  │     │  │  ├─ отвод p[48] · 1 ← ↩ A6
│  │     │  │  └─ отвод p[56] · 2659 ← см. A5
│  │     │  └─ отвод p[56] · 2659 ← A5 · p[60] · сумма
│  │     │     ├─ отвод p[40] · 475 ← см. A4
│  │     │     ├─ отвод p[37] · 1556 ← см. A18
│  │     │     └─ отвод p[31] · 1881 ← см. A3
│  │     ├─ отвод p[48] · 1 ← см. A6
│  │     └─ отвод p[56] · 2659 ← см. A5
│  ├─ отвод p[91] · 1167 ← см. A3
│  └─ отвод p[87] · 2293 ← см. A8
├─ отвод p[244] · 716 ← см. A9
├─ отвод p[241] · 1869 ← см. A8
├─ отвод p[238] · 280 ← см. A8
├─ отвод p[235] · 2312 ← см. A5
└─ отвод p[230] · 716 ← см. A5
Ветвь Z14
├─ вход R
├─ отвод p[227] · 174 ← см. A18
├─ отвод p[224] · 774 ← см. A17
├─ отвод p[221] · 1062 ← см. A16
├─ отвод p[218] · 85 ← см. A16
├─ отвод p[215] · 2135 ← см. A13
├─ отвод p[212] · 1125 ← см. A13
├─ отвод p[208] · 217 ← A12 · p[132] · сумма
│  ├─ отвод p[124] · 992 ← ↩ A12
│  ├─ отвод p[111] · 1634 ← см. A10
│  └─ отвод p[101] · 1 ← A11 · p[126] · сумма
│     ├─ отвод p[111] · 1634 ← см. A10
│     └─ отвод p[101] · 1 ← ↩ A11
├─ отвод p[205] · 362 ← см. A10
├─ отвод p[199] · 225 ← см. A9
├─ отвод p[196] · 988 ← см. A8
├─ отвод p[193] · 2242 ← см. A5
└─ отвод p[185] · 458 ← см. A5
Ветвь A2 · p[26]
├─ отвод p[19] · 273 ← ↩ A2
├─ отвод p[4] · 166 ← A1 · p[14] · сумма
│  ├─ отвод p[4] · 166 ← ↩ A1
│  ├─ кадр −1 ← Z9
│  │  └─ вход R
│  └─ кадр −1 ← Z4
│     └─ вход L
├─ кадр −1 ← см. Z9
└─ кадр −1 ← см. Z4
Ветвь A4 · p[51]
├─ отвод p[40] · 475 ← ↩ A4
├─ отвод p[37] · 1556 ← см. A18
└─ отвод p[31] · 1881 ← см. A3
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Sweep sweep[]={
{144,32,6,{{45,53},{76,84},{98,108},{128,134},{150,159},{173,182}}}
};

static constexpr Start start[]={
{3,3,5002},
{11,3,5001},
{24,1,0},
{30,2,5968},
{58,1,128}
};

static constexpr Model movement={"300-125",nullptr,0,sweep,1,start,5,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,63,52,"RTM MID RT"), Graph, StudioRT, {
        {38, StudioMid, {}},
        {64, StudioMid, {}},
        {71, StudioBass, {}},
        {88, StudioMid, {}},
        {112, StudioMid, {}},
        {141, StudioMid, {}},
        {166, StudioMid, {}},
    }},
    {dial(2,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,6,"XOV BASS XOVER"), Graph, Normal, {
        {55, PairXoverAdd300, {}},
        {57, PairXoverGain300, {}},
        {62, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,43,"SIZ SIZE"), Graph, PairSize, {}, {}, &reverbDelay},
    {dial(3,0,15,3,"TDC TREBLE DECAY"), Graph, Normal, {
        {117, TrebleHistory300, {}},
        {119, TrebleInput300, {}},
    }},
    {dial(4,0,500,3,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,96,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,66,"DIF DIFFUSION"), Graph, Diffusion, {
        {9, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {28, DiffuseFull, {}},
    }},
    {dial(8,0,255,20,"SHP SHAPE"), Graph, Normal, {
        {32, ShapeRise300, {}},
        {92, ShapeStep300, {}},
        {144, ShapeFall300, {}},
    }},
    {dial(7,0,255,136,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(56,0,127,90,"AMIX Machine A mix"), Graph, Normal, {
        {281, WetByte300, {}},
        {282, WetUnity300, {}},
        {285, DryGain300, {}},
        {289, WetByte300, {}},
        {290, WetUnity300, {}},
        {303, DryGain300, {}},
    }},
    {dial(57,0,127,127,"BMIX Machine B mix"), Graph, Normal, {
        {279, WetByte300, {}},
        {280, WetUnity300, {}},
        {283, DryGain300, {}},
        {287, WetByte300, {}},
        {288, WetUnity300, {}},
        {293, DryGain300, {}},
    }},
    {dial(55,0,127,127,"OMIX Output mix"), Graph, Normal, {
        {279, WetByte300, {}},
        {280, WetUnity300, {}},
        {287, WetByte300, {}},
        {288, WetUnity300, {}},
        {297, DryGain300, {}},
        {306, DryGain300, {}},
    }},
    {dial(54,0,198,99,"FBK B to A feedback"), Graph, Normal, {
        {299, PairFeedback300, {}},
        {310, PairFeedback300, {}},
    }},
    {dial(52,0,100,51,"BAL Input balance"), Graph, CascadeInput, {}, {}, nullptr, 277},
    {dial(58,0,25,25,"LVL Input level"), Graph, CascadeInput, {}, {}, nullptr, 277},
    {dial(24,0,959,0,"FDL FLANGE DELAY"), Graph, FlangeDelay, {
        {3, Tap, {}},{11, Tap, {}},{24, Tap, {}},{30, Tap, {}},{39, Tap, {}},{58, Tap, {}}
    }},
    {dial(25,0,959,0,"FBD L BASE DELAY"), Graph, Normal, {
        {47, PairShort300, {}, 5966},
    }},
    {dial(26,0,959,0,"FBD R BASE DELAY"), Graph, Normal, {
        {18, PairShort300, {}, 5001},
    }},
    {dial(27,0,198,99,"LFG L FLNG GAIN"), Graph, Normal, {
        {49, PairFeedback300, {}},
    }},
    {dial(28,0,198,99,"RFG R FLNG GAIN"), Graph, Normal, {
        {20, PairFeedback300, {}},
    }},
    {dial(33,0,29999,700,"DL1 LEFT DELAY"), Graph, Normal, {
        {63, PairDelay300, {}, 1},
    }},
    {dial(34,0,198,125,"FB1 LEFT FBK"), Graph, Normal, {
        {67, PairFeedback300, {}},
    }},
    {dial(35,0,29999,648,"DL2 RIGHT DELAY"), Graph, Normal, {
        {118, PairDelay300, {}, 0},
    }},
    {dial(36,0,198,128,"FB2 RIGHT FBK"), Graph, Normal, {
        {122, PairFeedback300, {}},
    }},
    {dial(30,0,191,19,"AP1 L AP GAIN"), Graph, Normal, {
        {74, PairAllpass300, {}, 2},
        {80, PairAllpass300, {}, -1},
        {89, PairAllpass300, {}, 2},
        {94, PairAllpass300, {}, -1},
    }},
    {dial(29,0,479,205,"APD1 L AP DELAY"), Graph, Normal, {
        {72, PairShort300, {}, 2045},
        {86, PairShort300, {}, 3074},
    }},
    {dial(32,0,191,18,"AP2 R AP GAIN"), Graph, Normal, {
        {130, PairAllpass300, {}, -2},
        {138, PairAllpass300, {}, 1},
        {145, PairAllpass300, {}, -2},
        {152, PairAllpass300, {}, 1},
    }},
    {dial(31,0,479,226,"APD2 R AP DELAY"), Graph, Normal, {
        {125, PairShort300, {}, 45},
        {142, PairShort300, {}, 1074},
    }},
    {dial(37,0,29999,0,"DL3 L TO R DLY"), Graph, Normal, {
        {167, PairDelay300, {}, 1},
    }},
    {dial(38,0,198,99,"FB3 L TO R FBK"), Graph, Normal, {
        {169, PairFeedback300, {}},
    }},
    {dial(39,0,29999,0,"DL4 R TO L DLY"), Graph, Normal, {
        {110, PairDelay300, {}, 0},
    }},
    {dial(40,0,198,99,"FB4 R TO L FBK"), Graph, Normal, {
        {113, PairFeedback300, {}},
    }},
    {dial(41,0,29999,292,"LDL L OUT DELAY"), Graph, Normal, {
        {175, PairDelay300, {}, 1},
        {198, PairDelay300, {}, 1},
    }},
    {dial(43,0,127,0,"LPAN L OUT PAN"), Graph, Normal, {
        {178, PanRise300, {}},
        {203, PanFall300, {}},
    }},
    {dial(42,0,29999,540,"RDL R OUT DELAY"), Graph, Normal, {
        {184, PairDelay300, {}, 0},
        {207, PairDelay300, {}, 0},
    }},
    {dial(44,0,127,127,"RPAN R OUT PAN"), Graph, Normal, {
        {186, PanRise300, {}},
        {210, PanFall300, {}},
    }},
};

static constexpr PanelSpec panel={"300-125",38,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-125","13.6 CC:REV>DLY",300,48000,2,318,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio2_6_5, factory::layout300L_studio2_6_5Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
