#pragma once
// 300L · 300-42 · 5.3 CAR INTERIOR
// Один пресет. Общая арифметика в algorithms/300L/studio0_1_1.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_1_1(Dsp &,uint32_t,int,int);
namespace p300_42 {

static constexpr Patch dsp{kernel_300L_studio0_1_1, "300L/studio0_1_1", R"DSP(300L · 5.3 CAR INTERIOR
48000 Гц · входов 2 · выходов 2 · 333 коэффициентов и адресов
Стерео → входной микшер → обработка → L/R

Модуляция и контроллеры
└─ Вращение отводов SPIN / WANDER
Коды SIZE 1, SPIN 20, WANDER 56.
RT · gains300::ambienceRT задаёт обратную связь в p[252] и p[258] с противоположными знаками.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   2       0 … 63         0   RT REVERB TIME          Graph
   3       0 … 25        13   RVL REVERB LEVEL        Graph
   0       0 … 63         1   SIZ SIZE                Graph · Geometry300
   4       0 … 15        15   ROL HF ROLLOFF          Graph
   7       0 … 99         0   DIF DIFFUSION           Graph
   8       0 … 1199       0   PDLY PRE DELAY          Graph · Geometry300
   5       0 … 48        20   SPN SPIN                Graph · Rate
   6       0 … 255       56   WAN WANDER              Graph · Depth
   9       0 … 1199       0   DDLY DRY DELAY          Graph

Дерево сигнала при заводских настройках · от выхода к источникам
Одиночная схема. Ранние отражения и пространство.
Память · записей A = 10, B = 10. Задержки указаны в отсчётах.
Выход L
└─ отвод p[275] · 0 ← B8 · p[262] · сумма
   ├─ отвод p[188] · 2452 ← A10 · p[307] · сумма
   │  ├─ отвод p[276] · 783 ← A7 · p[197] · сумма
   │  │  ├─ отвод p[110] · 1153 ← B5 · p[66]
   │  │  │  └─ отвод p[41] · 83 ← B4 · p[50]
   │  │  │     └─ отвод p[23] · 50 ← см. B3
   │  │  ├─ отвод p[106] · 1093 ← см. B5
   │  │  ├─ отвод p[102] · 968 ← см. B5
   │  │  ├─ отвод p[98] · 903 ← см. B5
   │  │  ├─ отвод p[94] · 880 ← см. B5
   │  │  ├─ отвод p[90] · 847 ← см. B5
   │  │  ├─ отвод p[83] · 719 ← см. B5
   │  │  ├─ отвод p[77] · 543 ← см. B5
   │  │  ├─ отвод p[71] · 460 ← см. B5
   │  │  ├─ отвод p[61] · 430 ← см. B5
   │  │  ├─ отвод p[152] · 1437 ← A5 · p[62]
   │  │  │  └─ отвод p[40] · 68 ← A4 · p[46]
   │  │  │     └─ отвод p[22] · 43 ← см. A3
   │  │  ├─ отвод p[148] · 1392 ← см. A5
   │  │  ├─ отвод p[144] · 1342 ← см. A5
   │  │  ├─ отвод p[140] · 1325 ← см. A5
   │  │  ├─ отвод p[136] · 1193 ← см. A5
   │  │  ├─ отвод p[130] · 993 ← см. A5
   │  │  ├─ отвод p[124] · 529 ← см. A5
   │  │  ├─ отвод p[118] · 350 ← см. A5
   │  │  └─ отвод p[112] · 340 ← см. A5
   │  └─ отвод p[294] · 1 ← A9 · p[303] · сумма
   │     ├─ отвод p[276] · 783 ← см. A7
   │     └─ отвод p[294] · 1 ← ↩ A9
   ├─ отвод p[184] · 2265 ← см. A10
   ├─ отвод p[180] · 1857 ← см. A10
   ├─ отвод p[176] · 1482 ← см. A10
   ├─ отвод p[172] · 1017 ← см. A10
   ├─ отвод p[168] · 722 ← см. A10
   ├─ отвод p[165] · 255 ← см. A10
   ├─ отвод p[239] · 2790 ← B10 · p[314] · сумма
   │  ├─ отвод p[282] · 783 ← B7 · p[204] · сумма
   │  │  ├─ отвод p[108] · 1594 ← см. A5
   │  │  ├─ отвод p[104] · 1172 ← см. A5
   │  │  ├─ отвод p[100] · 1113 ← см. A5
   │  │  ├─ отвод p[96] · 1015 ← см. A5
   │  │  ├─ отвод p[92] · 954 ← см. A5
   │  │  ├─ отвод p[88] · 931 ← см. A5
   │  │  ├─ отвод p[82] · 771 ← см. A5
   │  │  ├─ отвод p[76] · 599 ← см. A5
   │  │  ├─ отвод p[70] · 500 ← см. A5
   │  │  ├─ отвод p[60] · 494 ← см. A5
   │  │  ├─ отвод p[157] · 1482 ← см. B5
   │  │  ├─ отвод p[154] · 1460 ← см. B5
   │  │  ├─ отвод p[150] · 1417 ← см. B5
   │  │  ├─ отвод p[146] · 1348 ← см. B5
   │  │  ├─ отвод p[142] · 1219 ← см. B5
   │  │  ├─ отвод p[138] · 1144 ← см. B5
   │  │  ├─ отвод p[131] · 636 ← см. B5
   │  │  ├─ отвод p[125] · 561 ← см. B5
   │  │  ├─ отвод p[119] · 375 ← см. B5
   │  │  └─ отвод p[113] · 351 ← см. B5
   │  └─ отвод p[299] · 1 ← B9 · p[310] · сумма
   │     ├─ отвод p[282] · 783 ← см. B7
   │     └─ отвод p[299] · 1 ← ↩ B9
   ├─ отвод p[236] · 2440 ← см. B10
   ├─ отвод p[232] · 2117 ← см. B10
   ├─ отвод p[228] · 1636 ← см. B10
   ├─ отвод p[224] · 1222 ← см. B10
   ├─ отвод p[220] · 807 ← см. B10
   ├─ отвод p[216] · 479 ← см. B10
   ├─ отвод p[212] · 86 ← см. B10
   └─ отвод p[248] · 0 ← B6 · p[200] · сумма
      ├─ отвод p[108] · 1594 ← см. A5
      ├─ отвод p[104] · 1172 ← см. A5
      ├─ отвод p[100] · 1113 ← см. A5
      ├─ отвод p[96] · 1015 ← см. A5
      ├─ отвод p[92] · 954 ← см. A5
      ├─ отвод p[88] · 931 ← см. A5
      ├─ отвод p[82] · 771 ← см. A5
      ├─ отвод p[76] · 599 ← см. A5
      ├─ отвод p[70] · 500 ← см. A5
      ├─ отвод p[60] · 494 ← см. A5
      ├─ отвод p[157] · 1482 ← см. B5
      ├─ отвод p[154] · 1460 ← см. B5
      ├─ отвод p[150] · 1417 ← см. B5
      ├─ отвод p[146] · 1348 ← см. B5
      ├─ отвод p[142] · 1219 ← см. B5
      ├─ отвод p[138] · 1144 ← см. B5
      ├─ отвод p[131] · 636 ← см. B5
      ├─ отвод p[125] · 561 ← см. B5
      ├─ отвод p[119] · 375 ← см. B5
      └─ отвод p[113] · 351 ← см. B5
Выход R
└─ отвод p[270] · 0 ← A8 · p[255] · сумма
   ├─ отвод p[195] · 2669 ← см. B10
   ├─ отвод p[190] · 2302 ← см. B10
   ├─ отвод p[186] · 1879 ← см. B10
   ├─ отвод p[182] · 1510 ← см. B10
   ├─ отвод p[178] · 1089 ← см. B10
   ├─ отвод p[174] · 670 ← см. B10
   ├─ отвод p[170] · 286 ← см. B10
   ├─ отвод p[234] · 2917 ← см. A10
   ├─ отвод p[230] · 2431 ← см. A10
   ├─ отвод p[226] · 1996 ← см. A10
   ├─ отвод p[222] · 1661 ← см. A10
   ├─ отвод p[218] · 1318 ← см. A10
   ├─ отвод p[214] · 932 ← см. A10
   ├─ отвод p[210] · 507 ← см. A10
   ├─ отвод p[207] · 84 ← см. A10
   └─ отвод p[244] · 0 ← A6 · p[192] · сумма
      ├─ отвод p[110] · 1153 ← см. B5
      ├─ отвод p[106] · 1093 ← см. B5
      ├─ отвод p[102] · 968 ← см. B5
      ├─ отвод p[98] · 903 ← см. B5
      ├─ отвод p[94] · 880 ← см. B5
      ├─ отвод p[90] · 847 ← см. B5
      ├─ отвод p[83] · 719 ← см. B5
      ├─ отвод p[77] · 543 ← см. B5
      ├─ отвод p[71] · 460 ← см. B5
      ├─ отвод p[61] · 430 ← см. B5
      ├─ отвод p[152] · 1437 ← см. A5
      ├─ отвод p[148] · 1392 ← см. A5
      ├─ отвод p[144] · 1342 ← см. A5
      ├─ отвод p[140] · 1325 ← см. A5
      ├─ отвод p[136] · 1193 ← см. A5
      ├─ отвод p[130] · 993 ← см. A5
      ├─ отвод p[124] · 529 ← см. A5
      ├─ отвод p[118] · 350 ← см. A5
      └─ отвод p[112] · 340 ← см. A5
Ветвь B3 · p[36]
└─ отвод p[13] · 1 ← B1 · p[18]
   └─ вход L
Ветвь A3 · p[32]
└─ отвод p[12] · 1 ← A1 · p[14]
   └─ вход R
)DSP"};

// Источники движения и их начальное состояние.
// Four rotating pairs per channel. SIZE, SPIN and WANDER at recall.
static constexpr Spin300Spec motion={false,1,20,56};
static constexpr Model movement={"300-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,nullptr,nullptr,&motion};

// Geometry300 uses src/control/room300.cpp and the current panel positions.
// Each remaining control owns its graph edges and calibration points.
// Key, minimum, maximum, initial, label, mapped, role.
// Each edge lists its law and (panel position, coefficient) pairs.

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,63,0,"RT REVERB TIME"), Graph, Normal, {
        {252, AmbienceRT, {}, -1},
        {258, AmbienceRT, {}, 1},
    }},
    {dial(3,0,25,13,"RVL REVERB LEVEL"), Graph, Normal, {}}, // Spin300::volume
    {dial(0,0,63,1,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(4,0,15,15,"ROL HF ROLLOFF"), Graph, Normal, {
        {160, TrebleHistory300, {}},
        {162, TrebleInput300, {}},
        {164, TrebleHistory300, {}},
        {167, TrebleInput300, {}},
    }},
    {dial(7,0,99,0,"DIF DIFFUSION"), Graph, Normal, {
        {26, DiffuseHalf, {}},
        {30, DiffuseHalf, {}},
        {34, DiffuseFull, {}},
        {38, DiffuseFull, {}},
        {42, DiffuseHalf, {}},
        {44, DiffuseHalf, {}},
        {48, DiffuseFull, {}},
        {52, DiffuseFull, {}},
    }},
    {dial(8,0,1199,0,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(5,0,48,20,"SPN SPIN"), Graph, Rate, {}},
    {dial(6,0,255,56,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"DDLY DRY DELAY"), Graph, Normal, {
        {264, AmbienceDry300, {}},
        {269, AmbienceDry300, {}},
    }},
};

static constexpr PanelSpec panel={"300-42",9,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-42","5.3 CAR INTERIOR",300,48000,2,333,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_1_1, factory::layout300L_studio0_1_1Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
