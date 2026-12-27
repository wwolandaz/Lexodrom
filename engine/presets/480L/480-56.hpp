#pragma once
// 480L · 480-56 · 6.6 DELAY CAVE
// Один пресет. Общая арифметика в algorithms/480L/four_voice.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_four_voice(Dsp &,uint32_t,int,int);
namespace p480_56 {

static constexpr Patch dsp{kernel_480L_four_voice, "480L/four_voice", R"DSP(480L · 6.6 DELAY CAVE
48000 Гц · входов 2 · выходов 2 · 60 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0       0 … 106        0   DRY L CH DRY LVL DB     Graph · FourDelay
   1       0 … 106        0   DRY R CH DRY LVL DB     Graph · FourDelay
  18       0 … 63        42   ROL LDLY1 ROLLOF        Graph · FourDelay
  19       0 … 63        42   ROL RDLY1 ROLLOF        Graph · FourDelay
  16       0 … 112       48   PAN L CHAN PAN          Graph · FourDelay
  17       0 … 112       66   PAN R CHAN PAN          Graph · FourDelay
   6       0 … 16363    253   DL1 L DLY1 VAL MS       Graph · FourDelay
   2       0 … 106      106   LV1 L DLY1 LVL DB       Graph · FourDelay
  12       0 … 198       99   FB1 L DLY1 FBK %        Graph · FourDelay
   7       0 … 16363    515   DL2 R DLY2 VAL MS       Graph · FourDelay
   3       0 … 106      106   LV2 R DLY2 LVL DB       Graph · FourDelay
  13       0 … 198       99   FB2 R DLY2 FBK %        Graph · FourDelay
   8       0 … 16363   1203   DL3 L DLY3 VAL MS       Graph · FourDelay
   4       0 … 106      106   LV3 L DLY3 LEV          Graph · FourDelay
  14       0 … 198      136   FB3 L-R DLY3 FBK %      Graph · FourDelay
   9       0 … 16363    962   DL4 R DLY4 VAL MS       Graph · FourDelay
   5       0 … 106      106   LV4 R DLY4 LEV          Graph · FourDelay
  15       0 … 198      136   FB4 R-L DLY4 FBK %      Graph · FourDelay
  10       0 … 49         0   FIN L FINE DLY SMP      Graph · FourDelay
  11       0 … 49         0   FIN R FINE DLY SMP      Graph · FourDelay
  20       0 … 150       50   MST DELAY MULT          Graph · FourDelay

Дерево сигнала при заводских настройках · от выхода к источникам
Четыре голоса задержки. Сигнал собирается из двух банков кольцевой памяти.
Память · записей A = 4, B = 4. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z1
   └─ кадр −1 ← Z3
      └─ отвод p[52] · 0 ← A4 · p[49] · сумма
         ├─ отвод p[44] · 0 ← B3 · p[40] · сумма
         │  ├─ отвод p[25] · 2060 ← B1 · p[15] · сумма
         │  │  ├─ отвод p[0] · 1 ← см. A2
         │  │  └─ вход R
         │  └─ отвод p[30] · 1 ← ↩ B3
         ├─ отвод p[39] · 0 ← B2 · p[26]
         │  └─ отвод p[19] · 3848 ← см. B1
         ├─ отвод p[37] · 0 ← A3 · p[34] · сумма
         │  ├─ отвод p[18] · 1012 ← A1 · p[11] · сумма
         │  │  ├─ отвод p[2] · 1 ← см. B2
         │  │  └─ вход L
         │  └─ отвод p[23] · 1 ← ↩ A3
         └─ отвод p[32] · 0 ← A2 · p[20]
            └─ отвод p[13] · 4812 ← см. A1
Выход R
└─ кадр −1 ← Z2
   └─ кадр −1 ← Z0
      └─ отвод p[58] · 0 ← B4 · p[54] · сумма
         ├─ отвод p[37] · 0 ← см. A3
         ├─ отвод p[32] · 0 ← см. A2
         ├─ отвод p[44] · 0 ← см. B3
         └─ отвод p[39] · 0 ← см. B2
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-56",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,0,106,0,"DRY L CH DRY LVL DB"), Graph, FourDelay, {}},
    {dial(1,0,106,0,"DRY R CH DRY LVL DB"), Graph, FourDelay, {}},
    {dial(18,0,63,42,"ROL LDLY1 ROLLOF"), Graph, FourDelay, {}},
    {dial(19,0,63,42,"ROL RDLY1 ROLLOF"), Graph, FourDelay, {}},
    {dial(16,0,112,48,"PAN L CHAN PAN"), Graph, FourDelay, {}},
    {dial(17,0,112,66,"PAN R CHAN PAN"), Graph, FourDelay, {}},
    {dial(6,0,16363,253,"DL1 L DLY1 VAL MS"), Graph, FourDelay, {}},
    {dial(2,0,106,106,"LV1 L DLY1 LVL DB"), Graph, FourDelay, {}},
    {dial(12,0,198,99,"FB1 L DLY1 FBK %"), Graph, FourDelay, {}},
    {dial(7,0,16363,515,"DL2 R DLY2 VAL MS"), Graph, FourDelay, {}},
    {dial(3,0,106,106,"LV2 R DLY2 LVL DB"), Graph, FourDelay, {}},
    {dial(13,0,198,99,"FB2 R DLY2 FBK %"), Graph, FourDelay, {}},
    {dial(8,0,16363,1203,"DL3 L DLY3 VAL MS"), Graph, FourDelay, {}},
    {dial(4,0,106,106,"LV3 L DLY3 LEV"), Graph, FourDelay, {}},
    {dial(14,0,198,136,"FB3 L-R DLY3 FBK %"), Graph, FourDelay, {}},
    {dial(9,0,16363,962,"DL4 R DLY4 VAL MS"), Graph, FourDelay, {}},
    {dial(5,0,106,106,"LV4 R DLY4 LEV"), Graph, FourDelay, {}},
    {dial(15,0,198,136,"FB4 R-L DLY4 FBK %"), Graph, FourDelay, {}},
    {dial(10,0,49,0,"FIN L FINE DLY SMP"), Graph, FourDelay, {}},
    {dial(11,0,49,0,"FIN R FINE DLY SMP"), Graph, FourDelay, {}},
    {dial(20,0,150,50,"MST DELAY MULT"), Graph, FourDelay, {}},
};

static constexpr PanelSpec panel={"480-56",21,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-56","6.6 DELAY CAVE",480,48000,2,60,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_four_voice, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
