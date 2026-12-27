#pragma once
// 480L · 480-44 · 5.4 DOUBLER
// Один пресет. Общая арифметика в algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_44 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.4 DOUBLER
48000 Гц · входов 2 · выходов 2 · 171 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
├─ NUMBER задаёт число пар на канал, SLOPE задаёт уровни пар
├─ SIGNS задаёт полярность второго отвода каждой пары
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 44, WANDER 190.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 48        44   SPN SPIN RATE           Controller
   2       0 … 255      170   SLP SLOPE               Controller
   3       0 … 255        8   LNG LENGTH MSEC         Graph
   4       0 … 255      190   WAN WANDER              Graph · Depth
   1       0 … 9          3   NUM NUMBER              Controller
   0       0 … 127       24   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26        11   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        5   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99        82   DIF DIFFUSION           Graph · Network480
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
      ├─ отвод p[7] · 1923 ← A8 · p[147] · сумма
      │  ├─ отвод p[138] · 581 ← ↩ A8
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
      ├─ отвод p[3] · 1823 ← см. A8
      ├─ кадр −1 ← Z1
      │  └─ отвод p[170] · 1702 ← см. A8
      └─ кадр −1 ← Z0 · сумма
         ├─ отвод p[166] · 4093 ← см. A8
         ├─ отвод p[162] · 1484 ← см. A8
         ├─ отвод p[156] · 1374 ← см. A8
         ├─ отвод p[152] · 1303 ← см. A8
         └─ отвод p[144] · 1155 ← см. A8
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[60] · 1 ← B1 · p[72] · сумма
      ├─ отвод p[13] · 1957 ← B10 · p[157] · сумма
      │  ├─ отвод p[150] · 580 ← ↩ B10
      │  ├─ отвод p[136] · 357 ← B9 · p[145] · сумма
      │  │  ├─ отвод p[136] · 357 ← ↩ B9
      │  │  └─ отвод p[139] · 58 ← B8 · p[141] · сумма
      │  │     ├─ отвод p[123] · 131 ← см. B7
      │  │     └─ отвод p[126] · 19 ← см. B6
      │  └─ отвод p[139] · 58 ← см. B8
      ├─ отвод p[9] · 1812 ← см. B10
      ├─ отвод p[5] · 1702 ← см. B10
      ├─ отвод p[1] · 4092 ← см. B10
      ├─ кадр −1 ← Z3
      │  └─ отвод p[168] · 1483 ← см. B10
      └─ кадр −1 ← Z2 · сумма
         ├─ отвод p[164] · 1373 ← см. B10
         ├─ отвод p[160] · 1263 ← см. B10
         └─ отвод p[154] · 3601 ← см. B10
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
static constexpr int carryClock[2][4]={
    {2670045,2670061,2670545,2670084},
    {2666726,2666751,2667199,2666770}
};
// Spatial knees of clipped readers. Columns give channel, reader,
// free floor, earlier floor, upward excursion and recovery.
static constexpr SpanContact contact[]={
    {0,1,0,-1,39},
    {0,6,0,-1,61,51},
    {1,7,0,-1,35}
};
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{9560,6319}, {9561,6295}, {9537,6317}, {9583,6317}, {9607,6352}, {9572,6363}, {9579,6370}},
    {{9491,6271}, {9561,6328}, {9526,6282}, {9572,6363}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2670117,2670356,2670342,2670090,2670045,2670061,2670371,2670545},
    {2666757,2667039,2667025,2666757,2666751,2666763,2667025,2667212}
},contact,int(std::size(contact)),carryClock};
static constexpr Spin480Spec spin={44,190,-1,true,{
    {4,1,543,1,false,{
        {85,16240,19367,-1,{{152,92,144,0},{-156,90,152,0}}},
        {128,24249,26140,-1,{{162,88,156,0},{-166,86,162,0}}},
        {191,20628,45033,1,{{170,84,166,0},{-3,82,170,-1}}},
        {254,63875,11430,-1,{{7,160,3,0},{-11,158,7,0}}},
    }},
    {4,0,678,1,false,{
        {85,6375,21308,1,{{160,89,154,0},{-164,87,160,0}}},
        {128,18489,29068,-1,{{168,85,164,0},{-1,83,168,0}}},
        {191,30942,38975,1,{{5,161,1,0},{-9,159,5,0}}},
        {254,63720,12192,-1,{{13,157,9,0},{-17,155,13,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-44",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,48,44,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,170,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,8,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,190,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,3,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,24,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,11,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,5,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,82,"DIF DIFFUSION"), Graph, Network480, {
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

static constexpr PanelSpec panel={"480-44",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-44","5.4 DOUBLER",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {16, -47}, {151, 63},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
