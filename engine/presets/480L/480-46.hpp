#pragma once
// 480L · 480-46 · 5.6 REBOUND
// Один пресет. Общая арифметика в algorithms/480L/multitap.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_multitap(Dsp &,uint32_t,int,int);
namespace p480_46 {

static constexpr Patch dsp{kernel_480L_multitap, "480L/multitap", R"DSP(480L · 5.6 REBOUND
48000 Гц · входов 2 · выходов 2 · 171 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
├─ NUMBER задаёт число пар на канал, SLOPE задаёт уровни пар
├─ SIGNS задаёт полярность второго отвода каждой пары
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 48, WANDER 246.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   5       0 … 48        48   SPN SPIN RATE           Controller
   2       0 … 255      254   SLP SLOPE               Controller
   3       0 … 255      222   LNG LENGTH MSEC         Graph
   4       0 … 255      246   WAN WANDER              Graph · Depth
   1       0 … 9          9   NUM NUMBER              Controller
   0       0 … 127      127   PDL PREDELAY MSEC       Graph
   6       0 … 63         0   MON INP BLEND           Graph · MultiFilter480
   8       0 … 26        16   FBL FEEDBACK LVL        Graph · MultiFilter480
   7       0 … 255        0   FBD FEEDBACK DLY MS     Graph · MultiFilter480
  10       0 … 99         0   DIF DIFFUSION           Graph · Network480
  11       0 … 255       61   IND INPUT DELAY MS      Graph · MultiFilter480
   9       0 … 255      164   MIX WET/DRY MIX         Graph · MultiFilter480
  12       0 … 63         0   HPL HIGH PASS L HZ      Graph · MultiFilter480
  13       0 … 63         0   HPR HIGH PASS R HZ      Graph · MultiFilter480
  14       0 … 1          0   SGN SIGNS 1=POS         Controller

Дерево сигнала при заводских настройках · от выхода к источникам
Многоотводная задержка. В каждом файле пресета заданы позиции и коэффициенты чтения.
Память · записей A = 8, B = 10. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[61] · 1 ← A1 · p[68] · сумма
      ├─ отвод p[55] · 31907 ← A8 · p[147] · сумма
      │  ├─ отвод p[138] · 101 ← ↩ A8
      │  └─ отвод p[125] · 503 ← A7 · p[133]
      │     └─ отвод p[115] · 188 ← A6 · p[120]
      │        └─ отвод p[104] · 59 ← см. A5
      ├─ отвод p[51] · 30846 ← см. A8
      ├─ отвод p[47] · 29663 ← см. A8
      ├─ отвод p[43] · 31937 ← см. A8
      ├─ отвод p[39] · 27420 ← см. A8
      ├─ отвод p[35] · 26298 ← см. A8
      ├─ отвод p[31] · 25176 ← см. A8
      ├─ отвод p[27] · 24055 ← см. A8
      ├─ отвод p[23] · 102 ← см. A8
      ├─ отвод p[19] · 102 ← см. A8
      ├─ отвод p[15] · 102 ← см. A8
      ├─ отвод p[11] · 102 ← см. A8
      ├─ отвод p[7] · 102 ← см. A8
      ├─ отвод p[3] · 102 ← см. A8
      ├─ кадр −1 ← Z1
      │  └─ отвод p[170] · 101 ← см. A8
      ├─ кадр −1 ← Z0 · сумма
      │  ├─ отвод p[166] · 101 ← см. A8
      │  ├─ отвод p[162] · 101 ← см. A8
      │  ├─ отвод p[156] · 101 ← см. A8
      │  ├─ отвод p[152] · 101 ← см. A8
      │  └─ отвод p[144] · 101 ← см. A8
      └─ отвод p[59] · 5857 ← A2 · p[77]
         └─ вход L
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[60] · 1 ← B1 · p[72] · сумма
      ├─ отвод p[63] · 31906 ← B10 · p[157] · сумма
      │  ├─ отвод p[150] · 100 ← ↩ B10
      │  └─ отвод p[136] · 357 ← B9 · p[145]
      │     └─ отвод p[139] · 58 ← B8 · p[141]
      │        └─ отвод p[123] · 131 ← см. B7
      ├─ отвод p[57] · 30845 ← см. B10
      ├─ отвод p[53] · 29662 ← см. B10
      ├─ отвод p[49] · 31936 ← см. B10
      ├─ отвод p[45] · 27419 ← см. B10
      ├─ отвод p[41] · 26297 ← см. B10
      ├─ отвод p[37] · 25175 ← см. B10
      ├─ отвод p[33] · 24054 ← см. B10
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
      ├─ кадр −1 ← Z2 · сумма
      │  ├─ отвод p[164] · 100 ← см. B10
      │  ├─ отвод p[160] · 100 ← см. B10
      │  └─ отвод p[154] · 100 ← см. B10
      └─ отвод p[66] · 5857 ← B2 · p[89]
         └─ вход R
Ветвь A5 · p[110]
├─ вход R
├─ вход L
├─ отвод p[80] · 1 ← A3 · p[86]
│  └─ отвод p[80] · 1 ← ↩ A3
└─ отвод p[92] · 1 ← A4 · p[99]
   └─ отвод p[92] · 1 ← ↩ A4
Ветвь B7 · p[131]
└─ отвод p[126] · 19 ← B6 · p[128]
   └─ отвод p[113] · 41 ← B5 · p[118] · сумма
      ├─ вход R
      ├─ вход L
      ├─ отвод p[85] · 1 ← B3 · p[97]
      │  └─ отвод p[85] · 1 ← ↩ B3
      └─ отвод p[102] · 1 ← B4 · p[108]
         └─ отвод p[102] · 1 ← ↩ B4
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and ring offset from the computed center.
// Motion clock offsets from 2660000 ticks (1/80 frame each). L/R by SPIN octave, then WANDER slope.
static constexpr MultiClock motionClock={
    {{2376,-845}, {2351,-846}, {2350,-846}, {2812,-398}, {2823,-398}, {2788,-422}, {2795,-415}},
    {{2658,-554}, {2384,-865}, {2681,-540}, {2795,-415}}
};
// Gain budgets in 1/80-frame ticks for span bit counts 0 and 2..8.
static constexpr SpanClock spanClock={{
    {2662943,2663152,2663083,2663115,2663121,2663089,2663089,2663089},
    {2659703,2659932,2659854,2659885,2659911,2659868,2659900,2659914}
}};
static constexpr Spin480Spec spin={48,246,-1,true,{
    {10,9,479,1,false,{
        {6,28072,9912,-1,{{152,92,144,0},{-156,90,152,0}}},
        {10,58436,15832,-1,{{162,88,156,0},{-166,86,162,0}}},
        {15,50888,23108,-1,{{170,84,166,0},{-3,82,170,-1}}},
        {23,33042,14536,-1,{{7,160,3,0},{-11,158,7,0}}},
        {34,16096,14688,-1,{{15,156,11,0},{-19,154,15,0}}},
        {52,1007,13505,-1,{{23,152,19,0},{-27,150,23,0}}},
        {78,7665,19648,-1,{{31,148,27,0},{-35,146,31,0}}},
        {118,27164,17708,1,{{39,144,35,0},{-43,142,39,0}}},
        {176,42040,17600,-1,{{47,140,43,0},{-51,138,47,0}}},
        {254,31873,55772,-1,{{55,136,51,0},{-59,134,55,0}}},
    }},
    {10,4,194,0,false,{
        {6,59178,12264,-1,{{160,89,154,0},{-164,87,160,0}}},
        {10,52657,17880,-1,{{168,85,164,0},{-1,83,168,0}}},
        {15,40579,28996,-1,{{5,161,1,0},{-9,159,5,0}}},
        {23,33042,14536,-1,{{13,157,9,0},{-17,155,13,0}}},
        {34,16096,14552,-1,{{21,153,17,0},{-25,151,21,0}}},
        {52,1215,13498,-1,{{29,149,25,0},{-33,147,29,0}}},
        {78,7977,19600,-1,{{37,145,33,0},{-41,143,37,0}}},
        {118,26996,18180,1,{{45,141,41,0},{-49,139,45,0}}},
        {176,42293,16896,-1,{{53,137,49,0},{-57,135,53,0}}},
        {254,21713,61830,-1,{{63,133,57,0},{-66,131,63,0}}},
    }}
},nullptr,&spanClock,&motionClock};
static constexpr Model movement={"480-46",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(5,0,48,48,"SPN SPIN RATE"), Controller, Normal, {}},
    {dial(2,0,255,254,"SLP SLOPE"), Controller, Normal, {}},
    {dial(3,0,255,222,"LNG LENGTH MSEC"), Graph, Normal, {}},
    {dial(4,0,255,246,"WAN WANDER"), Graph, Depth, {}},
    {dial(1,0,9,9,"NUM NUMBER"), Controller, Normal, {}},
    {dial(0,0,127,127,"PDL PREDELAY MSEC"), Graph, Normal, {}},
    {dial(6,0,63,0,"MON INP BLEND"), Graph, MultiFilter480, {}},
    {dial(8,0,26,16,"FBL FEEDBACK LVL"), Graph, MultiFilter480, {}},
    {dial(7,0,255,0,"FBD FEEDBACK DLY MS"), Graph, MultiFilter480, {}},
    {dial(10,0,99,0,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(11,0,255,61,"IND INPUT DELAY MS"), Graph, MultiFilter480, {}},
    {dial(9,0,255,164,"MIX WET/DRY MIX"), Graph, MultiFilter480, {}},
    {dial(12,0,63,0,"HPL HIGH PASS L HZ"), Graph, MultiFilter480, {}},
    {dial(13,0,63,0,"HPR HIGH PASS R HZ"), Graph, MultiFilter480, {}},
    {dial(14,0,1,0,"SGN SIGNS 1=POS"), Controller, Normal, {}},
};

static constexpr PanelSpec panel={"480-46",15,fields,nullptr,0,0,0,788};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-46","5.6 REBOUND",480,48000,2,171,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layout480L_multitap, {}, {
    {20, 63}, {24, -56}, {28, 4}, {36, 31}, {44, 105}, {48, -71},
    {54, 124}, {58, -214}, {165, -61},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
