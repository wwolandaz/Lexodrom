#pragma once
// 300L · 300-10 · 2.1 ROOMS
// Один пресет. Общая арифметика в algorithms/300L/studio0_0_0.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_0_0(Dsp &,uint32_t,int,int);
namespace p300_10 {

static constexpr Patch dsp{kernel_300L_studio0_0_0, "300L/studio0_0_0", R"DSP(300L · 2.1 ROOMS
48000 Гц · входов 2 · выходов 2 · 360 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ Вращение отводов SPIN / WANDER
Коды SIZE 27, SPIN 38, WANDER 71.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        33   RTM MID RT              Graph · Geometry300
  11       0 … 255       52   SHP SHAPE               Graph
  10       0 … 255      173   SPR SPREAD              Graph · Geometry300
   0       0 … 63        27   SIZ SIZE                Graph · Geometry300
   5       0 … 63        37   HFC HI CUT              Graph
   8       0 … 500        0   PDLY PRE DELAY          Graph · Geometry300
   4       0 … 9          5   BAS BASS MULT           Graph · Geometry300
   3       0 … 62         4   XOV CROSSOVER           Graph
   6       0 … 15         6   TDC TREBLE DECAY        Graph
   7       0 … 99        65   DIF DIFFUSION           Graph
   9       0 … 1          0   LNK SIZE LINK           Graph · Geometry300
  24       0 … 25        25   RLVL REVERB LEVEL       Graph
  20       0 … 48        38   SPN SPIN                Graph · Rate
  21       0 … 255       71   WAN WANDER              Graph · Depth
  25       0 … 25         0   SHLF SHELF              Graph
  12       0 … 500        5   DL1 DELAY 1             Graph
  13       0 … 15         4   LV1 DELAY 1 LVL         Graph
  14       0 … 500       10   DL2 DELAY 2             Graph
  15       0 … 15         5   LV2 DELAY 2 LVL         Graph
  16       0 … 1400      20   DL3 DELAY 3             Graph
  17       0 … 15         0   LV3 DELAY 3 LVL         Graph
  22       0 … 30        15   FB3 DELAY 3 FDBK        Graph
  18       0 … 1400      24   DL4 DELAY 4             Graph
  19       0 … 15         0   LV4 DELAY 4 LVL         Graph
  23       0 … 30        15   FB4 DELAY 4 FDBK        Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Одиночная схема. Реверберация залов и комнат.
Память · записей A = 18, B = 18. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z5 · сумма
   ├─ отвод p[337] · 1 ← B18 · p[348] · сумма
   │  ├─ отвод p[337] · 1 ← ↩ B18
   │  ├─ отвод p[261] · 2820 ← A11 · p[150] · сумма
   │  │  ├─ отвод p[122] · 214 ← A10 · p[134] · сумма
   │  │  │  ├─ отвод p[122] · 214 ← ↩ A10
   │  │  │  └─ отвод p[124] · 1 ← A12 · p[154] · сумма
   │  │  │     ├─ отвод p[142] · 70 ← ↩ A11
   │  │  │     └─ отвод p[144] · 0 ← см. A9
   │  │  └─ отвод p[124] · 1 ← см. A12
   │  ├─ отвод p[258] · 1072 ← см. A11
   │  ├─ отвод p[254] · 2873 ← A16 · p[216] · сумма
   │  │  ├─ отвод p[192] · 1083 ← A15 · p[202] · сумма
   │  │  │  ├─ отвод p[192] · 1083 ← ↩ A15
   │  │  │  ├─ отвод p[182] · 3159 ← A5 · p[66] · сумма
   │  │  │  │  ├─ отвод p[44] · 351 ← см. A4
   │  │  │  │  ├─ отвод p[26] · 213 ← см. A3
   │  │  │  │  └─ вход R
   │  │  │  ├─ отвод p[178] · 1 ← A17 · p[226] · сумма
   │  │  │  │  ├─ отвод p[164] · 3425 ← см. A8
   │  │  │  │  └─ отвод p[210] · 1 ← ↩ A17
   │  │  │  ├─ отвод p[162] · 3425 ← A8 · p[110] · сумма
   │  │  │  │  ├─ отвод p[84] · 612 ← см. A7
   │  │  │  │  ├─ отвод p[74] · 6370 ← см. A5
   │  │  │  │  ├─ отвод p[64] · 926 ← см. A5
   │  │  │  │  ├─ кадр −1 ← см. Z9
   │  │  │  │  └─ отвод p[78] · 1 ← см. A6
   │  │  │  └─ отвод p[186] · 1 ← A14 · p[194] · сумма
   │  │  │     ├─ отвод p[182] · 3159 ← см. A5
   │  │  │     ├─ отвод p[178] · 1 ← см. A17
   │  │  │     ├─ отвод p[162] · 3425 ← см. A8
   │  │  │     └─ отвод p[186] · 1 ← ↩ A14
   │  │  ├─ отвод p[182] · 3159 ← см. A5
   │  │  ├─ отвод p[178] · 1 ← см. A17
   │  │  ├─ отвод p[162] · 3425 ← см. A8
   │  │  └─ отвод p[186] · 1 ← см. A14
   │  ├─ отвод p[247] · 372 ← см. A15
   │  ├─ отвод p[240] · 65 ← см. A15
   │  ├─ отвод p[234] · 601 ← A7 · p[94] · сумма
   │  │  ├─ отвод p[84] · 612 ← ↩ A7
   │  │  ├─ отвод p[74] · 6370 ← см. A5
   │  │  ├─ отвод p[64] · 926 ← см. A5
   │  │  ├─ кадр −1 ← Z9
   │  │  │  └─ отвод p[309] · 3609 ← B13 · p[172] · сумма
   │  │  │     ├─ отвод p[143] · 90 ← см. B11
   │  │  │     └─ отвод p[147] · 0 ← см. B9
   │  │  └─ отвод p[78] · 1 ← A6 · p[86] · сумма
   │  │     ├─ отвод p[74] · 6370 ← см. A5
   │  │     ├─ отвод p[64] · 926 ← см. A5
   │  │     ├─ кадр −1 ← см. Z9
   │  │     └─ отвод p[78] · 1 ← ↩ A6
   │  ├─ отвод p[224] · 336 ← см. A7
   │  ├─ отвод p[298] · 3144 ← см. B13
   │  ├─ отвод p[294] · 1605 ← см. B13
   │  ├─ отвод p[290] · 27 ← B11 · p[152] · сумма
   │  │  ├─ отвод p[123] · 337 ← B10 · p[138] · сумма
   │  │  │  ├─ отвод p[123] · 337 ← ↩ B10
   │  │  │  └─ отвод p[127] · 1 ← B12 · p[158] · сумма
   │  │  │     ├─ отвод p[143] · 90 ← ↩ B11
   │  │  │     └─ отвод p[147] · 0 ← см. B9
   │  │  └─ отвод p[127] · 1 ← см. B12
   │  ├─ отвод p[283] · 614 ← B15 · p[206] · сумма
   │  │  ├─ отвод p[193] · 1073 ← ↩ B15
   │  │  ├─ отвод p[184] · 5225 ← B5 · p[70] · сумма
   │  │  │  ├─ отвод p[45] · 289 ← B4 · p[54] · сумма
   │  │  │  │  ├─ отвод p[45] · 289 ← ↩ B4
   │  │  │  │  ├─ отвод p[27] · 185 ← см. B3
   │  │  │  │  └─ вход L
   │  │  │  ├─ отвод p[27] · 185 ← B3 · p[40] · сумма
   │  │  │  │  ├─ отвод p[27] · 185 ← ↩ B3
   │  │  │  │  └─ вход L
   │  │  │  └─ вход L
   │  │  ├─ отвод p[180] · 1 ← B17 · p[230] · сумма
   │  │  │  ├─ отвод p[167] · 4062 ← B8 · p[112] · сумма
   │  │  │  │  ├─ отвод p[85] · 555 ← см. B7
   │  │  │  │  ├─ отвод p[76] · 8032 ← см. B5
   │  │  │  │  ├─ отвод p[65] · 1742 ← см. B5
   │  │  │  │  ├─ кадр −1 ← см. Z0
   │  │  │  │  └─ отвод p[80] · 1 ← см. B6
   │  │  │  └─ отвод p[211] · 1 ← ↩ B17
   │  │  ├─ отвод p[163] · 4062 ← см. B8
   │  │  └─ отвод p[188] · 1 ← B14 · p[198] · сумма
   │  │     ├─ отвод p[184] · 5225 ← см. B5
   │  │     ├─ отвод p[180] · 1 ← см. B17
   │  │     ├─ отвод p[163] · 4062 ← см. B8
   │  │     └─ отвод p[188] · 1 ← ↩ B14
   │  ├─ отвод p[276] · 255 ← см. B15
   │  ├─ отвод p[272] · 3929 ← см. B8
   │  ├─ отвод p[266] · 12 ← см. B8
   │  ├─ отвод p[260] · 205 ← B7 · p[98] · сумма
   │  │  ├─ отвод p[85] · 555 ← ↩ B7
   │  │  ├─ отвод p[76] · 8032 ← см. B5
   │  │  ├─ отвод p[65] · 1742 ← см. B5
   │  │  ├─ кадр −1 ← Z0
   │  │  │  └─ отвод p[308] · 3243 ← см. A11
   │  │  └─ отвод p[80] · 1 ← B6 · p[90] · сумма
   │  │     ├─ отвод p[76] · 8032 ← см. B5
   │  │     ├─ отвод p[65] · 1742 ← см. B5
   │  │     ├─ кадр −1 ← см. Z0
   │  │     └─ отвод p[80] · 1 ← ↩ B6
   │  └─ отвод p[326] · 481 ← см. B5
   ├─ отвод p[261] · 2820 ← см. A11
   ├─ отвод p[258] · 1072 ← см. A11
   ├─ отвод p[254] · 2873 ← см. A16
   ├─ отвод p[247] · 372 ← см. A15
   ├─ отвод p[240] · 65 ← см. A15
   ├─ отвод p[234] · 601 ← см. A7
   ├─ отвод p[224] · 336 ← см. A7
   ├─ отвод p[298] · 3144 ← см. B13
   ├─ отвод p[294] · 1605 ← см. B13
   ├─ отвод p[290] · 27 ← см. B11
   ├─ отвод p[283] · 614 ← см. B15
   ├─ отвод p[276] · 255 ← см. B15
   ├─ отвод p[272] · 3929 ← см. B8
   ├─ отвод p[266] · 12 ← см. B8
   ├─ отвод p[260] · 205 ← см. B7
   └─ отвод p[326] · 481 ← см. B5
Выход R
└─ кадр −1 ← Z2 · сумма
   ├─ отвод p[336] · 1 ← A18 · p[346] · сумма
   │  ├─ отвод p[336] · 1 ← ↩ A18
   │  ├─ отвод p[256] · 2445 ← см. B13
   │  ├─ отвод p[252] · 726 ← см. B13
   │  ├─ отвод p[248] · 2651 ← B16 · p[218] · сумма
   │  │  ├─ отвод p[193] · 1073 ← см. B15
   │  │  ├─ отвод p[184] · 5225 ← см. B5
   │  │  ├─ отвод p[180] · 1 ← см. B17
   │  │  ├─ отвод p[163] · 4062 ← см. B8
   │  │  └─ отвод p[188] · 1 ← см. B14
   │  ├─ отвод p[245] · 1192 ← см. B16
   │  ├─ отвод p[241] · 365 ← см. B15
   │  ├─ отвод p[235] · 211 ← см. B8
   │  ├─ отвод p[225] · 412 ← см. B7
   │  ├─ отвод p[296] · 3243 ← см. A11
   │  ├─ отвод p[292] · 1970 ← см. A11
   │  ├─ отвод p[288] · 51 ← см. A10
   │  ├─ отвод p[284] · 1843 ← см. A16
   │  ├─ отвод p[281] · 1035 ← см. A15
   │  ├─ отвод p[277] · 2922 ← см. A8
   │  ├─ отвод p[271] · 456 ← см. A7
   │  ├─ отвод p[265] · 154 ← см. A7
   │  └─ отвод p[324] · 960 ← см. A5
   ├─ отвод p[256] · 2445 ← см. B13
   ├─ отвод p[252] · 726 ← см. B13
   ├─ отвод p[248] · 2651 ← см. B16
   ├─ отвод p[245] · 1192 ← см. B16
   ├─ отвод p[241] · 365 ← см. B15
   ├─ отвод p[235] · 211 ← см. B8
   ├─ отвод p[225] · 412 ← см. B7
   ├─ отвод p[296] · 3243 ← см. A11
   ├─ отвод p[292] · 1970 ← см. A11
   ├─ отвод p[288] · 51 ← см. A10
   ├─ отвод p[284] · 1843 ← см. A16
   ├─ отвод p[281] · 1035 ← см. A15
   ├─ отвод p[277] · 2922 ← см. A8
   ├─ отвод p[271] · 456 ← см. A7
   ├─ отвод p[265] · 154 ← см. A7
   └─ отвод p[324] · 960 ← см. A5
Ветвь A9 · p[130]
├─ отвод p[118] · 1 ← см. A5
└─ отвод p[102] · 2954 ← см. A16
Ветвь A4 · p[50]
├─ отвод p[44] · 351 ← ↩ A4
├─ отвод p[26] · 213 ← A3 · p[36] · сумма
│  ├─ отвод p[26] · 213 ← ↩ A3
│  └─ вход R
└─ вход R
Ветвь B9 · p[132]
├─ отвод p[120] · 341 ← см. B5
└─ отвод p[103] · 2964 ← см. B16
)DSP"};

// Источники движения и их начальное состояние.
// Four rotating pairs per channel. SIZE, SPIN and WANDER at recall.
static constexpr Spin300Spec motion={true,27,38,71};
static constexpr Model movement={"300-10",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,nullptr,nullptr,&motion};

// Geometry300 uses src/control/room300.cpp and the current panel positions.
// Each remaining control owns its graph edges and calibration points.
// Key, minimum, maximum, initial, label, mapped, role.
// Each edge lists its law and (panel position, coefficient) pairs.

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,63,33,"RTM MID RT"), Graph, Geometry300, {}},
    {dial(11,0,255,52,"SHP SHAPE"), Graph, Normal, {
        {68, ShapeMiddle300, {}},
        {72, ShapeMiddle300, {}},
        {75, ShapeLate300, {}},
        {77, ShapeLate300, {}},
        {119, ShapeFront300, {}},
        {121, ShapeFront300, {}},
        {183, ShapeRear300, {}},
        {185, ShapeRear300, {}},
        {305, ShapeDirect300, {}},
        {307, ShapeDirect300, {}},
    }},
    {dial(10,0,255,173,"SPR SPREAD"), Graph, Geometry300, {}},
    {dial(0,0,63,27,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(5,0,63,37,"HFC HI CUT"), Graph, Normal, {
        {332, CutByte300, {}},
        {333, CutUnity300, {}},
        {334, CutByte300, {}},
        {335, CutUnity300, {}},
        {338, CutReturn300, {}},
        {340, CutReturn300, {}},
    }},
    {dial(8,0,500,0,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(4,0,9,5,"BAS BASS MULT"), Graph, Geometry300, {}},
    {dial(3,0,62,4,"XOV CROSSOVER"), Graph, Normal, {
        {212, HallXoverReturn300, {}},
        {214, HallXoverReturn300, {}},
        {220, HallXoverGain300, {}},
        {222, HallXoverGain300, {}},
    }},
    {dial(6,0,15,6,"TDC TREBLE DECAY"), Graph, Normal, {
        {79, TrebleHistory300, {}},
        {81, TrebleHistory300, {}},
        {82, TrebleInput300, {}},
        {83, TrebleInput300, {}},
        {187, TrebleHistory300, {}},
        {189, TrebleHistory300, {}},
        {190, TrebleInput300, {}},
        {191, TrebleInput300, {}},
    }},
    {dial(7,0,99,65,"DIF DIFFUSION"), Graph, Normal, {
        {30, DiffuseHalf, {}},
        {34, DiffuseHalf, {}},
        {38, DiffuseFull, {}},
        {42, DiffuseFull, {}},
        {46, DiffuseHalf, {}},
        {48, DiffuseHalf, {}},
        {52, DiffuseFull, {}},
        {56, DiffuseFull, {}},
    }},
    {dial(9,0,1,0,"LNK SIZE LINK"), Graph, Geometry300, {}},
    {dial(24,0,25,25,"RLVL REVERB LEVEL"), Graph, Normal, {}}, // Spin300::volume
    {dial(20,0,48,38,"SPN SPIN"), Graph, Rate, {}},
    {dial(21,0,255,71,"WAN WANDER"), Graph, Depth, {}},
    {dial(25,0,25,0,"SHLF SHELF"), Graph, Normal, {
        {343, Shelf300, {}},
        {345, Shelf300, {}},
    }},
    {dial(12,0,500,5,"DL1 DELAY 1"), Graph, Normal, {
        {326, HallShort300, {}, 1},
    }},
    {dial(13,0,15,4,"LV1 DELAY 1 LVL"), Graph, Normal, {
        {327, HallLevel300, {}},
    }},
    {dial(14,0,500,10,"DL2 DELAY 2"), Graph, Normal, {
        {324, HallShort300, {}, 0},
    }},
    {dial(15,0,15,5,"LV2 DELAY 2 LVL"), Graph, Normal, {
        {325, HallLevel300, {}},
    }},
    {dial(16,0,1400,20,"DL3 DELAY 3"), Graph, Normal, {
        {15, HallLong300, {}, 1},
        {322, HallLong300, {}, 0},
    }},
    {dial(17,0,15,0,"LV3 DELAY 3 LVL"), Graph, Normal, {
        {323, HallLevel300, {}},
    }},
    {dial(22,0,30,15,"FB3 DELAY 3 FDBK"), Graph, Normal, {
        {22, HallReturn300, {}},
    }},
    {dial(18,0,1400,24,"DL4 DELAY 4"), Graph, Normal, {
        {14, HallLong300, {}, 1},
        {320, HallLong300, {}, 0},
    }},
    {dial(19,0,15,0,"LV4 DELAY 4 LVL"), Graph, Normal, {
        {321, HallLevel300, {}},
    }},
    {dial(23,0,30,15,"FB4 DELAY 4 FDBK"), Graph, Normal, {
        {18, HallReturn300, {}},
    }},
};

static constexpr PanelSpec panel={"300-10",25,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-10","2.1 ROOMS",300,48000,2,360,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_0_0, factory::layout300L_studio0_0_0Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
