#pragma once
// 480L · 480-174 · 18.4 GOLD HALL
// Один пресет. Общая арифметика в algorithms/480L/concert.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_concert(Dsp &,uint32_t,int,int);
namespace p480_174 {

static constexpr Patch dsp{kernel_480L_concert, "480L/concert", R"DSP(480L · 18.4 GOLD HALL
48000 Гц · входов 2 · выходов 2 · 214 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Две головки Concert · CHORUS 0…13 · отводы 188/192 и 199/200 · веса 205/212

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   3       0 … 9          6   RTL BASS MULTPLY        Graph · ConcertPlateBass480
   2       0 … 61        37   RTM RT MID SEC          Graph · ConcertPlateRT480
  16       0 … 63         4   XOV CROSSOVER HZ        Graph · ConcertPlateCross480
  17       0 … 63        38   RTC RT HF CUT HZ        Graph · ConcertPlateLoop480
  21       0 … 63        50   DEP DEPTH               Graph · ConcertDepth480
   4       0 … 6299     223   PDLY PRE DELAY MSEC     Graph · Predelay480
  22       0 … 13        10   CHO CHORUS              Graph · ConcertChorus480
  15       0 … 63        39   HFC HF CUTOFF HZ        Graph · ConcertPlateCut480
  19       0 … 99        82   DIF DIFFUSION           Graph · Network480
  18       0 … 99        34   DEF DEFINITION          Graph · ConcertDefinition480
   0       0 … 31        23   SIZ SIZE METERS         Graph · ConcertSize480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ConcertMix480
   8       0 … 26        24   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        22   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26         0   ECHO ECHO LEVEL 3 L>L   Graph · PreEchoLevel480
  14       0 … 26        24   LEV ECHO LEVEL 4 R>R    Graph · PreEchoLevel480
  24       0 … 26        22   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  26       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255       35   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255        5   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255        0   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255       33   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  23       0 … 255       10   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  25       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Дерево сигнала при заводских настройках · от выхода к источникам
Концертные залы. Два банка задержек, смешение каналов и цепочки накопления с 18-битным ограничением.
Память · записей A = 20, B = 20. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z3 · сумма
   ├─ отвод p[69] · 962 ← A8 · p[99]
   │  └─ вход L
   ├─ отвод p[63] · 3362 ← см. A8
   ├─ отвод p[60] · 680 ← A17 · p[180] · сумма
   │  ├─ отвод p[156] · 2894 ← A19 · p[196] · сумма
   │  │  ├─ отвод p[172] · 1029 ← A2 · p[8] · сумма
   │  │  │  ├─ кадр −1 ← Z0 · сумма
   │  │  │  │  ├─ отвод p[206] · 468 ← см. A20
   │  │  │  │  └─ отвод p[208] · 213 ← см. A16
   │  │  │  └─ кадр −1 ← Z5
   │  │  │     └─ отвод p[206] · 468 ← см. A20
   │  │  └─ отвод p[176] · 210 ← A1 · p[0]
   │  │     └─ кадр −1 ← см. Z0
   │  └─ отвод p[160] · 427 ← A13 · p[148] · сумма
   │     ├─ отвод p[126] · 759 ← A15 · p[164] · сумма
   │     │  ├─ отвод p[140] · 2407 ← A14 · p[152] · сумма
   │     │  │  ├─ отвод p[140] · 2407 ← ↩ A14
   │     │  │  └─ отвод p[144] · 207 ← см. A12
   │     │  └─ отвод p[144] · 207 ← A12 · p[136] · сумма
   │     │     ├─ отвод p[126] · 759 ← ↩ A15
   │     │     └─ отвод p[128] · 1320 ← см. A11
   │     └─ отвод p[128] · 1320 ← A11 · p[132] · сумма
   │        ├─ отвод p[116] · 609 ← A10 · p[123] · сумма
   │        │  ├─ отвод p[116] · 609 ← ↩ A10
   │        │  ├─ отвод p[106] · 371 ← см. A9
   │        │  └─ отвод p[109] · 0 ← см. A5
   │        ├─ отвод p[106] · 371 ← A9 · p[112] · сумма
   │        │  ├─ отвод p[106] · 371 ← ↩ A9
   │        │  └─ отвод p[109] · 0 ← см. A5
   │        └─ отвод p[109] · 0 ← A5 · p[47] · сумма
   │           ├─ отвод p[27] · 894 ← см. A8
   │           ├─ отвод p[24] · 1 ← см. A3
   │           ├─ кадр −1 ← см. Z7
   │           └─ отвод p[31] · 1 ← см. A4
   ├─ отвод p[46] · 240 ← B14 · p[158] · сумма
   │  ├─ отвод p[135] · 456 ← B16 · p[174] · сумма
   │  │  ├─ отвод p[151] · 2515 ← B15 · p[161] · сумма
   │  │  │  ├─ отвод p[151] · 2515 ← ↩ B15
   │  │  │  └─ отвод p[154] · 204 ← B13 · p[145] · сумма
   │  │  │     ├─ отвод p[135] · 456 ← ↩ B16
   │  │  │     └─ отвод p[138] · 1814 ← см. B12
   │  │  └─ отвод p[154] · 204 ← см. B13
   │  └─ отвод p[138] · 1814 ← B12 · p[142] · сумма
   │     ├─ отвод p[122] · 511 ← B11 · p[129] · сумма
   │     │  ├─ отвод p[122] · 511 ← ↩ B11
   │     │  ├─ отвод p[111] · 319 ← B10 · p[118] · сумма
   │     │  │  ├─ отвод p[111] · 319 ← ↩ B10
   │     │  │  └─ отвод p[114] · 0 ← см. B6
   │     │  └─ отвод p[114] · 0 ← B6 · p[54] · сумма
   │     │     ├─ отвод p[35] · 894 ← см. B9
   │     │     ├─ отвод p[33] · 1 ← см. B4
   │     │     ├─ кадр −1 ← см. Z6
   │     │     └─ отвод p[38] · 1 ← см. B5
   │     ├─ отвод p[111] · 319 ← см. B10
   │     └─ отвод p[114] · 0 ← см. B6
   ├─ отвод p[52] · 52 ← см. A13
   ├─ отвод p[44] · 1 ← см. A11
   └─ отвод p[73] · 1 ← A6 · p[84] · сумма
      ├─ отвод p[69] · 962 ← см. A8
      ├─ отвод p[63] · 3362 ← см. A8
      ├─ отвод p[60] · 680 ← см. A17
      ├─ отвод p[46] · 240 ← см. B14
      ├─ отвод p[52] · 52 ← см. A13
      ├─ отвод p[44] · 1 ← см. A11
      └─ отвод p[73] · 1 ← ↩ A6
Выход R
└─ кадр −1 ← Z4 · сумма
   ├─ отвод p[75] · 3170 ← B9 · p[107]
   │  └─ вход R
   ├─ отвод p[71] · 482 ← см. B9
   ├─ отвод p[65] · 10 ← B18 · p[190] · сумма
   │  ├─ отвод p[167] · 1660 ← B3 · p[16] · сумма
   │  │  ├─ кадр −1 ← Z2
   │  │  │  └─ отвод p[213] · 1170 ← B20 · p[203] · сумма
   │  │  │     ├─ отвод p[183] · 1797 ← см. B1
   │  │  │     └─ отвод p[186] · 180 ← см. B2
   │  │  └─ отвод p[2] · 243 ← B17 · p[177] · сумма
   │  │     ├─ отвод p[167] · 1660 ← ↩ B3
   │  │     └─ отвод p[170] · 622 ← см. B14
   │  └─ отвод p[170] · 622 ← см. B14
   ├─ отвод p[40] · 386 ← см. A13
   ├─ отвод p[58] · 581 ← см. B14
   ├─ отвод p[53] · 365 ← см. B12
   └─ отвод p[80] · 1 ← B7 · p[89] · сумма
      ├─ отвод p[75] · 3170 ← см. B9
      ├─ отвод p[71] · 482 ← см. B9
      ├─ отвод p[65] · 10 ← см. B18
      ├─ отвод p[40] · 386 ← см. A13
      ├─ отвод p[58] · 581 ← см. B14
      ├─ отвод p[53] · 365 ← см. B12
      └─ отвод p[80] · 1 ← ↩ B7
Ветвь A20 · p[210]
├─ отвод p[188] · 109 ← A18 · p[184] · сумма
│  ├─ отвод p[172] · 1029 ← см. A2
│  └─ отвод p[176] · 210 ← см. A1
└─ отвод p[192] · 110 ← см. A18
Ветвь A16 · p[168]
├─ отвод p[156] · 2894 ← см. A19
└─ отвод p[160] · 427 ← см. A13
Ветвь A3 · p[21]
├─ кадр −1 ← Z7
│  └─ отвод p[102] · 19 ← см. B18
└─ отвод p[4] · 1 ← ↩ A3
Ветвь A4 · p[42]
├─ отвод p[27] · 894 ← см. A8
├─ отвод p[24] · 1 ← см. A3
├─ кадр −1 ← см. Z7
└─ отвод p[31] · 1 ← ↩ A4
Ветвь B4 · p[28]
├─ кадр −1 ← Z6
│  └─ отвод p[95] · 1945 ← см. A17
└─ отвод p[14] · 1 ← ↩ B4
Ветвь B5 · p[49]
├─ отвод p[35] · 894 ← см. B9
├─ отвод p[33] · 1 ← см. B4
├─ кадр −1 ← см. Z6
└─ отвод p[38] · 1 ← ↩ B5
Ветвь B1 · p[6]
└─ кадр −1 ← Z1 · сумма
   ├─ отвод p[199] · 111 ← B19 · p[193] · сумма
   │  ├─ отвод p[183] · 1797 ← ↩ B1
   │  └─ отвод p[186] · 180 ← B2 · p[10] · сумма
   │     ├─ кадр −1 ← см. Z2
   │     └─ отвод p[2] · 243 ← см. B17
   └─ отвод p[200] · 110 ← см. B19
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr ConcertSpec concert={10,{{2773524,2773524},{2771552,2771506}}};

static constexpr Model movement={"480-174",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,&concert};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(3,0,9,6,"RTL BASS MULTPLY"), Graph, ConcertPlateBass480, {}},
    {dial(2,0,61,37,"RTM RT MID SEC"), Graph, ConcertPlateRT480, {}},
    {dial(16,0,63,4,"XOV CROSSOVER HZ"), Graph, ConcertPlateCross480, {}},
    {dial(17,0,63,38,"RTC RT HF CUT HZ"), Graph, ConcertPlateLoop480, {}},
    {dial(21,0,63,50,"DEP DEPTH"), Graph, ConcertDepth480, {}},
    {dial(4,0,6299,223,"PDLY PRE DELAY MSEC"), Graph, Predelay480, {}, {
        {27,40002,0}, {35,40002,0}
    }},
    {dial(22,0,13,10,"CHO CHORUS"), Graph, ConcertChorus480, {}},
    {dial(15,0,63,39,"HFC HF CUTOFF HZ"), Graph, ConcertPlateCut480, {}},
    {dial(19,0,99,82,"DIF DIFFUSION"), Graph, Network480, {
        {110, DiffuserGain, {}, -96},
        {115, DiffuserGain, {}, 192},
        {117, DiffuserGain, {}, -96},
        {120, DiffuserGain, {}, -80},
        {121, DiffuserGain, {}, 192},
        {125, DiffuserGain, {}, 160},
        {127, DiffuserGain, {}, -80},
        {134, DiffuserGain, {}, 160},
    }},
    {dial(18,0,99,34,"DEF DEFINITION"), Graph, ConcertDefinition480, {}},
    {dial(0,0,31,23,"SIZ SIZE METERS"), Graph, ConcertSize480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ConcertMix480, {}},
    {dial(8,0,26,24,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {66, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,22,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {74, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"ECHO ECHO LEVEL 3 L>L"), Graph, Normal, {
        {68, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,24,"LEV ECHO LEVEL 4 R>R"), Graph, Normal, {
        {76, PreEchoLevel480, {}},
    }},
    {dial(24,0,26,22,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {72, PreEchoLevel480, {}},
    }},
    {dial(26,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {79, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,35,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {63, PreEchoDelay480, {}, 40000},
    }},
    {dial(9,0,255,5,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {71, PreEchoDelay480, {}, 40000},
    }},
    {dial(11,0,255,0,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {67, PreEchoDelay480, {}, 40000},
    }},
    {dial(13,0,255,33,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {75, PreEchoDelay480, {}, 40000},
    }},
    {dial(23,0,255,10,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {69, PreEchoDelay480, {}, 40000},
    }},
    {dial(25,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {77, PreEchoDelay480, {}, 40000},
    }},
};

static constexpr PanelSpec panel={"480-174",24,fields,nullptr,0,0,0,651};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-174","18.4 GOLD HALL",480,48000,2,214,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_concert, {}, {
    {205, 252},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
