#pragma once
// 300L · 300-101 · 11.2 DM:REV/DLY
// Один пресет. Общая арифметика в algorithms/300L/studio1_6_5.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_6_5(Dsp &,uint32_t,int,int);
namespace p300_101 {

static constexpr Patch dsp{kernel_300L_studio1_6_5, "300L/studio1_6_5", R"DSP(300L · 11.2 DM:REV/DLY
48000 Гц · входов 2 · выходов 2 · 318 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
├─ Пошаговое изменение отводов
└─ Общий источник → две головки Q8
LFO · код скорости 6, смещения (0,266), глубины (0,-54000).
Развёрток · 1.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 63        46   RTM MID RT              Graph · StudioRT
   2       0 … 9          5   BAS BASS RT             Graph · PairBass
   1       0 … 62         6   XOV BASS XOVER          Graph
   0       0 … 111       36   SIZ SIZE                Graph · PairSize
   3       0 … 15         7   TDC TREBLE DECAY        Graph
   4       0 … 500       12   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        97   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        50   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255       26   SHP SHAPE               Graph
   7       0 … 255      155   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  52       0 … 127        0   BAL Input balance       Graph · DualInput
  58       0 … 25        25   LVL Input level         Graph · DualInput
  56       0 … 127      127   MIX Effect mix          Graph
  60       0 … 249        6   RATE LFO RATE           Graph · Rate
  24       0 … 959      266   FDL FLANGE DELAY        Graph · Flange
  25       0 … 959       82   FBD L BASE DELAY        Graph
  26       0 … 959      248   FBD R BASE DELAY        Graph
  27       0 … 198        0   LFG L FLNG GAIN         Graph
  28       0 … 198      198   RFG R FLNG GAIN         Graph
  33       0 … 29999   4216   DL1 LEFT DELAY          Graph
  34       0 … 198      122   FB1 LEFT FBK            Graph
  35       0 … 29999   4040   DL2 RIGHT DELAY         Graph
  36       0 … 198      128   FB2 RIGHT FBK           Graph
  30       0 … 191      164   AP1 L AP GAIN           Graph
  29       0 … 479      289   APD1 L AP DELAY         Graph
  32       0 … 191      152   AP2 R AP GAIN           Graph
  31       0 … 479      368   APD2 R AP DELAY         Graph
  37       0 … 29999   1645   DL3 L TO R DLY          Graph
  38       0 … 198      117   FB3 L TO R FBK          Graph
  39       0 … 29999   1433   DL4 R TO L DLY          Graph
  40       0 … 198      125   FB4 R TO L FBK          Graph
  41       0 … 29999    201   LDL L OUT DELAY         Graph
  43       0 … 127        0   LPAN L OUT PAN          Graph
  42       0 … 29999    136   RDL R OUT DELAY         Graph
  44       0 … 127      127   RPAN R OUT PAN          Graph
  53       0 … 127      127   BAL Input balance       Graph · DualInput
  59       0 … 25        25   LVL Input level         Graph · DualInput
  57       0 … 127      127   MIX Effect mix          Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Двойная схема DM. Реверберация в первой секции.
Память · записей A = 18, B = 10. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z0 · сумма
   ├─ отвод p[265] · 945 ← A18 · p[188] · сумма
   │  ├─ отвод p[168] · 1391 ← A17 · p[180] · сумма
   │  │  ├─ отвод p[168] · 1391 ← ↩ A17
   │  │  └─ отвод p[165] · 2028 ← A16 · p[171] · сумма
   │  │     ├─ отвод p[147] · 735 ← A15 · p[157] · сумма
   │  │     │  ├─ отвод p[147] · 735 ← ↩ A15
   │  │     │  ├─ отвод p[143] · 1153 ← см. A3
   │  │     │  └─ отвод p[140] · 2779 ← см. A13
   │  │     ├─ отвод p[143] · 1153 ← A3 · p[43] · сумма
   │  │     │  ├─ отвод p[19] · 241 ← см. A2
   │  │     │  ├─ отвод p[4] · 146 ← см. A1
   │  │     │  ├─ кадр −1 ← см. Z9
   │  │     │  └─ кадр −1 ← см. Z4
   │  │     └─ отвод p[140] · 2779 ← A13 · p[148] · сумма
   │  │        ├─ отвод p[124] · 874 ← см. A12
   │  │        ├─ отвод p[111] · 1440 ← см. A10
   │  │        └─ отвод p[101] · 1 ← см. A11
   │  └─ отвод p[165] · 2028 ← см. A16
   ├─ отвод p[262] · 1059 ← см. A17
   ├─ отвод p[259] · 1475 ← см. A16
   ├─ отвод p[256] · 481 ← см. A15
   ├─ отвод p[253] · 1284 ← см. A13
   ├─ отвод p[250] · 69 ← см. A13
   ├─ отвод p[247] · 1252 ← A10 · p[115] · сумма
   │  ├─ отвод p[93] · 926 ← A9 · p[106] · сумма
   │  │  ├─ отвод p[93] · 926 ← ↩ A9
   │  │  ├─ отвод p[91] · 2031 ← см. A3
   │  │  └─ отвод p[87] · 2021 ← A8 · p[96] · сумма
   │  │     ├─ отвод p[73] · 741 ← A7 · p[82] · сумма
   │  │     │  ├─ отвод p[73] · 741 ← ↩ A7
   │  │     │  ├─ отвод p[48] · 1 ← см. A6
   │  │     │  └─ отвод p[56] · 2344 ← см. A5
   │  │     ├─ отвод p[48] · 1 ← A6 · p[69] · сумма
   │  │     │  ├─ отвод p[48] · 1 ← ↩ A6
   │  │     │  └─ отвод p[56] · 2344 ← см. A5
   │  │     └─ отвод p[56] · 2344 ← A5 · p[60] · сумма
   │  │        ├─ отвод p[40] · 419 ← см. A4
   │  │        ├─ отвод p[37] · 1371 ← см. A18
   │  │        └─ отвод p[31] · 2745 ← см. A3
   │  ├─ отвод p[91] · 2031 ← см. A3
   │  └─ отвод p[87] · 2021 ← см. A8
   ├─ отвод p[244] · 631 ← см. A9
   ├─ отвод p[241] · 1647 ← см. A8
   ├─ отвод p[238] · 247 ← см. A8
   ├─ отвод p[235] · 2038 ← см. A5
   ├─ отвод p[230] · 631 ← см. A5
   ├─ отвод p[227] · 152 ← см. A18
   ├─ отвод p[224] · 682 ← см. A17
   ├─ отвод p[221] · 936 ← см. A16
   ├─ отвод p[218] · 74 ← см. A16
   ├─ отвод p[215] · 1882 ← см. A13
   ├─ отвод p[212] · 992 ← см. A13
   ├─ отвод p[208] · 192 ← A12 · p[132] · сумма
   │  ├─ отвод p[124] · 874 ← ↩ A12
   │  ├─ отвод p[111] · 1440 ← см. A10
   │  └─ отвод p[101] · 1 ← A11 · p[126] · сумма
   │     ├─ отвод p[111] · 1440 ← см. A10
   │     └─ отвод p[101] · 1 ← ↩ A11
   ├─ отвод p[205] · 319 ← см. A10
   ├─ отвод p[199] · 198 ← см. A9
   ├─ отвод p[196] · 871 ← см. A8
   ├─ отвод p[193] · 1976 ← см. A5
   └─ отвод p[185] · 403 ← см. A5
Выход R
└─ кадр −1 ← Z11 · сумма
   ├─ отвод p[198] · 805 ← B6 · p[120] · сумма
   │  ├─ отвод p[110] · 5733 ← B9 · p[176] · сумма
   │  │  ├─ отвод p[167] · 6581 ← ↩ B6
   │  │  ├─ отвод p[156] · 0 ← B2 · p[33] · сумма
   │  │  │  ├─ отвод p[11] · 2 ← B1 · p[5]
   │  │  │  │  └─ кадр −1 ← см. Z8
   │  │  │  ├─ отвод p[3] · 1 ← см. B1
   │  │  │  └─ отвод p[18] · 249 ← см. B1
   │  │  ├─ отвод p[142] · 442 ← B8 · p[161] · сумма
   │  │  │  ├─ отвод p[142] · 442 ← ↩ B8
   │  │  │  ├─ отвод p[125] · 413 ← B7 · p[136] · сумма
   │  │  │  │  ├─ отвод p[125] · 413 ← ↩ B7
   │  │  │  │  └─ отвод p[118] · 16161 ← ↩ B9
   │  │  │  └─ отвод p[118] · 16161 ← ↩ B9
   │  │  ├─ отвод p[125] · 413 ← см. B7
   │  │  └─ отвод p[118] · 16161 ← ↩ B9
   │  ├─ отвод p[100] · 0 ← B3 · p[65] · сумма
   │  │  ├─ отвод p[39] · 2 ← B10 · p[201]
   │  │  │  └─ кадр −1 ← Z10
   │  │  │     └─ вход R
   │  │  ├─ отвод p[30] · 1 ← см. B10
   │  │  └─ отвод p[47] · 83 ← см. B10
   │  ├─ отвод p[86] · 363 ← B5 · p[102] · сумма
   │  │  ├─ отвод p[86] · 363 ← ↩ B5
   │  │  ├─ отвод p[72] · 334 ← B4 · p[78] · сумма
   │  │  │  ├─ отвод p[72] · 334 ← ↩ B4
   │  │  │  └─ отвод p[63] · 16865 ← ↩ B6
   │  │  └─ отвод p[63] · 16865 ← ↩ B6
   │  ├─ отвод p[72] · 334 ← см. B4
   │  └─ отвод p[63] · 16865 ← ↩ B6
   └─ отвод p[184] · 545 ← см. B9
Ветвь A2 · p[26]
├─ отвод p[19] · 241 ← ↩ A2
├─ отвод p[4] · 146 ← A1 · p[14] · сумма
│  ├─ отвод p[4] · 146 ← ↩ A1
│  ├─ кадр −1 ← Z9
│  │  └─ вход L
│  └─ кадр −1 ← Z4
│     └─ вход L
├─ кадр −1 ← см. Z9
└─ кадр −1 ← см. Z4
Ветвь A4 · p[51]
├─ отвод p[40] · 419 ← ↩ A4
├─ отвод p[37] · 1371 ← см. A18
└─ отвод p[31] · 2745 ← см. A3
Ветвь Z8
└─ вход R
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Sweep sweep[]={
    {144,23,6,{{45,53},{76,84},{98,108},{128,134},{150,159},{173,182}}}
};
static constexpr Osc300Spec lfo={false,6,{0,266},{0,-54000},-1,{},{},
                                 Envelope300::Off,0,238,false,true};
static constexpr Model movement={"300-101",nullptr,0,sweep,1,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,&lfo};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,63,46,"RTM MID RT"), Graph, StudioRT, {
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
    {dial(0,0,111,36,"SIZ SIZE"), Graph, PairSize, {}, {}, &reverbDelay},
    {dial(3,0,15,7,"TDC TREBLE DECAY"), Graph, Normal, {
        {117, TrebleHistory300, {}},
        {119, TrebleInput300, {}},
    }},
    {dial(4,0,500,12,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,97,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,50,"DIF DIFFUSION"), Graph, Diffusion, {
        {9, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {28, DiffuseFull, {}},
    }},
    {dial(8,0,255,26,"SHP SHAPE"), Graph, Normal, {
        {32, ShapeRise300, {}},
        {92, ShapeStep300, {}},
        {144, ShapeFall300, {}},
    }},
    {dial(7,0,255,155,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 278},
    {dial(58,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 278},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {302, DryByte300, {}},
        {303, DryUnity300, {}},
        {308, WetGain300, {}},
    }},
    {dial(60,0,249,6,"RATE LFO RATE"), Graph, Rate, {}},
    {dial(24,0,959,266,"FDL FLANGE DELAY"), Graph, Flange, {}},
    {dial(25,0,959,82,"FBD L BASE DELAY"), Graph, Normal, {
        {47, PairShort300, {}, 5966},
    }},
    {dial(26,0,959,248,"FBD R BASE DELAY"), Graph, Normal, {
        {18, PairShort300, {}, 5001},
    }},
    {dial(27,0,198,0,"LFG L FLNG GAIN"), Graph, Normal, {
        {49, PairFeedback300, {}},
    }},
    {dial(28,0,198,198,"RFG R FLNG GAIN"), Graph, Normal, {
        {20, PairFeedback300, {}},
    }},
    {dial(33,0,29999,4216,"DL1 LEFT DELAY"), Graph, Normal, {
        {63, PairDelay300, {}, 1},
    }},
    {dial(34,0,198,122,"FB1 LEFT FBK"), Graph, Normal, {
        {67, PairFeedback300, {}},
    }},
    {dial(35,0,29999,4040,"DL2 RIGHT DELAY"), Graph, Normal, {
        {118, PairDelay300, {}, 0},
    }},
    {dial(36,0,198,128,"FB2 RIGHT FBK"), Graph, Normal, {
        {122, PairFeedback300, {}},
    }},
    {dial(30,0,191,164,"AP1 L AP GAIN"), Graph, Normal, {
        {74, PairAllpass300, {}, 2},
        {80, PairAllpass300, {}, -1},
        {89, PairAllpass300, {}, 2},
        {94, PairAllpass300, {}, -1},
    }},
    {dial(29,0,479,289,"APD1 L AP DELAY"), Graph, Normal, {
        {72, PairShort300, {}, 2045},
        {86, PairShort300, {}, 3074},
    }},
    {dial(32,0,191,152,"AP2 R AP GAIN"), Graph, Normal, {
        {130, PairAllpass300, {}, -2},
        {138, PairAllpass300, {}, 1},
        {145, PairAllpass300, {}, -2},
        {152, PairAllpass300, {}, 1},
    }},
    {dial(31,0,479,368,"APD2 R AP DELAY"), Graph, Normal, {
        {125, PairShort300, {}, 45},
        {142, PairShort300, {}, 1074},
    }},
    {dial(37,0,29999,1645,"DL3 L TO R DLY"), Graph, Normal, {
        {167, PairDelay300, {}, 1},
    }},
    {dial(38,0,198,117,"FB3 L TO R FBK"), Graph, Normal, {
        {169, PairFeedback300, {}},
    }},
    {dial(39,0,29999,1433,"DL4 R TO L DLY"), Graph, Normal, {
        {110, PairDelay300, {}, 0},
    }},
    {dial(40,0,198,125,"FB4 R TO L FBK"), Graph, Normal, {
        {113, PairFeedback300, {}},
    }},
    {dial(41,0,29999,201,"LDL L OUT DELAY"), Graph, Normal, {
        {175, PairDelay300, {}, 1},
        {198, PairDelay300, {}, 1},
    }},
    {dial(43,0,127,0,"LPAN L OUT PAN"), Graph, Normal, {
        {178, PanRise300, {}},
        {203, PanFall300, {}},
    }},
    {dial(42,0,29999,136,"RDL R OUT DELAY"), Graph, Normal, {
        {184, PairDelay300, {}, 0},
        {207, PairDelay300, {}, 0},
    }},
    {dial(44,0,127,127,"RPAN R OUT PAN"), Graph, Normal, {
        {186, PanRise300, {}},
        {210, PanFall300, {}},
    }},
    {dial(53,0,127,127,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 278},
    {dial(59,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 278},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {304, DryByte300, {}},
        {305, DryUnity300, {}},
        {310, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-101",39,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-101","11.2 DM:REV/DLY",300,48000,2,318,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout300L_studio1_6_5, {}, {
    {3, 5001}, {11, 5002}, {24, -1}, {30, 5966}, {39, 5967}, {45, 72},
    {53, -144}, {58, -1}, {76, 72}, {84, -144}, {98, 72}, {108, -144},
    {128, 72}, {134, -144}, {150, 72}, {159, -144}, {173, 72}, {182, -144},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
