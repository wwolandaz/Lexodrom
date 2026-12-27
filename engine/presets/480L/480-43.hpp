#pragma once
// 480L · 480-43 · 5.3 VOC WHISPERS
// Один пресет. Общая арифметика в algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_43 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.3 VOC WHISPERS
48000 Гц · входов 2 · выходов 2 · 171 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
├─ NUMBER задаёт число пар на канал, SLOPE задаёт уровни пар
├─ SIGNS задаёт полярность второго отвода каждой пары
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 48, WANDER 175.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 48        48   SPN SPIN RATE           Controller
   2       0 … 255      106   SLP SLOPE               Controller
   3       0 … 255       19   LNG LENGTH MSEC         Graph
   4       0 … 255      175   WAN WANDER              Graph · Depth
   1       0 … 9          6   NUM NUMBER              Controller
   0       0 … 127        4   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26        12   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255      206   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        44   DIF DIFFUSION           Graph · Network480
  11       0 … 255      122   IND INPUT DELAY MS      Graph · MultiFilter480
   9       0 … 255      195   MIX WET/DRY MIX         Graph · MultiFilter480
  12       0 … 63         0   HPL HIGH PASS L HZ      Graph · MultiFilter480
  13       0 … 63         0   HPR HIGH PASS R HZ      Graph · MultiFilter480
  14       0 … 1          0   SGN SIGNS 1=POS         Controller

Дерево сигнала при заводских настройках · от выхода к источникам
Многоотводная задержка. В каждом файле пресета заданы позиции и коэффициенты чтения.
Память · записей A = 8, B = 10. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[61] · 1 ← A1 · p[68] · сумма
      ├─ отвод p[31] · 3439 ← A8 · p[147] · сумма
      │  ├─ отвод p[138] · 19877 ← ↩ A8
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
      ├─ отвод p[27] · 3298 ← см. A8
      ├─ отвод p[23] · 898 ← см. A8
      ├─ отвод p[19] · 758 ← см. A8
      ├─ отвод p[15] · 617 ← см. A8
      ├─ отвод p[11] · 2737 ← см. A8
      ├─ отвод p[7] · 337 ← см. A8
      ├─ отвод p[3] · 196 ← см. A8
      ├─ кадр −1 ← Z1
      │  └─ отвод p[170] · 62 ← см. A8
      ├─ кадр −1 ← Z0 · сумма
      │  ├─ отвод p[166] · 2176 ← см. A8
      │  ├─ отвод p[162] · 85 ← см. A8
      │  ├─ отвод p[156] · 1 ← см. A8
      │  ├─ отвод p[152] · 1704 ← см. A8
      │  └─ отвод p[144] · 96 ← см. A8
      └─ отвод p[59] · 11713 ← A2 · p[77]
         └─ вход L
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[60] · 1 ← B1 · p[72] · сумма
      ├─ отвод p[37] · 1178 ← B10 · p[157] · сумма
      │  ├─ отвод p[150] · 19876 ← ↩ B10
      │  ├─ отвод p[136] · 357 ← B9 · p[145] · сумма
      │  │  ├─ отвод p[136] · 357 ← ↩ B9
      │  │  └─ отвод p[139] · 58 ← B8 · p[141] · сумма
      │  │     ├─ отвод p[123] · 131 ← см. B7
      │  │     └─ отвод p[126] · 19 ← см. B6
      │  └─ отвод p[139] · 58 ← см. B8
      ├─ отвод p[33] · 1037 ← см. B10
      ├─ отвод p[29] · 897 ← см. B10
      ├─ отвод p[25] · 3017 ← см. B10
      ├─ отвод p[21] · 616 ← см. B10
      ├─ отвод p[17] · 476 ← см. B10
      ├─ отвод p[13] · 336 ← см. B10
      ├─ отвод p[9] · 2455 ← см. B10
      ├─ отвод p[5] · 101 ← см. B10
      ├─ отвод p[1] · 2175 ← см. B10
      ├─ кадр −1 ← Z3
      │  └─ отвод p[168] · 84 ← см. B10
      ├─ кадр −1 ← Z2 · сумма
      │  ├─ отвод p[164] · 0 ← см. B10
      │  ├─ отвод p[160] · 1754 ← см. B10
      │  └─ отвод p[154] · 56 ← см. B10
      └─ отвод p[66] · 11713 ← B2 · p[89]
         └─ вход R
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
// Spatial knees of clipped readers. Columns give channel, reader,
// free floor, earlier floor, upward excursion and recovery.
static constexpr SpanContact contact[]={
    {0,2,0,47},
    {0,3,84},
    {0,4,44,-1,35},
    {0,5,61},
    {0,6,15,68},
    {0,7,62},
    {0,8,84,-1,56},
    {0,9,93},
    {0,10,87,92},
    {0,11,66},
    {1,2,0,47},
    {1,3,84},
    {1,5,101},
    {1,6,84,-1,56},
    {1,7,93},
    {1,8,87,92},
    {1,9,66},
    {1,10,45,-1,35},
    {1,11,62},
    {1,12,68},
    {1,13,50}
};
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{-279,-2520}, {-269,-2555}, {-293,-2522}, {-293,-2522}, {-282,-2522}, {-282,-2557}, {3303,85}},
    {{3405,156}, {3485,249}, {3461,249}, {3303,85}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2668279,2665752,2665750,2665602,2665999,2665975,2665734,2665734},
    {2665839,2662366,2662355,2662188,2662558,2662534,2662328,2662336}
},contact,int(std::size(contact))};
static constexpr Spin480Spec spin={48,175,-1,true,{
    {7,3,228,1,false,{
        {119,12827,29263,-1,{{152,92,144,0},{-156,90,152,0}}},
        {108,23136,20800,1,{{162,88,156,0},{-166,86,162,0}}},
        {97,18624,20713,1,{{170,84,166,0},{-3,82,170,-1}}},
        {84,9072,20605,1,{{7,160,3,0},{-11,158,7,0}}},
        {78,11232,18581,1,{{15,156,11,0},{-19,154,15,0}}},
        {71,10508,16850,1,{{23,152,19,0},{-27,150,23,0}}},
        {63,9997,15311,-1,{{31,148,27,0},{-35,146,31,0}}},
    }},
    {7,1,49,1,true,{
        {119,29263,12827,1,{{160,89,154,0},{-164,87,160,0}}},
        {108,25458,15184,1,{{168,85,164,0},{-1,83,168,0}}},
        {97,23049,12953,1,{{5,161,1,0},{-9,159,5,0}}},
        {84,9072,20667,1,{{13,157,9,0},{-17,155,13,0}}},
        {78,11232,18581,1,{{21,153,17,0},{-25,151,21,0}}},
        {71,10508,16850,1,{{29,149,25,0},{-33,147,29,0}}},
        {63,9997,15311,-1,{{37,145,33,0},{-41,143,37,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-43",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr int approach[]={1,27,31,160};
static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    opts.approach=approach;
    opts.approachCount=std::size(approach);
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,48,48,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,106,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,19,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,175,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,6,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,4,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,12,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,206,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,44,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(11,0,255,122,"IND INPUT DELAY MS"), Graph, MultiFilter480, {}},
    {dial(9,0,255,195,"MIX WET/DRY MIX"), Graph, MultiFilter480, {}},
    {dial(12,0,63,0,"HPL HIGH PASS L HZ"), Graph, MultiFilter480, {}},
    {dial(13,0,63,0,"HPR HIGH PASS R HZ"), Graph, MultiFilter480, {}},
    {dial(14,0,1,0,"SGN SIGNS 1=POS"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"480-43",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-43","5.3 VOC WHISPERS",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {0, -61}, {6, 35}, {8, -50}, {12, 35}, {14, 43}, {20, 43},
    {22, 41}, {28, 41}, {30, 39}, {36, 39},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
