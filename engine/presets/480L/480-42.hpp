#pragma once
// 480L · 480-42 · 5.2 SURFIN
// Один пресет. Общая арифметика в algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_42 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.2 SURFIN
48000 Гц · входов 2 · выходов 2 · 171 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
├─ NUMBER задаёт число пар на канал, SLOPE задаёт уровни пар
├─ SIGNS задаёт полярность второго отвода каждой пары
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 44, WANDER 26.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 48        44   SPN SPIN RATE           Controller
   2       0 … 255      247   SLP SLOPE               Controller
   3       0 … 255        0   LNG LENGTH MSEC         Graph
   4       0 … 255       26   WAN WANDER              Graph · Depth
   1       0 … 9          9   NUM NUMBER              Controller
   0       0 … 127       10   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26         0   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        0   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        64   DIF DIFFUSION           Graph · Network480
  11       0 … 255        0   IND INPUT DELAY MS      Graph · MultiFilter480
   9       0 … 255      255   MIX WET/DRY MIX         Graph · MultiFilter480
  12       0 … 63         0   HPL HIGH PASS L HZ      Graph · MultiFilter480
  13       0 … 63         0   HPR HIGH PASS R HZ      Graph · MultiFilter480
  14       0 … 1          0   SGN SIGNS 1=POS         Controller

Дерево сигнала при заводских настройках · от выхода к источникам
Многоотводная задержка. В каждом файле пресета заданы позиции и коэффициенты чтения.
Память · записей A = 8, B = 10. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[61] · 1 ← A1 · p[68] · сумма
      ├─ отвод p[55] · 1019 ← A8 · p[147] · сумма
      │  ├─ отвод p[125] · 503 ← A7 · p[133] · сумма
      │  │  ├─ отвод p[125] · 503 ← ↩ A7
      │  │  ├─ отвод p[115] · 188 ← A6 · p[120] · сумма
      │  │  │  ├─ отвод p[115] · 188 ← ↩ A6
      │  │  │  ├─ отвод p[104] · 59 ← см. A5
      │  │  │  ├─ вход R
      │  │  │  ├─ вход L
      │  │  │  ├─ отвод p[80] · 1 ← см. A3
      │  │  │  └─ отвод p[92] · 1 ← см. A4
      │  │  ├─ отвод p[104] · 59 ← A5 · p[110] · сумма
      │  │  │  ├─ отвод p[104] · 59 ← ↩ A5
      │  │  │  ├─ вход R
      │  │  │  ├─ вход L
      │  │  │  ├─ отвод p[80] · 1 ← см. A3
      │  │  │  └─ отвод p[92] · 1 ← см. A4
      │  │  ├─ вход R
      │  │  ├─ вход L
      │  │  ├─ отвод p[80] · 1 ← A3 · p[86]
      │  │  │  └─ отвод p[80] · 1 ← ↩ A3
      │  │  └─ отвод p[92] · 1 ← A4 · p[99]
      │  │     └─ отвод p[92] · 1 ← ↩ A4
      │  ├─ отвод p[115] · 188 ← см. A6
      │  ├─ отвод p[104] · 59 ← см. A5
      │  ├─ вход R
      │  ├─ вход L
      │  ├─ отвод p[80] · 1 ← см. A3
      │  └─ отвод p[92] · 1 ← см. A4
      ├─ отвод p[51] · 1080 ← см. A8
      ├─ отвод p[47] · 1019 ← см. A8
      ├─ отвод p[43] · 1019 ← см. A8
      ├─ отвод p[39] · 1019 ← см. A8
      ├─ отвод p[35] · 1019 ← см. A8
      ├─ отвод p[31] · 1019 ← см. A8
      ├─ отвод p[27] · 1019 ← см. A8
      ├─ отвод p[23] · 102 ← см. A8
      ├─ отвод p[19] · 102 ← см. A8
      ├─ отвод p[15] · 102 ← см. A8
      ├─ отвод p[11] · 102 ← см. A8
      ├─ отвод p[7] · 102 ← см. A8
      ├─ отвод p[3] · 102 ← см. A8
      ├─ кадр −1 ← Z1
      │  └─ отвод p[170] · 101 ← см. A8
      └─ кадр −1 ← Z0 · сумма
         ├─ отвод p[166] · 101 ← см. A8
         ├─ отвод p[162] · 101 ← см. A8
         ├─ отвод p[156] · 101 ← см. A8
         ├─ отвод p[152] · 101 ← см. A8
         └─ отвод p[144] · 101 ← см. A8
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[60] · 1 ← B1 · p[72] · сумма
      ├─ отвод p[63] · 1018 ← B10 · p[157] · сумма
      │  ├─ отвод p[136] · 357 ← B9 · p[145] · сумма
      │  │  ├─ отвод p[136] · 357 ← ↩ B9
      │  │  └─ отвод p[139] · 58 ← B8 · p[141] · сумма
      │  │     ├─ отвод p[123] · 131 ← см. B7
      │  │     └─ отвод p[126] · 19 ← см. B6
      │  └─ отвод p[139] · 58 ← см. B8
      ├─ отвод p[57] · 1079 ← см. B10
      ├─ отвод p[53] · 1018 ← см. B10
      ├─ отвод p[49] · 1018 ← см. B10
      ├─ отвод p[45] · 1018 ← см. B10
      ├─ отвод p[41] · 1018 ← см. B10
      ├─ отвод p[37] · 1018 ← см. B10
      ├─ отвод p[33] · 1018 ← см. B10
      ├─ отвод p[29] · 101 ← см. B10
      ├─ отвод p[25] · 101 ← см. B10
      ├─ отвод p[21] · 101 ← см. B10
      ├─ отвод p[17] · 101 ← см. B10
      ├─ отвод p[13] · 101 ← см. B10
      ├─ отвод p[9] · 101 ← см. B10
      ├─ отвод p[5] · 101 ← см. B10
      ├─ отвод p[1] · 101 ← см. B10
      ├─ кадр −1 ← Z3
      │  └─ отвод p[168] · 100 ← см. B10
      └─ кадр −1 ← Z2 · сумма
         ├─ отвод p[164] · 100 ← см. B10
         ├─ отвод p[160] · 100 ← см. B10
         └─ отвод p[154] · 100 ← см. B10
Ветвь B7 · p[131]
├─ отвод p[123] · 131 ← ↩ B7
└─ отвод p[126] · 19 ← B6 · p[128] · сумма
   ├─ отвод p[113] · 41 ← B5 · p[118] · сумма
   │  ├─ отвод p[113] · 41 ← ↩ B5
   │  ├─ вход R
   │  ├─ вход L
   │  ├─ отвод p[85] · 1 ← B3 · p[97]
   │  │  └─ отвод p[85] · 1 ← ↩ B3
   │  └─ отвод p[102] · 1 ← B4 · p[108]
   │     └─ отвод p[102] · 1 ← ↩ B4
   ├─ вход R
   ├─ вход L
   ├─ отвод p[85] · 1 ← см. B3
   └─ отвод p[102] · 1 ← см. B4
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and ring offset from the computed center.
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{5536,3522}, {5513,3522}, {5513,3522}, {5513,3544}, {339,-1886}, {339,-1875}, {335,-1868}},
    {{123,-2118}, {339,-1875}, {4258,1046}, {191,-2058}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2660555,2660359,2660270,2660339,2664089,2660062,2660110,2660150},
    {2658341,2658146,2658027,2658097,2660857,2657823,2657857,2657937}
}};
static constexpr Spin480Spec spin={44,26,-1,true,{
    {10,1,181,0,false,{
        {8,28927,10448,-1,{{152,92,144,0},{-156,90,152,0}}},
        {12,60688,14428,-1,{{162,88,156,0},{-166,86,162,0}}},
        {18,54355,21002,-1,{{170,84,166,0},{-3,82,170,-1}}},
        {26,35739,9542,-1,{{7,160,3,0},{-11,158,7,0}}},
        {39,20824,18759,-1,{{15,156,11,0},{-19,154,15,0}}},
        {58,13421,14848,-1,{{23,152,19,0},{-27,150,23,0}}},
        {84,21432,2268,-1,{{31,148,27,0},{-35,146,31,0}}},
        {122,9455,30700,-1,{{39,144,35,0},{-43,142,39,0}}},
        {179,22554,40792,1,{{47,140,43,0},{-51,138,47,0}}},
        {254,55464,30695,1,{{55,136,51,0},{-59,134,55,0}}},
    }},
    {10,8,177,1,false,{
        {8,60812,12264,-1,{{160,89,154,0},{-164,87,160,0}}},
        {12,55392,16476,-1,{{168,85,164,0},{-1,83,168,0}}},
        {18,45841,26890,-1,{{5,161,1,0},{-9,159,5,0}}},
        {26,35739,9542,-1,{{13,157,9,0},{-17,155,13,0}}},
        {39,20824,18759,-1,{{21,153,17,0},{-25,151,21,0}}},
        {58,13421,14848,-1,{{29,149,25,0},{-33,147,29,0}}},
        {84,21432,2268,-1,{{37,145,33,0},{-41,143,37,0}}},
        {122,9455,30700,-1,{{45,141,41,0},{-49,139,45,0}}},
        {179,22017,40792,1,{{53,137,49,0},{-57,135,53,0}}},
        {254,60869,22313,1,{{63,133,57,0},{-66,131,63,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,48,44,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,247,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,0,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,26,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,9,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,10,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,0,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,0,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,64,"DIF DIFFUSION"), Graph, Network480, {
        {107, DiffuserGain, {}, 112},
        {114, DiffuserGain, {}, -224},
        {116, DiffuserGain, {}, 112},
        {117, DiffuserGain, {}, 96},
        {122, DiffuserGain, {}, -224},
        {124, DiffuserGain, {}, -192},
        {127, DiffuserGain, {}, 96},
        {130, DiffuserGain, {}, 80},
        {135, DiffuserGain, {}, -192},
        {137, DiffuserGain, {}, -160},
        {140, DiffuserGain, {}, 80},
        {149, DiffuserGain, {}, -160},
    }},
    {dial(11,0,255,0,"IND INPUT DELAY MS"), Graph, MultiFilter480, {}},
    {dial(9,0,255,255,"MIX WET/DRY MIX"), Graph, MultiFilter480, {}},
    {dial(12,0,63,0,"HPL HIGH PASS L HZ"), Graph, MultiFilter480, {}},
    {dial(13,0,63,0,"HPR HIGH PASS R HZ"), Graph, MultiFilter480, {}},
    {dial(14,0,1,0,"SGN SIGNS 1=POS"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"480-42",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-42","5.2 SURFIN",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {4, 179}, {22, 52}, {34, -8}, {38, 36}, {42, -119}, {52, 86},
    {56, -160}, {62, 237}, {65, -87}, {163, -47},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
