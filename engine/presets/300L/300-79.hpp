#pragma once
// 300L · 300-79 · 8.0 VOX PLATE
// Один пресет. Общая арифметика в algorithms/300L/studio0_2_2.cpp.
#include "factory_defaults.hpp"
#include "plate300.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_2_2(Dsp &,uint32_t,int,int);
namespace p300_79 {

static constexpr Patch dsp{kernel_300L_studio0_2_2, "300L/studio0_2_2", R"DSP(300L · 8.0 VOX PLATE
48000 Гц · входов 2 · выходов 2 · 343 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ RANDOMNESS меняет период двух развёрток. При нуле движение остановлено.
   Первая линия 112/120 → 148/154 → 182/190, вторая 116/124 → 150/158.
   Второй вес проходит от −128 до +128, первый равен −½ второго с усечением к нулю.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63        38   RTM MID RT              Graph · StudioRT
  11       0 … 255      109   SHP SHAPE               Graph
  10       0 … 255      192   SPR SPREAD              Graph · Geometry300
   0       0 … 63        51   SIZ SIZE                Graph · Geometry300
   5       0 … 63        39   HFC HI CUT              Graph
   8       0 … 500       23   PDLY PRE DELAY          Graph · Geometry300
   4       0 … 7          5   BAS BASS MULT           Graph · PlateDecay300
   3       0 … 62        10   XOV CROSSOVER           Graph
   6       0 … 15        10   TDC TREBLE DECAY        Graph
   7       0 … 99        12   DIF DIFFUSION           Graph · Diffusion
   9       0 … 1          0   LNK SIZE LINK           Graph · PlateDecay300
  28       0 … 25        24   RLVL REVERB LEVEL       Graph
  29       0 … 99        32   RAN RANDOMNESS          Graph · PlateRandomness300
  12       0 … 1000     181   DL1 DELAY 1             Graph
  13       0 … 30        21   FB1 FEEDBACK 1          Graph
  14       0 … 1000     167   DL2 DELAY 2             Graph
  15       0 … 30        21   FB2 FEEDBACK 2          Graph
  16       0 … 500       65   DL3 DELAY 3             Graph
  17       0 … 15         4   LV3 DELAY 3 LVL         Graph
  18       0 … 500       67   DL4 DELAY 4             Graph
  19       0 … 15         4   LV4 DELAY 4 LVL         Graph
  20       0 … 1400       0   DL5 DELAY 5             Graph
  21       0 … 15         0   LV5 DELAY 5 LVL         Graph
  22       0 … 30        15   FB5 DELAY 5 FDBK        Graph
  23       0 … 1400       0   DL6 DELAY 6             Graph
  24       0 … 15         0   LV6 DELAY 6 LVL         Graph
  25       0 … 30        15   FB6 DELAY 6 FDBK        Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Одиночная схема. Пластины.
Память · записей A = 15, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z5 · сумма
   ├─ отвод p[323] · 1 ← B16 · p[333] · сумма
   │  ├─ отвод p[323] · 1 ← ↩ B16
   │  ├─ отвод p[256] · 1552 ← A11 · p[166] · сумма
   │  │  ├─ отвод p[146] · 3160 ← A10 · p[152] · сумма
   │  │  │  ├─ отвод p[146] · 3160 ← ↩ A10
   │  │  │  ├─ отвод p[142] · 2209 ← A6 · p[90] · сумма
   │  │  │  │  ├─ отвод p[66] · 284 ← см. A5
   │  │  │  │  ├─ отвод p[52] · 186 ← см. A4
   │  │  │  │  ├─ отвод p[38] · 105 ← см. A3
   │  │  │  │  ├─ отвод p[14] · 16033 ← ↩ A6
   │  │  │  │  └─ вход R
   │  │  │  └─ отвод p[126] · 5021 ← A13 · p[201] · сумма
   │  │  │     ├─ отвод p[179] · 1885 ← см. A12
   │  │  │     ├─ отвод p[175] · 7491 ← см. A6
   │  │  │     └─ отвод p[160] · 6005 ← см. A9
   │  │  ├─ отвод p[142] · 2209 ← см. A6
   │  │  └─ отвод p[126] · 5021 ← см. A13
   │  ├─ отвод p[253] · 2396 ← см. A10
   │  ├─ отвод p[248] · 4940 ← см. A13
   │  ├─ отвод p[243] · 2721 ← см. A13
   │  ├─ отвод p[240] · 243 ← см. A13
   │  ├─ отвод p[234] · 5859 ← A9 · p[134] · сумма
   │  │  ├─ отвод p[110] · 901 ← A8 · p[118] · сумма
   │  │  │  ├─ отвод p[110] · 901 ← ↩ A8
   │  │  │  ├─ отвод p[106] · 12862 ← см. A6
   │  │  │  ├─ отвод p[96] · 3757 ← см. A6
   │  │  │  ├─ кадр −1 ← Z7 · сумма
   │  │  │  │  ├─ отвод p[294] · 1 ← см. B15
   │  │  │  │  ├─ отвод p[278] · 3315 ← см. B12
   │  │  │  │  └─ отвод p[275] · 3315 ← см. B12
   │  │  │  └─ отвод p[86] · 1 ← A7 · p[98] · сумма
   │  │  │     ├─ кадр −1 ← см. Z7
   │  │  │     └─ отвод p[86] · 1 ← ↩ A7
   │  │  ├─ отвод p[106] · 12862 ← см. A6
   │  │  ├─ отвод p[96] · 3757 ← см. A6
   │  │  ├─ кадр −1 ← см. Z7
   │  │  └─ отвод p[86] · 1 ← см. A7
   │  ├─ отвод p[232] · 3519 ← см. A9
   │  ├─ отвод p[228] · 1569 ← см. A9
   │  ├─ отвод p[222] · 2096 ← B12 · p[168] · сумма
   │  │  ├─ отвод p[147] · 3583 ← B11 · p[156] · сумма
   │  │  │  ├─ отвод p[147] · 3583 ← ↩ B11
   │  │  │  ├─ отвод p[144] · 2777 ← B6 · p[93] · сумма
   │  │  │  │  ├─ отвод p[67] · 373 ← см. B5
   │  │  │  │  ├─ отвод p[53] · 219 ← см. B4
   │  │  │  │  ├─ отвод p[39] · 65 ← см. B3
   │  │  │  │  ├─ отвод p[15] · 17377 ← ↩ B6
   │  │  │  │  └─ вход L
   │  │  │  └─ отвод p[127] · 6914 ← B10 · p[136] · сумма
   │  │  │     ├─ отвод p[111] · 991 ← см. B9
   │  │  │     ├─ отвод p[108] · 15643 ← см. B6
   │  │  │     ├─ отвод p[97] · 5122 ← см. B6
   │  │  │     ├─ кадр −1 ← см. Z0
   │  │  │     └─ отвод p[88] · 1 ← см. B8
   │  │  ├─ отвод p[144] · 2777 ← см. B6
   │  │  └─ отвод p[127] · 6914 ← см. B10
   │  ├─ отвод p[219] · 3428 ← см. B11
   │  ├─ отвод p[215] · 1332 ← см. B11
   │  ├─ отвод p[212] · 5574 ← см. B10
   │  ├─ отвод p[208] · 3331 ← см. B10
   │  ├─ отвод p[206] · 1340 ← см. B10
   │  └─ отвод p[310] · 6241 ← см. B6
   ├─ отвод p[256] · 1552 ← см. A11
   ├─ отвод p[253] · 2396 ← см. A10
   ├─ отвод p[248] · 4940 ← см. A13
   ├─ отвод p[243] · 2721 ← см. A13
   ├─ отвод p[240] · 243 ← см. A13
   ├─ отвод p[234] · 5859 ← см. A9
   ├─ отвод p[232] · 3519 ← см. A9
   ├─ отвод p[228] · 1569 ← см. A9
   ├─ отвод p[222] · 2096 ← см. B12
   ├─ отвод p[219] · 3428 ← см. B11
   ├─ отвод p[215] · 1332 ← см. B11
   ├─ отвод p[212] · 5574 ← см. B10
   ├─ отвод p[208] · 3331 ← см. B10
   ├─ отвод p[206] · 1340 ← см. B10
   └─ отвод p[310] · 6241 ← см. B6
Выход R
└─ кадр −1 ← Z2 · сумма
   ├─ отвод p[318] · 1 ← A15 · p[328] · сумма
   │  ├─ отвод p[318] · 1 ← ↩ A15
   │  ├─ отвод p[195] · 3193 ← см. B12
   │  ├─ отвод p[192] · 853 ← см. B12
   │  ├─ отвод p[186] · 2242 ← см. B11
   │  ├─ отвод p[184] · 6833 ← см. B10
   │  ├─ отвод p[180] · 4745 ← см. B10
   │  ├─ отвод p[177] · 2494 ← см. B10
   │  ├─ отвод p[173] · 812 ← B9 · p[122] · сумма
   │  │  ├─ отвод p[111] · 991 ← ↩ B9
   │  │  ├─ отвод p[108] · 15643 ← см. B6
   │  │  ├─ отвод p[97] · 5122 ← см. B6
   │  │  ├─ кадр −1 ← Z0 · сумма
   │  │  │  ├─ отвод p[214] · 1 ← A14 · p[224] · сумма
   │  │  │  │  ├─ отвод p[214] · 1 ← ↩ A14
   │  │  │  │  └─ отвод p[197] · 3746 ← см. A11
   │  │  │  ├─ отвод p[197] · 3746 ← см. A11
   │  │  │  └─ отвод p[194] · 3746 ← см. A11
   │  │  └─ отвод p[88] · 1 ← B8 · p[114] · сумма
   │  │     ├─ отвод p[108] · 15643 ← см. B6
   │  │     ├─ отвод p[97] · 5122 ← см. B6
   │  │     ├─ кадр −1 ← см. Z0
   │  │     └─ отвод p[88] · 1 ← ↩ B8
   │  ├─ отвод p[289] · 2641 ← см. A11
   │  ├─ отвод p[287] · 301 ← см. A11
   │  ├─ отвод p[283] · 958 ← см. A10
   │  ├─ отвод p[281] · 3940 ← см. A13
   │  ├─ отвод p[276] · 1430 ← см. A13
   │  ├─ отвод p[273] · 950 ← A12 · p[188] · сумма
   │  │  ├─ отвод p[179] · 1885 ← ↩ A12
   │  │  ├─ отвод p[175] · 7491 ← см. A6
   │  │  └─ отвод p[160] · 6005 ← см. A9
   │  ├─ отвод p[269] · 4810 ← см. A9
   │  ├─ отвод p[266] · 2592 ← см. A9
   │  ├─ отвод p[263] · 382 ← см. A9
   │  └─ отвод p[306] · 6432 ← см. A6
   ├─ отвод p[195] · 3193 ← см. B12
   ├─ отвод p[192] · 853 ← см. B12
   ├─ отвод p[186] · 2242 ← см. B11
   ├─ отвод p[184] · 6833 ← см. B10
   ├─ отвод p[180] · 4745 ← см. B10
   ├─ отвод p[177] · 2494 ← см. B10
   ├─ отвод p[173] · 812 ← см. B9
   ├─ отвод p[289] · 2641 ← см. A11
   ├─ отвод p[287] · 301 ← см. A11
   ├─ отвод p[283] · 958 ← см. A10
   ├─ отвод p[281] · 3940 ← см. A13
   ├─ отвод p[276] · 1430 ← см. A13
   ├─ отвод p[273] · 950 ← см. A12
   ├─ отвод p[269] · 4810 ← см. A9
   ├─ отвод p[266] · 2592 ← см. A9
   ├─ отвод p[263] · 382 ← см. A9
   └─ отвод p[306] · 6432 ← см. A6
Ветвь A5 · p[72]
├─ отвод p[66] · 284 ← ↩ A5
├─ отвод p[52] · 186 ← A4 · p[58] · сумма
│  ├─ отвод p[52] · 186 ← ↩ A4
│  ├─ отвод p[38] · 105 ← A3 · p[44] · сумма
│  │  ├─ отвод p[38] · 105 ← ↩ A3
│  │  ├─ отвод p[14] · 16033 ← см. A6
│  │  └─ вход R
│  ├─ отвод p[14] · 16033 ← см. A6
│  └─ вход R
├─ отвод p[38] · 105 ← см. A3
├─ отвод p[14] · 16033 ← см. A6
└─ вход R
Ветвь B15 · p[303]
├─ отвод p[294] · 1 ← ↩ B15
└─ отвод p[278] · 3315 ← см. B12
Ветвь B5 · p[76]
├─ отвод p[67] · 373 ← ↩ B5
├─ отвод p[53] · 219 ← B4 · p[62] · сумма
│  ├─ отвод p[53] · 219 ← ↩ B4
│  ├─ отвод p[39] · 65 ← B3 · p[48] · сумма
│  │  ├─ отвод p[39] · 65 ← ↩ B3
│  │  ├─ отвод p[15] · 17377 ← см. B6
│  │  └─ вход L
│  ├─ отвод p[15] · 17377 ← см. B6
│  └─ вход L
├─ отвод p[39] · 65 ← см. B3
├─ отвод p[15] · 17377 ← см. B6
└─ вход L
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr int interval=plate300::period(32);
static constexpr Sweep sweep[]={
    {128,interval,3,{{112,120},{148,154},{182,190}}},
    {128,interval,2,{{116,124},{150,158}}}
};
static constexpr Model movement={"300-79",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,63,38,"RTM MID RT"), Graph, StudioRT, {}},
    {dial(11,0,255,109,"SHP SHAPE"), Graph, Normal, {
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
    {dial(10,0,255,192,"SPR SPREAD"), Graph, Geometry300, {}},
    {dial(0,0,63,51,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(5,0,63,39,"HFC HI CUT"), Graph, Normal, {
        {316, CutByte300, {}},
        {317, CutUnity300, {}},
        {319, CutByte300, {}},
        {320, CutUnity300, {}},
        {321, CutReturn300, {}},
        {326, CutReturn300, {}},
    }},
    {dial(8,0,500,23,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(4,0,7,5,"BAS BASS MULT"), Graph, PlateDecay300, {}},
    {dial(3,0,62,10,"XOV CROSSOVER"), Graph, Normal, {
        {210, HallXoverGain300, {}},
        {217, HallXoverReturn300, {}},
        {291, HallXoverGain300, {}},
        {296, HallXoverReturn300, {}},
    }},
    {dial(6,0,15,10,"TDC TREBLE DECAY"), Graph, Normal, {
        {87, TrebleHistory300, {}},
        {89, TrebleHistory300, {}},
        {92, TrebleInput300, {}},
        {95, TrebleInput300, {}},
    }},
    {dial(7,0,99,12,"DIF DIFFUSION"), Graph, Diffusion, {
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
    {dial(28,0,25,24,"RLVL REVERB LEVEL"), Graph, Normal, {
        {312, PlateLevel300, {}},
        {314, PlateLevel300, {}},
    }},
    {dial(29,0,99,32,"RAN RANDOMNESS"), Graph, PlateRandomness300, {}},
    {dial(12,0,1000,181,"DL1 DELAY 1"), Graph, Normal, {
        {15, HallShort300, {}, 1},
    }},
    {dial(13,0,30,21,"FB1 FEEDBACK 1"), Graph, Normal, {
        {22, HallReturn300, {}},
    }},
    {dial(14,0,1000,167,"DL2 DELAY 2"), Graph, Normal, {
        {14, HallShort300, {}, 1},
    }},
    {dial(15,0,30,21,"FB2 FEEDBACK 2"), Graph, Normal, {
        {18, HallReturn300, {}},
    }},
    {dial(16,0,500,65,"DL3 DELAY 3"), Graph, Normal, {
        {310, HallShort300, {}, 1},
    }},
    {dial(17,0,15,4,"LV3 DELAY 3 LVL"), Graph, Normal, {
        {311, HallLevel300, {}},
    }},
    {dial(18,0,500,67,"DL4 DELAY 4"), Graph, Normal, {
        {306, HallShort300, {}, 0},
    }},
    {dial(19,0,15,4,"LV4 DELAY 4 LVL"), Graph, Normal, {
        {307, HallLevel300, {}},
    }},
    {dial(20,0,1400,0,"DL5 DELAY 5"), Graph, Normal, {
        {25, HallLong300, {}, 1},
        {308, HallLong300, {}, 1},
    }},
    {dial(21,0,15,0,"LV5 DELAY 5 LVL"), Graph, Normal, {
        {309, HallLevel300, {}},
    }},
    {dial(22,0,30,15,"FB5 DELAY 5 FDBK"), Graph, Normal, {
        {28, HallReturn300, {}},
    }},
    {dial(23,0,1400,0,"DL6 DELAY 6"), Graph, Normal, {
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

static constexpr PanelSpec panel={"300-79",27,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-79","8.0 VOX PLATE",300,48000,2,343,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_2_2, factory::layout300L_studio0_2_2Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
