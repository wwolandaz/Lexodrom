#pragma once
// 480L · 480-143 · 15.3 BOUNCE GLIDE
// Один пресет. Общая арифметика в algorithms/480L/glide.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_glide(Dsp &,uint32_t,int,int);
namespace p480_143 {

static constexpr Patch dsp{kernel_480L_glide, "480L/glide", R"DSP(480L · 15.3 BOUNCE GLIDE
48000 Гц · входов 2 · выходов 2 · 66 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Подвижные задержки Glide
Стартовых событий · 2.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   8       0 … 255       67   SPD L SPEED             Controller
  12       0 … 255       28   SPD R SPEED             Controller
   7       0 … 30         2   MAX L MAX SHIFT         Controller
  11       0 … 30         2   MAX R MAX SHIFT         Controller
   9       0 … 999       59   WIN L DLY WINDOW SMP    Controller
  13       0 … 999       62   WIN R DLY WINDOW SMP    Controller
   0       0 … 12499   3690   PDL LCH PREDLY MS       Controller
   1       0 … 12499   7283   PDL RCH PREDLY MS       Controller
  10       0 … 1999     251   IND L INPUT DELAY MS    Graph · GlideControl480
  14       0 … 1999     251   IND R INPUT DELAY MS    Graph · GlideControl480
  15       0 … 63        35   TRB DLY TREB CUT        Graph · GlideControl480
   6       0 … 255      255   MIX WET/DRY MIX         Graph · GlideControl480
   2       0 … 198      105   FBK LCH FEEDBK %        Graph · GlideControl480
   3       0 … 198      105   FBK RCH FEEDBK %        Graph · GlideControl480
   4       0 … 198      169   CFB LCH CFEEDBK %       Graph · GlideControl480
   5       0 … 198      134   CFB RCH CFEEDBK %       Graph · GlideControl480
  16       0 … 112      112   PAN L DELAY PAN         Graph · GlideControl480
  17       0 … 112        0   PAN R DELAY PAN         Graph · GlideControl480

Дерево сигнала при заводских настройках · от выхода к источникам
Задержки со скольжением. Два соседних чтения и дробный вес образуют интерполятор.
Память · записей A = 5, B = 5. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z1
   └─ отвод p[17] · 2 ← B4 · p[50] · сумма
      ├─ отвод p[45] · 1 ← ↩ B4
      └─ отвод p[41] · 1 ← B2 · p[14] · сумма
         ├─ отвод p[3] · 4936 ← B1 · p[0]
         │  └─ кадр −1 ← Z0 · сумма
         │     ├─ отвод p[33] · 2 ← см. A3
         │     ├─ отвод p[45] · 1 ← ↩ B4
         │     ├─ отвод p[41] · 1 ← ↩ B2
         │     └─ вход R
         └─ отвод p[5] · 4935 ← см. B1
Выход R
└─ кадр −1 ← Z2
   └─ отвод p[16] · 2 ← A3 · p[48] · сумма
      ├─ отвод p[43] · 1 ← ↩ A3
      └─ отвод p[40] · 1 ← A1 · p[12] · сумма
         ├─ отвод p[2] · 4947 ← A5 · p[61] · сумма
         │  ├─ отвод p[35] · 1 ← см. B4
         │  ├─ отвод p[43] · 1 ← ↩ A3
         │  ├─ отвод p[40] · 1 ← ↩ A1
         │  └─ вход L
         └─ отвод p[4] · 4946 ← см. A5
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Speed, initial counter, coast, SPD, MAX, return and swing counts, seek destination.
static constexpr GlideStart glide[]={
    {29,189,148,67,2,620,47,17673},
    // One frame less pre-roll on the right for a limited window or negative feedback.
    {29,230,365,28,2,503,51,32029,1},
};

static constexpr Model movement={"480-143",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,glide};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(8,0,255,67,"SPD L SPEED"), Controller, Normal, {}},
    {dial(12,0,255,28,"SPD R SPEED"), Controller, Normal, {}},
    {dial(7,0,30,2,"MAX L MAX SHIFT"), Controller, Normal, {}},
    {dial(11,0,30,2,"MAX R MAX SHIFT"), Controller, Normal, {}},
    {dial(9,0,999,59,"WIN L DLY WINDOW SMP"), Controller, Normal, {}},
    {dial(13,0,999,62,"WIN R DLY WINDOW SMP"), Controller, Normal, {}},
    {dial(0,0,12499,3690,"PDL LCH PREDLY MS"), Controller, Normal, {}},
    {dial(1,0,12499,7283,"PDL RCH PREDLY MS"), Controller, Normal, {}},
    {dial(10,0,1999,251,"IND L INPUT DELAY MS"), Graph, GlideControl480, {}},
    {dial(14,0,1999,251,"IND R INPUT DELAY MS"), Graph, GlideControl480, {}},
    {dial(15,0,63,35,"TRB DLY TREB CUT"), Graph, GlideControl480, {}},
    {dial(6,0,255,255,"MIX WET/DRY MIX"), Graph, GlideControl480, {}},
    {dial(2,0,198,105,"FBK LCH FEEDBK %"), Graph, GlideControl480, {}},
    {dial(3,0,198,105,"FBK RCH FEEDBK %"), Graph, GlideControl480, {}},
    {dial(4,0,198,169,"CFB LCH CFEEDBK %"), Graph, GlideControl480, {}},
    {dial(5,0,198,134,"CFB RCH CFEEDBK %"), Graph, GlideControl480, {}},
    {dial(16,0,112,112,"PAN L DELAY PAN"), Graph, GlideControl480, {}},
    {dial(17,0,112,0,"PAN R DELAY PAN"), Graph, GlideControl480, {}},
};

static constexpr PanelSpec panel={"480-143",18,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-143","15.3 BOUNCE GLIDE",480,48000,2,66,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_glide, {}, {
    {10, 169}, {11, 186},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
