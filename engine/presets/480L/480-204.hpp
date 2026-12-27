#pragma once
// 480L · 480-204 · 21.4 STADIUM
// Один пресет. Общая арифметика в algorithms/480L/six_band.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_six_band(Dsp &,uint32_t,int,int);
namespace p480_204 {

static constexpr Patch dsp{kernel_480L_six_band, "480L/six_band", R"DSP(480L · 21.4 STADIUM
48000 Гц · входов 2 · выходов 2 · 222 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   6       0 … 23        10   FR1 FREQ BND 1          Graph · BandControl
   7       0 … 23        17   FR2 FREQ BND 2          Graph · BandControl
   8       0 … 23        12   FR3 FREQ BND 3          Graph · BandControl
   9       0 … 23        11   FR4 FREQ BND 4          Graph · BandControl
  10       0 … 23        17   FR5 FREQ BND 5          Graph · BandControl
  11       0 … 23        13   FR6 FREQ BND 6          Graph · BandControl
   0       0 … 16283   5128   DL1 DELAY BAND 1 MS     Graph · BandDelay
   1       0 … 16283   1218   DL2 DELAY BAND 2 MS     Graph · BandDelay
   2       0 … 16283   1410   DL3 DELAY BAND 3 MS     Graph · BandDelay
   3       0 … 16283   5641   DL4 DELAY BAND 4 MS     Graph · BandDelay
   4       0 … 16283   1268   DL5 DELAY BAND 5 MS     Graph · BandDelay
   5       0 … 16283   1474   DL6 DELAY BAND 6 MS     Graph · BandDelay
  18       0 … 12         6   LV1 LEVEL L1 DB         Graph · BandControl
  19       0 … 12         9   LV2 LEVEL L2 DB         Graph · BandControl
  20       0 … 12        12   LV3 LEVEL L3 DB         Graph · BandControl
  21       0 … 12         6   LV4 LEVEL R1 DB         Graph · BandControl
  22       0 … 12         9   LV5 LEVEL R2 DB         Graph · BandControl
  23       0 … 12        12   LV6 LEVEL R3 DB         Graph · BandControl
  12       0 … 112       46   PN1 PAN 1               Graph · BandControl
  13       0 … 112       57   PN2 PAN 2               Graph · BandControl
  14       0 … 112       35   PN3 PAN 3               Graph · BandControl
  15       0 … 112       68   PN4 PAN 4               Graph · BandControl
  16       0 … 112       57   PN5 PAN 5               Graph · BandControl
  17       0 … 112       80   PN6 PAN 6               Graph · BandControl
  24       0 … 198      111   FB1 FDBCK1              Graph · BandControl
  26       0 … 16283   6218   FD1 FDBK DELAY 1 MS     Graph · BandControl
  25       0 … 198       87   FB4 FDBCK4              Graph · BandControl
  27       0 … 16283   6282   FD4 FDBK DELAY 4 MS     Graph · BandControl

Дерево сигнала при заводских настройках · от выхода к источникам
Шесть частотных полос с собственными задержками и панорамой. Для DL1…DL6 шаг равен четырём адресам.
Память · записей A = 16, B = 16. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4 · сумма
   ├─ отвод p[94] · 0 ← B3 · p[31] · сумма
   │  ├─ кадр −1 ← Z3 · сумма
   │  │  ├─ отвод p[190] · 0 ← B1 · p[8] · сумма
   │  │  │  ├─ кадр −1 ← ↩ Z3
   │  │  │  └─ кадр −1 ← Z2
   │  │  │     └─ отвод p[218] · 0 ← ↩ B1
   │  │  ├─ отвод p[188] · 5073 ← B9 · p[133] · сумма
   │  │  │  ├─ вход R
   │  │  │  └─ отвод p[126] · 25129 ← ↩ B9
   │  │  ├─ отвод p[178] · 1 ← B15 · p[205] · сумма
   │  │  │  ├─ отвод p[190] · 0 ← см. B1
   │  │  │  ├─ отвод p[188] · 5073 ← см. B9
   │  │  │  └─ отвод p[178] · 1 ← ↩ B15
   │  │  └─ отвод p[202] · 1 ← B16 · p[214] · сумма
   │  │     ├─ отвод p[190] · 0 ← см. B1
   │  │     ├─ отвод p[188] · 5073 ← см. B9
   │  │     ├─ отвод p[178] · 1 ← см. B15
   │  │     └─ отвод p[202] · 1 ← ↩ B16
   │  ├─ кадр −1 ← см. Z2
   │  └─ отвод p[4] · 1 ← B2 · p[20] · сумма
   │     ├─ кадр −1 ← см. Z3
   │     ├─ кадр −1 ← см. Z2
   │     └─ отвод p[4] · 1 ← ↩ B2
   ├─ отвод p[28] · 1 ← B6 · p[68] · сумма
   │  ├─ отвод p[28] · 1 ← ↩ B6
   │  ├─ отвод p[26] · 5898 ← см. B9
   │  ├─ отвод p[16] · 1 ← B4 · p[43] · сумма
   │  │  ├─ отвод p[28] · 1 ← ↩ B6
   │  │  ├─ отвод p[26] · 5898 ← см. B9
   │  │  └─ отвод p[16] · 1 ← ↩ B4
   │  ├─ отвод p[40] · 1 ← B5 · p[52] · сумма
   │  │  ├─ отвод p[28] · 1 ← ↩ B6
   │  │  ├─ отвод p[26] · 5898 ← см. B9
   │  │  ├─ отвод p[16] · 1 ← см. B4
   │  │  └─ отвод p[40] · 1 ← ↩ B5
   │  └─ отвод p[56] · 1 ← ↩ B6
   ├─ отвод p[26] · 5898 ← см. B9
   ├─ отвод p[16] · 1 ← см. B4
   ├─ отвод p[40] · 1 ← см. B5
   ├─ отвод p[56] · 1 ← см. B6
   ├─ отвод p[64] · 1 ← B7 · p[81] · сумма
   │  ├─ отвод p[28] · 1 ← см. B6
   │  ├─ отвод p[26] · 5898 ← см. B9
   │  ├─ отвод p[16] · 1 ← см. B4
   │  ├─ отвод p[40] · 1 ← см. B5
   │  ├─ отвод p[56] · 1 ← см. B6
   │  └─ отвод p[64] · 1 ← ↩ B7
   ├─ отвод p[86] · 1 ← B14 · p[193] · сумма
   │  ├─ отвод p[112] · 2 ← B12 · p[170] · сумма
   │  │  ├─ отвод p[112] · 2 ← ↩ B12
   │  │  ├─ отвод p[115] · 22566 ← см. B9
   │  │  ├─ отвод p[123] · 1 ← B10 · p[145] · сумма
   │  │  │  ├─ отвод p[112] · 2 ← ↩ B12
   │  │  │  ├─ отвод p[115] · 22566 ← см. B9
   │  │  │  └─ отвод p[123] · 1 ← ↩ B10
   │  │  ├─ отвод p[142] · 1 ← B11 · p[154] · сумма
   │  │  │  ├─ отвод p[112] · 2 ← ↩ B12
   │  │  │  ├─ отвод p[115] · 22566 ← см. B9
   │  │  │  ├─ отвод p[123] · 1 ← см. B10
   │  │  │  └─ отвод p[142] · 1 ← ↩ B11
   │  │  └─ отвод p[158] · 1 ← ↩ B12
   │  ├─ отвод p[115] · 22566 ← см. B9
   │  ├─ отвод p[123] · 1 ← см. B10
   │  ├─ отвод p[142] · 1 ← см. B11
   │  ├─ отвод p[158] · 1 ← см. B12
   │  └─ отвод p[166] · 1 ← B13 · p[182] · сумма
   │     ├─ отвод p[112] · 2 ← см. B12
   │     ├─ отвод p[115] · 22566 ← см. B9
   │     ├─ отвод p[123] · 1 ← см. B10
   │     ├─ отвод p[142] · 1 ← см. B11
   │     ├─ отвод p[158] · 1 ← см. B12
   │     └─ отвод p[166] · 1 ← ↩ B13
   ├─ отвод p[96] · 0 ← A8 · p[78] · сумма
   │  ├─ отвод p[18] · 1 ← A6 · p[61] · сумма
   │  │  ├─ отвод p[18] · 1 ← ↩ A6
   │  │  ├─ отвод p[14] · 5642 ← A9 · p[128] · сумма
   │  │  │  ├─ вход L
   │  │  │  └─ отвод p[117] · 24874 ← ↩ A9
   │  │  ├─ отвод p[6] · 1 ← A4 · p[37] · сумма
   │  │  │  ├─ отвод p[18] · 1 ← ↩ A6
   │  │  │  ├─ отвод p[14] · 5642 ← см. A9
   │  │  │  └─ отвод p[6] · 1 ← ↩ A4
   │  │  ├─ отвод p[34] · 1 ← A5 · p[46] · сумма
   │  │  │  ├─ отвод p[18] · 1 ← ↩ A6
   │  │  │  ├─ отвод p[14] · 5642 ← см. A9
   │  │  │  ├─ отвод p[6] · 1 ← см. A4
   │  │  │  └─ отвод p[34] · 1 ← ↩ A5
   │  │  └─ отвод p[49] · 1 ← ↩ A6
   │  ├─ отвод p[14] · 5642 ← см. A9
   │  ├─ отвод p[6] · 1 ← см. A4
   │  ├─ отвод p[34] · 1 ← см. A5
   │  ├─ отвод p[49] · 1 ← см. A6
   │  └─ отвод p[58] · 1 ← A7 · p[71] · сумма
   │     ├─ отвод p[18] · 1 ← см. A6
   │     ├─ отвод p[14] · 5642 ← см. A9
   │     ├─ отвод p[6] · 1 ← см. A4
   │     ├─ отвод p[34] · 1 ← см. A5
   │     ├─ отвод p[49] · 1 ← см. A6
   │     └─ отвод p[58] · 1 ← ↩ A7
   ├─ отвод p[66] · 0 ← A3 · p[23] · сумма
   │  ├─ кадр −1 ← Z0 · сумма
   │  │  ├─ отвод p[180] · 0 ← A1 · p[1]
   │  │  │  └─ кадр −1 ← ↩ Z0
   │  │  ├─ отвод p[176] · 4873 ← см. A9
   │  │  ├─ отвод p[168] · 1 ← A15 · p[199] · сумма
   │  │  │  ├─ отвод p[180] · 0 ← см. A1
   │  │  │  ├─ отвод p[176] · 4873 ← см. A9
   │  │  │  └─ отвод p[168] · 1 ← ↩ A15
   │  │  ├─ отвод p[196] · 1 ← A16 · p[208] · сумма
   │  │  │  ├─ отвод p[180] · 0 ← см. A1
   │  │  │  ├─ отвод p[176] · 4873 ← см. A9
   │  │  │  ├─ отвод p[168] · 1 ← см. A15
   │  │  │  └─ отвод p[196] · 1 ← ↩ A16
   │  │  └─ отвод p[211] · 0 ← см. A1
   │  └─ кадр −1 ← Z1
   │     └─ отвод p[220] · 0 ← A2 · p[11] · сумма
   │        ├─ кадр −1 ← см. Z0
   │        └─ кадр −1 ← ↩ Z1
   └─ отвод p[88] · 1 ← A14 · p[185] · сумма
      ├─ отвод p[105] · 2 ← A12 · p[163] · сумма
      │  ├─ отвод p[105] · 2 ← ↩ A12
      │  ├─ отвод p[108] · 20514 ← см. A9
      │  ├─ отвод p[121] · 1 ← A10 · p[139] · сумма
      │  │  ├─ отвод p[105] · 2 ← ↩ A12
      │  │  ├─ отвод p[108] · 20514 ← см. A9
      │  │  └─ отвод p[121] · 1 ← ↩ A10
      │  ├─ отвод p[136] · 1 ← A11 · p[148] · сумма
      │  │  ├─ отвод p[105] · 2 ← ↩ A12
      │  │  ├─ отвод p[108] · 20514 ← см. A9
      │  │  ├─ отвод p[121] · 1 ← см. A10
      │  │  └─ отвод p[136] · 1 ← ↩ A11
      │  └─ отвод p[151] · 1 ← ↩ A12
      ├─ отвод p[108] · 20514 ← см. A9
      ├─ отвод p[121] · 1 ← см. A10
      ├─ отвод p[136] · 1 ← см. A11
      ├─ отвод p[151] · 1 ← см. A12
      └─ отвод p[160] · 1 ← A13 · p[173] · сумма
         ├─ отвод p[105] · 2 ← см. A12
         ├─ отвод p[108] · 20514 ← см. A9
         ├─ отвод p[121] · 1 ← см. A10
         ├─ отвод p[136] · 1 ← см. A11
         ├─ отвод p[151] · 1 ← см. A12
         └─ отвод p[160] · 1 ← ↩ A13
Выход R
└─ кадр −1 ← Z5 · сумма
   ├─ отвод p[84] · 0 ← см. A3
   ├─ отвод p[18] · 1 ← см. A6
   ├─ отвод p[14] · 5642 ← см. A9
   ├─ отвод p[6] · 1 ← см. A4
   ├─ отвод p[34] · 1 ← см. A5
   ├─ отвод p[49] · 1 ← см. A6
   ├─ отвод p[58] · 1 ← см. A7
   ├─ отвод p[74] · 1 ← см. A14
   ├─ отвод p[103] · 0 ← B8 · p[90] · сумма
   │  ├─ отвод p[28] · 1 ← см. B6
   │  ├─ отвод p[26] · 5898 ← см. B9
   │  ├─ отвод p[16] · 1 ← см. B4
   │  ├─ отвод p[40] · 1 ← см. B5
   │  ├─ отвод p[56] · 1 ← см. B6
   │  └─ отвод p[64] · 1 ← см. B7
   ├─ отвод p[76] · 0 ← см. B3
   └─ отвод p[98] · 1 ← см. B14
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-204",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(6,0,23,10,"FR1 FREQ BND 1"), Graph, BandControl, {}},
    {dial(7,0,23,17,"FR2 FREQ BND 2"), Graph, BandControl, {}},
    {dial(8,0,23,12,"FR3 FREQ BND 3"), Graph, BandControl, {}},
    {dial(9,0,23,11,"FR4 FREQ BND 4"), Graph, BandControl, {}},
    {dial(10,0,23,17,"FR5 FREQ BND 5"), Graph, BandControl, {}},
    {dial(11,0,23,13,"FR6 FREQ BND 6"), Graph, BandControl, {}},
    {dial(0,0,16283,5128,"DL1 DELAY BAND 1 MS"), Graph, BandDelay, {
        {108, BandTap, {}},
    }},
    {dial(1,0,16283,1218,"DL2 DELAY BAND 2 MS"), Graph, BandDelay, {
        {176, BandTap, {}},
    }},
    {dial(2,0,16283,1410,"DL3 DELAY BAND 3 MS"), Graph, BandDelay, {
        {14, BandTap, {}},
    }},
    {dial(3,0,16283,5641,"DL4 DELAY BAND 4 MS"), Graph, BandDelay, {
        {115, BandTap, {}},
    }},
    {dial(4,0,16283,1268,"DL5 DELAY BAND 5 MS"), Graph, BandDelay, {
        {188, BandTap, {}},
    }},
    {dial(5,0,16283,1474,"DL6 DELAY BAND 6 MS"), Graph, BandDelay, {
        {26, BandTap, {}},
    }},
    {dial(18,0,12,6,"LV1 LEVEL L1 DB"), Graph, BandControl, {}},
    {dial(19,0,12,9,"LV2 LEVEL L2 DB"), Graph, BandControl, {}},
    {dial(20,0,12,12,"LV3 LEVEL L3 DB"), Graph, BandControl, {}},
    {dial(21,0,12,6,"LV4 LEVEL R1 DB"), Graph, BandControl, {}},
    {dial(22,0,12,9,"LV5 LEVEL R2 DB"), Graph, BandControl, {}},
    {dial(23,0,12,12,"LV6 LEVEL R3 DB"), Graph, BandControl, {}},
    {dial(12,0,112,46,"PN1 PAN 1"), Graph, BandControl, {}},
    {dial(13,0,112,57,"PN2 PAN 2"), Graph, BandControl, {}},
    {dial(14,0,112,35,"PN3 PAN 3"), Graph, BandControl, {}},
    {dial(15,0,112,68,"PN4 PAN 4"), Graph, BandControl, {}},
    {dial(16,0,112,57,"PN5 PAN 5"), Graph, BandControl, {}},
    {dial(17,0,112,80,"PN6 PAN 6"), Graph, BandControl, {}},
    {dial(24,0,198,111,"FB1 FDBCK1"), Graph, BandControl, {}},
    {dial(26,0,16283,6218,"FD1 FDBK DELAY 1 MS"), Graph, BandControl, {}},
    {dial(25,0,198,87,"FB4 FDBCK4"), Graph, BandControl, {}},
    {dial(27,0,16283,6282,"FD4 FDBK DELAY 4 MS"), Graph, BandControl, {}},
};

static constexpr PanelSpec panel={"480-204",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-204","21.4 STADIUM",480,48000,2,222,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_six_band, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
