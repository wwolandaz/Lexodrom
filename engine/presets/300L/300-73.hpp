#pragma once
// 300L · 300-73 · 8.4 PERC PLATE
// Один пресет. Общая арифметика в algorithms/300L/studio0_2_2.cpp.
#include "factory_defaults.hpp"
#include "plate300.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_2_2(Dsp &,uint32_t,int,int);
namespace p300_73 {

static constexpr Patch dsp{kernel_300L_studio0_2_2, "300L/studio0_2_2", R"DSP(300L · 8.4 PERC PLATE
48000 Гц · входов 2 · выходов 2 · 343 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ RANDOMNESS меняет период двух развёрток. При нуле движение остановлено.
   Первая линия 112/120 → 148/154 → 182/190, вторая 116/124 → 150/158.
   Второй вес проходит от −128 до +128, первый равен −½ второго с усечением к нулю.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        44   RTM MID RT              Graph · StudioRT
  11       0 … 255       15   SHP SHAPE               Graph
  10       0 … 255       73   SPR SPREAD              Graph · Geometry300
   0       0 … 63        25   SIZ SIZE                Graph · Geometry300
   5       0 … 63        49   HFC HI CUT              Graph
   8       0 … 500        0   PDLY PRE DELAY          Graph · Geometry300
   4       0 … 7          3   BAS BASS MULT           Graph · PlateDecay300
   3       0 … 62        11   XOV CROSSOVER           Graph
   6       0 … 15        12   TDC TREBLE DECAY        Graph
   7       0 … 99        60   DIF DIFFUSION           Graph · Diffusion
   9       0 … 1          0   LNK SIZE LINK           Graph · PlateDecay300
  28       0 … 25        25   RLVL REVERB LEVEL       Graph
  29       0 … 99        80   RAN RANDOMNESS          Graph · PlateRandomness300
  12       0 … 1000      45   DL1 DELAY 1             Graph
  13       0 … 30        15   FB1 FEEDBACK 1          Graph
  14       0 … 1000      46   DL2 DELAY 2             Graph
  15       0 … 30        15   FB2 FEEDBACK 2          Graph
  16       0 … 500        9   DL3 DELAY 3             Graph
  17       0 … 15        10   LV3 DELAY 3 LVL         Graph
  18       0 … 500        4   DL4 DELAY 4             Graph
  19       0 … 15        10   LV4 DELAY 4 LVL         Graph
  20       0 … 1400       4   DL5 DELAY 5             Graph
  21       0 … 15         0   LV5 DELAY 5 LVL         Graph
  22       0 … 30        15   FB5 DELAY 5 FDBK        Graph
  23       0 … 1400       8   DL6 DELAY 6             Graph
  24       0 … 15         0   LV6 DELAY 6 LVL         Graph
  25       0 … 30        15   FB6 DELAY 6 FDBK        Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Одиночная схема. Пластины.
Память · записей A = 15, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z5 · сумма
   ├─ отвод p[323] · 1 ← B16 · p[333] · сумма
   │  ├─ отвод p[323] · 1 ← ↩ B16
   │  ├─ отвод p[271] · 1 ← B6 · p[93] · сумма
   │  │  ├─ отвод p[67] · 207 ← B5 · p[76] · сумма
   │  │  │  ├─ отвод p[67] · 207 ← ↩ B5
   │  │  │  ├─ отвод p[53] · 121 ← B4 · p[62] · сумма
   │  │  │  │  ├─ отвод p[53] · 121 ← ↩ B4
   │  │  │  │  ├─ отвод p[39] · 36 ← см. B3
   │  │  │  │  └─ вход L
   │  │  │  ├─ отвод p[39] · 36 ← B3 · p[48] · сумма
   │  │  │  │  ├─ отвод p[39] · 36 ← ↩ B3
   │  │  │  │  └─ вход L
   │  │  │  └─ вход L
   │  │  ├─ отвод p[53] · 121 ← см. B4
   │  │  ├─ отвод p[39] · 36 ← см. B3
   │  │  └─ вход L
   │  ├─ отвод p[256] · 860 ← A11 · p[166] · сумма
   │  │  ├─ отвод p[146] · 1750 ← A10 · p[152] · сумма
   │  │  │  ├─ отвод p[146] · 1750 ← ↩ A10
   │  │  │  ├─ отвод p[142] · 1 ← A6 · p[90] · сумма
   │  │  │  │  ├─ отвод p[66] · 157 ← см. A5
   │  │  │  │  ├─ отвод p[52] · 103 ← см. A4
   │  │  │  │  ├─ отвод p[38] · 58 ← см. A3
   │  │  │  │  └─ вход R
   │  │  │  └─ отвод p[126] · 2781 ← A13 · p[201] · сумма
   │  │  │     ├─ отвод p[179] · 1044 ← см. A12
   │  │  │     └─ отвод p[160] · 3326 ← см. A9
   │  │  ├─ отвод p[142] · 1 ← см. A6
   │  │  └─ отвод p[126] · 2781 ← см. A13
   │  ├─ отвод p[253] · 1327 ← см. A10
   │  ├─ отвод p[248] · 2736 ← см. A13
   │  ├─ отвод p[243] · 1507 ← см. A13
   │  ├─ отвод p[240] · 135 ← см. A13
   │  ├─ отвод p[234] · 3245 ← A9 · p[134] · сумма
   │  │  ├─ отвод p[110] · 499 ← A8 · p[118] · сумма
   │  │  │  ├─ отвод p[110] · 499 ← ↩ A8
   │  │  │  ├─ отвод p[96] · 505 ← см. A6
   │  │  │  ├─ кадр −1 ← Z7 · сумма
   │  │  │  │  ├─ отвод p[294] · 1 ← см. B15
   │  │  │  │  ├─ отвод p[278] · 1836 ← см. B12
   │  │  │  │  └─ отвод p[275] · 1836 ← см. B12
   │  │  │  └─ отвод p[86] · 1 ← A7 · p[98] · сумма
   │  │  │     ├─ кадр −1 ← см. Z7
   │  │  │     └─ отвод p[86] · 1 ← ↩ A7
   │  │  ├─ отвод p[96] · 505 ← см. A6
   │  │  ├─ кадр −1 ← см. Z7
   │  │  └─ отвод p[86] · 1 ← см. A7
   │  ├─ отвод p[232] · 1949 ← см. A9
   │  ├─ отвод p[228] · 869 ← см. A9
   │  ├─ отвод p[222] · 1161 ← B12 · p[168] · сумма
   │  │  ├─ отвод p[147] · 1984 ← B11 · p[156] · сумма
   │  │  │  ├─ отвод p[147] · 1984 ← ↩ B11
   │  │  │  ├─ отвод p[144] · 186 ← см. B6
   │  │  │  └─ отвод p[127] · 3829 ← B10 · p[136] · сумма
   │  │  │     ├─ отвод p[111] · 549 ← см. B9
   │  │  │     ├─ отвод p[97] · 951 ← см. B6
   │  │  │     ├─ кадр −1 ← см. Z0
   │  │  │     └─ отвод p[88] · 1 ← см. B8
   │  │  ├─ отвод p[144] · 186 ← см. B6
   │  │  └─ отвод p[127] · 3829 ← см. B10
   │  ├─ отвод p[219] · 1899 ← см. B11
   │  ├─ отвод p[215] · 738 ← см. B11
   │  ├─ отвод p[212] · 3087 ← см. B10
   │  ├─ отвод p[208] · 1845 ← см. B10
   │  ├─ отвод p[206] · 742 ← см. B10
   │  └─ отвод p[310] · 865 ← см. B6
   ├─ отвод p[271] · 1 ← см. B6
   ├─ отвод p[256] · 860 ← см. A11
   ├─ отвод p[253] · 1327 ← см. A10
   ├─ отвод p[248] · 2736 ← см. A13
   ├─ отвод p[243] · 1507 ← см. A13
   ├─ отвод p[240] · 135 ← см. A13
   ├─ отвод p[234] · 3245 ← см. A9
   ├─ отвод p[232] · 1949 ← см. A9
   ├─ отвод p[228] · 869 ← см. A9
   ├─ отвод p[222] · 1161 ← см. B12
   ├─ отвод p[219] · 1899 ← см. B11
   ├─ отвод p[215] · 738 ← см. B11
   ├─ отвод p[212] · 3087 ← см. B10
   ├─ отвод p[208] · 1845 ← см. B10
   ├─ отвод p[206] · 742 ← см. B10
   └─ отвод p[310] · 865 ← см. B6
Выход R
└─ кадр −1 ← Z2 · сумма
   ├─ отвод p[318] · 1 ← A15 · p[328] · сумма
   │  ├─ отвод p[318] · 1 ← ↩ A15
   │  ├─ отвод p[298] · 1 ← см. A6
   │  ├─ отвод p[195] · 1769 ← см. B12
   │  ├─ отвод p[192] · 473 ← см. B12
   │  ├─ отвод p[186] · 1242 ← см. B11
   │  ├─ отвод p[184] · 3784 ← см. B10
   │  ├─ отвод p[180] · 2628 ← см. B10
   │  ├─ отвод p[177] · 1381 ← см. B10
   │  ├─ отвод p[173] · 450 ← B9 · p[122] · сумма
   │  │  ├─ отвод p[111] · 549 ← ↩ B9
   │  │  ├─ отвод p[97] · 951 ← см. B6
   │  │  ├─ кадр −1 ← Z0 · сумма
   │  │  │  ├─ отвод p[214] · 1 ← A14 · p[224] · сумма
   │  │  │  │  ├─ отвод p[214] · 1 ← ↩ A14
   │  │  │  │  └─ отвод p[197] · 2075 ← см. A11
   │  │  │  ├─ отвод p[197] · 2075 ← см. A11
   │  │  │  └─ отвод p[194] · 2075 ← см. A11
   │  │  └─ отвод p[88] · 1 ← B8 · p[114] · сумма
   │  │     ├─ отвод p[97] · 951 ← см. B6
   │  │     ├─ кадр −1 ← см. Z0
   │  │     └─ отвод p[88] · 1 ← ↩ B8
   │  ├─ отвод p[289] · 1463 ← см. A11
   │  ├─ отвод p[287] · 167 ← см. A11
   │  ├─ отвод p[283] · 531 ← см. A10
   │  ├─ отвод p[281] · 2182 ← см. A13
   │  ├─ отвод p[276] · 792 ← см. A13
   │  ├─ отвод p[273] · 526 ← A12 · p[188] · сумма
   │  │  ├─ отвод p[179] · 1044 ← ↩ A12
   │  │  └─ отвод p[160] · 3326 ← см. A9
   │  ├─ отвод p[269] · 2664 ← см. A9
   │  ├─ отвод p[266] · 1436 ← см. A9
   │  ├─ отвод p[263] · 212 ← см. A9
   │  └─ отвод p[306] · 384 ← см. A6
   ├─ отвод p[298] · 1 ← см. A6
   ├─ отвод p[195] · 1769 ← см. B12
   ├─ отвод p[192] · 473 ← см. B12
   ├─ отвод p[186] · 1242 ← см. B11
   ├─ отвод p[184] · 3784 ← см. B10
   ├─ отвод p[180] · 2628 ← см. B10
   ├─ отвод p[177] · 1381 ← см. B10
   ├─ отвод p[173] · 450 ← см. B9
   ├─ отвод p[289] · 1463 ← см. A11
   ├─ отвод p[287] · 167 ← см. A11
   ├─ отвод p[283] · 531 ← см. A10
   ├─ отвод p[281] · 2182 ← см. A13
   ├─ отвод p[276] · 792 ← см. A13
   ├─ отвод p[273] · 526 ← см. A12
   ├─ отвод p[269] · 2664 ← см. A9
   ├─ отвод p[266] · 1436 ← см. A9
   ├─ отвод p[263] · 212 ← см. A9
   └─ отвод p[306] · 384 ← см. A6
Ветвь A5 · p[72]
├─ отвод p[66] · 157 ← ↩ A5
├─ отвод p[52] · 103 ← A4 · p[58] · сумма
│  ├─ отвод p[52] · 103 ← ↩ A4
│  ├─ отвод p[38] · 58 ← A3 · p[44] · сумма
│  │  ├─ отвод p[38] · 58 ← ↩ A3
│  │  └─ вход R
│  └─ вход R
├─ отвод p[38] · 58 ← см. A3
└─ вход R
Ветвь B15 · p[303]
├─ отвод p[294] · 1 ← ↩ B15
└─ отвод p[278] · 1836 ← см. B12
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr int interval=plate300::period(80);
static constexpr Sweep sweep[]={
    {128,interval,3,{{112,120},{148,154},{182,190}}},
    {128,interval,2,{{116,124},{150,158}}}
};
static constexpr Model movement={"300-73",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,63,44,"RTM MID RT"), Graph, StudioRT, {}},
    {dial(11,0,255,15,"SHP SHAPE"), Graph, Normal, {
        {100, ShapeMiddle300, {}},
        {104, ShapeMiddle300, {}},
        {107, ShapeLate300, {}},
        {109, ShapeLate300, {}},
        {143, ShapeFront300, {}},
        {145, ShapeFront300, {}},
        {176, ShapeRear300, {}},
        {272, ShapeDirect300, {}},
        {299, ShapeDirect300, {}},
    }},
    {dial(10,0,255,73,"SPR SPREAD"), Graph, Geometry300, {}},
    {dial(0,0,63,25,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(5,0,63,49,"HFC HI CUT"), Graph, Normal, {
        {316, CutByte300, {}},
        {317, CutUnity300, {}},
        {319, CutByte300, {}},
        {320, CutUnity300, {}},
        {321, CutReturn300, {}},
        {326, CutReturn300, {}},
    }},
    {dial(8,0,500,0,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(4,0,7,3,"BAS BASS MULT"), Graph, PlateDecay300, {}},
    {dial(3,0,62,11,"XOV CROSSOVER"), Graph, Normal, {
        {210, HallXoverGain300, {}},
        {217, HallXoverReturn300, {}},
        {291, HallXoverGain300, {}},
        {296, HallXoverReturn300, {}},
    }},
    {dial(6,0,15,12,"TDC TREBLE DECAY"), Graph, Normal, {
        {87, TrebleHistory300, {}},
        {89, TrebleHistory300, {}},
        {92, TrebleInput300, {}},
        {95, TrebleInput300, {}},
    }},
    {dial(7,0,99,60,"DIF DIFFUSION"), Graph, Diffusion, {
        {40, DiffuseHalf, {}},
        {42, DiffuseHalf, {}},
        {46, DiffuseFull, {}},
        {50, DiffuseFull, {}},
        {54, DiffuseHalf, {}},
        {56, DiffuseHalf, {}},
        {60, DiffuseFull, {}},
        {64, DiffuseFull, {}},
        {68, DiffuseHalf, {}},
        {70, DiffuseHalf, {}},
        {74, DiffuseFull, {}},
        {78, DiffuseFull, {}},
    }},
    {dial(9,0,1,0,"LNK SIZE LINK"), Graph, PlateDecay300, {}},
    {dial(28,0,25,25,"RLVL REVERB LEVEL"), Graph, Normal, {
        {312, PlateLevel300, {}},
        {314, PlateLevel300, {}},
    }},
    {dial(29,0,99,80,"RAN RANDOMNESS"), Graph, PlateRandomness300, {}},
    {dial(12,0,1000,45,"DL1 DELAY 1"), Graph, Normal, {
        {15, HallShort300, {}, 1},
    }},
    {dial(13,0,30,15,"FB1 FEEDBACK 1"), Graph, Normal, {
        {22, HallReturn300, {}},
    }},
    {dial(14,0,1000,46,"DL2 DELAY 2"), Graph, Normal, {
        {14, HallShort300, {}, 1},
    }},
    {dial(15,0,30,15,"FB2 FEEDBACK 2"), Graph, Normal, {
        {18, HallReturn300, {}},
    }},
    {dial(16,0,500,9,"DL3 DELAY 3"), Graph, Normal, {
        {310, HallShort300, {}, 1},
    }},
    {dial(17,0,15,10,"LV3 DELAY 3 LVL"), Graph, Normal, {
        {311, HallLevel300, {}},
    }},
    {dial(18,0,500,4,"DL4 DELAY 4"), Graph, Normal, {
        {306, HallShort300, {}, 0},
    }},
    {dial(19,0,15,10,"LV4 DELAY 4 LVL"), Graph, Normal, {
        {307, HallLevel300, {}},
    }},
    {dial(20,0,1400,4,"DL5 DELAY 5"), Graph, Normal, {
        {25, HallLong300, {}, 1},
        {308, HallLong300, {}, 1},
    }},
    {dial(21,0,15,0,"LV5 DELAY 5 LVL"), Graph, Normal, {
        {309, HallLevel300, {}},
    }},
    {dial(22,0,30,15,"FB5 DELAY 5 FDBK"), Graph, Normal, {
        {28, HallReturn300, {}},
    }},
    {dial(23,0,1400,8,"DL6 DELAY 6"), Graph, Normal, {
        {24, HallLong300, {}, 1},
        {301, HallLong300, {}, 0},
    }},
    {dial(24,0,15,0,"LV6 DELAY 6 LVL"), Graph, Normal, {
        {302, HallLevel300, {}},
    }},
    {dial(25,0,30,15,"FB6 DELAY 6 FDBK"), Graph, Normal, {
        {26, HallReturn300, {}},
    }},
};

static constexpr PanelSpec panel={"300-73",27,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-73","8.4 PERC PLATE",300,48000,2,343,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_2_2, factory::layout300L_studio0_2_2Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
