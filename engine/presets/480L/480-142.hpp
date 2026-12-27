#pragma once
// 480L · 480-142 · 15.2 PRIME SLAP
// Один пресет. Общая арифметика в algorithms/480L/glide.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_glide(Dsp &,uint32_t,int,int);
namespace p480_142 {

static constexpr Patch dsp{kernel_480L_glide, "480L/glide", R"DSP(480L · 15.2 PRIME SLAP
48000 Гц · входов 2 · выходов 2 · 66 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Подвижные задержки Glide
Стартовых событий · 2.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   8       0 … 255      121   SPD L SPEED             Controller
  12       0 … 255      158   SPD R SPEED             Controller
   7       0 … 30         2   MAX L MAX SHIFT         Controller
  11       0 … 30         3   MAX R MAX SHIFT         Controller
   9       0 … 999       31   WIN L DLY WINDOW SMP    Controller
  13       0 … 999      125   WIN R DLY WINDOW SMP    Controller
   0       0 … 12499   1033   PDL LCH PREDLY MS       Controller
   1       0 … 12499    885   PDL RCH PREDLY MS       Controller
  10       0 … 1999     251   IND L INPUT DELAY MS    Graph · GlideControl480
  14       0 … 1999     251   IND R INPUT DELAY MS    Graph · GlideControl480
  15       0 … 63        37   TRB DLY TREB CUT        Graph · GlideControl480
   6       0 … 255      255   MIX WET/DRY MIX         Graph · GlideControl480
   2       0 … 198      123   FBK LCH FEEDBK %        Graph · GlideControl480
   3       0 … 198      123   FBK RCH FEEDBK %        Graph · GlideControl480
   4       0 … 198       72   CFB LCH CFEEDBK %       Graph · GlideControl480
   5       0 … 198       72   CFB RCH CFEEDBK %       Graph · GlideControl480
  16       0 … 112        0   PAN L DELAY PAN         Graph · GlideControl480
  17       0 … 112      112   PAN R DELAY PAN         Graph · GlideControl480

Дерево сигнала при заводских настройках · от выхода к источникам
Задержки со скольжением. Два соседних чтения и дробный вес образуют интерполятор.
Память · записей A = 5, B = 5. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z1
   └─ отвод p[16] · 2 ← A3 · p[48] · сумма
      ├─ отвод p[43] · 1 ← ↩ A3
      └─ отвод p[40] · 1 ← A1 · p[12] · сумма
         ├─ отвод p[2] · 4761 ← A5 · p[61] · сумма
         │  ├─ отвод p[35] · 1 ← B4 · p[50] · сумма
         │  │  ├─ отвод p[45] · 1 ← ↩ B4
         │  │  └─ отвод p[41] · 1 ← см. B2
         │  ├─ отвод p[43] · 1 ← ↩ A3
         │  ├─ отвод p[40] · 1 ← ↩ A1
         │  └─ вход L
         └─ отвод p[4] · 4762 ← см. A5
Выход R
└─ кадр −1 ← Z2
   └─ отвод p[17] · 2 ← см. B4
Ветвь B2 · p[14]
├─ отвод p[3] · 4488 ← B1 · p[0]
│  └─ кадр −1 ← Z0 · сумма
│     ├─ отвод p[33] · 2 ← см. A3
│     ├─ отвод p[45] · 1 ← см. B4
│     ├─ отвод p[41] · 1 ← ↩ B2
│     └─ вход R
└─ отвод p[5] · 4489 ← см. B1
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Speed, initial counter, coast, SPD, MAX, return and swing counts, seek destination.
static constexpr GlideStart glide[]={
    {16,65,0,121,2,837,33,5271},
    {8,184,0,158,3,712,136,5449},
};

static constexpr Model movement={"480-142",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,glide};

static constexpr Options options=[] {
    Options opts{};
    opts.windowPlateau=true;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(8,0,255,121,"SPD L SPEED"), Controller, Normal, {}},
    {dial(12,0,255,158,"SPD R SPEED"), Controller, Normal, {}},
    {dial(7,0,30,2,"MAX L MAX SHIFT"), Controller, Normal, {}},
    {dial(11,0,30,3,"MAX R MAX SHIFT"), Controller, Normal, {}},
    {dial(9,0,999,31,"WIN L DLY WINDOW SMP"), Controller, Normal, {}},
    {dial(13,0,999,125,"WIN R DLY WINDOW SMP"), Controller, Normal, {}},
    {dial(0,0,12499,1033,"PDL LCH PREDLY MS"), Controller, Normal, {}},
    {dial(1,0,12499,885,"PDL RCH PREDLY MS"), Controller, Normal, {}},
    {dial(10,0,1999,251,"IND L INPUT DELAY MS"), Graph, GlideControl480, {}},
    {dial(14,0,1999,251,"IND R INPUT DELAY MS"), Graph, GlideControl480, {}},
    {dial(15,0,63,37,"TRB DLY TREB CUT"), Graph, GlideControl480, {}},
    {dial(6,0,255,255,"MIX WET/DRY MIX"), Graph, GlideControl480, {}},
    {dial(2,0,198,123,"FBK LCH FEEDBK %"), Graph, GlideControl480, {}},
    {dial(3,0,198,123,"FBK RCH FEEDBK %"), Graph, GlideControl480, {}},
    {dial(4,0,198,72,"CFB LCH CFEEDBK %"), Graph, GlideControl480, {}},
    {dial(5,0,198,72,"CFB RCH CFEEDBK %"), Graph, GlideControl480, {}},
    {dial(16,0,112,0,"PAN L DELAY PAN"), Graph, GlideControl480, {}},
    {dial(17,0,112,112,"PAN R DELAY PAN"), Graph, GlideControl480, {}},
};

static constexpr PanelSpec panel={"480-142",18,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-142","15.2 PRIME SLAP",480,48000,2,66,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_glide, {}, {
    {10, 117}, {11, 188},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
