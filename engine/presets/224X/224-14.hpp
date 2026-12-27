#pragma once
// 224X · 224-14 · 224X 14
// Один пресет. Общая арифметика в algorithms/224X/vintage14.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_224X_vintage14(Dsp &,uint32_t,int,int);
namespace p224_14 {

static constexpr Patch dsp{kernel_224X_vintage14, "224X/vintage14", R"DSP(224X · 224X 14
33139 Гц · входов 1 · выходов 2 · 6 коэффициентов и адресов
Моно → сеть задержек → L/R · выход 16 бит

Модуляция и контроллеры
└─ Сканирование фейдеров, BASS и MID → отложенные записи
Опрос · период 256, обновление 2384, дисплей 568. Коды BASS 128, MID 128.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0       0 … 255      134   F1                      Graph · MixerFader
   1       0 … 255       97   F2                      Graph · MixerFader
   2       0 … 255       34   F3                      Graph · MixerFader
   3       0 … 255      184   F4                      Graph · MixerFader
   4       0 … 255       87   F5                      Graph · MixerFader
   5       0 … 255        2   F6                      Graph · MixerFader

Дерево сигнала при заводских настройках · от выхода к источникам
Программа 14. Монофонический вход, раздельные выходы и кольцевая память. Ключи фейдеров приведены в файле пресета.
Память · записей A = 8, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод 5441 · 1 ← A8 · 5440 · сумма
│  ├─ отвод 5441 · 1 ← ↩ A8
│  ├─ отвод 5997 · 557 ← ↩ A8
│  └─ отвод 28218 · 8570 ← A5 · 19648 · сумма
│     ├─ отвод 28218 · 8570 ← ↩ A5
│     ├─ отвод 13330 · 6802 ← A1 · 6528 · сумма
│     │  ├─ отвод 13330 · 6802 ← ↩ A1
│     │  ├─ отвод 28218 · 8570 ← ↩ A5
│     │  └─ вход L
│     └─ вход L
├─ отвод 4353 · 1 ← A7 · 4352 · сумма
│  ├─ отвод 4353 · 1 ← ↩ A7
│  ├─ отвод 4726 · 374 ← ↩ A7
│  └─ отвод 22982 · 3334 ← см. A5
├─ отвод 3265 · 1 ← A6 · 3264 · сумма
│  ├─ отвод 3265 · 1 ← ↩ A6
│  ├─ отвод 3546 · 282 ← ↩ A6
│  └─ отвод 24750 · 5102 ← см. A5
├─ отвод 2177 · 1 ← A4 · 2176 · сумма
│  ├─ отвод 2177 · 1 ← ↩ A4
│  ├─ отвод 2401 · 225 ← ↩ A4
│  └─ отвод 13330 · 6802 ← см. A1
├─ отвод 1089 · 1 ← A3 · 1088 · сумма
│  ├─ отвод 1089 · 1 ← ↩ A3
│  ├─ отвод 1278 · 190 ← ↩ A3
│  └─ отвод 8230 · 1702 ← см. A1
└─ отвод 1 · 1 ← A2 · 0 · сумма
   ├─ отвод 1 · 1 ← ↩ A2
   ├─ отвод 143 · 143 ← ↩ A2
   └─ отвод 6666 · 138 ← см. A1
Выход R
├─ отвод 5441 · 1 ← см. A8
├─ отвод 4353 · 1 ← см. A7
├─ отвод 3265 · 1 ← см. A6
├─ отвод 2177 · 1 ← см. A4
├─ отвод 1089 · 1 ← см. A3
└─ отвод 1 · 1 ← см. A2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"224-14",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr VintageProfile pickup={"224-14",99,244,256,2384,568,128,128,{7181,2045,2045,3904},1,{},0,{}, {},nullptr,0,nullptr,0,
    {MidRoute::Level,{{0,27,1},{1,72,1},{2,117,1},{3,477,1},{4,522,1},{5,567,1}}}};

// Each fader drives one return or an adjacent pair in pickup.route.

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,0,255,134,"F1"), Graph, MixerFader, {}},
    {dial(1,0,255,97,"F2"), Graph, MixerFader, {}},
    {dial(2,0,255,34,"F3"), Graph, MixerFader, {}},
    {dial(3,0,255,184,"F4"), Graph, MixerFader, {}},
    {dial(4,0,255,87,"F5"), Graph, MixerFader, {}},
    {dial(5,0,255,2,"F6"), Graph, MixerFader, {}},
};

static constexpr PanelSpec panel={"224-14",6,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"224-14","224X 14",224,33139,1,6,2},
    dsp,nullptr,&panel,&movement,nullptr,&pickup,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::editable<6>, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
