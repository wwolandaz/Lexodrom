#pragma once
// 480L · 480-102 · 11.2 LG RHALL+STG
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_102 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.2 LG RHALL+STG
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 99, SIZE 37.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        44   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255      120   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      167   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        37   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        23   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          5   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        16   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        27   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        65   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26        17   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26        17   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26        18   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26        18   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       99   WND WANDER                  Graph · Depth
   7       0 … 205        7   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205       10   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205       20   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205       24   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255        0   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Дерево сигнала при заводских настройках · от выхода к источникам
Random Hall. SPIN задаёт скорость смены весов, WANDER сдвигает затихшие отводы.
Память · записей A = 18, B = 19. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[107] · 1 ← A5 · p[125] · сумма
      ├─ отвод p[101] · 674 ← A9 · p[159] · сумма
      │  ├─ отвод p[145] · 703 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 703 ← ↩ A8
      │  │  ├─ отвод p[130] · 427 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 427 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 427 ← см. A7
      │  └─ вход L
      ├─ отвод p[93] · 4520 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 550 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 1809 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 1809 ← ↩ A14
      │  │  │  └─ отвод p[207] · 38 ← см. A16
      │  │  └─ отвод p[207] · 38 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 550 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← см. A9
      │     └─ отвод p[192] · 5908 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 2166 ← см. A2
      │        ├─ отвод p[1] · 5342 ← см. A9
      │        ├─ кадр −1 ← см. Z1
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[47] · 1922 ← B7 · p[133] · сумма
      │  ├─ отвод p[119] · 580 ← B6 · p[127] · сумма
      │  │  ├─ отвод p[119] · 580 ← ↩ B6
      │  │  └─ отвод p[120] · 10 ← B10 · p[154] · сумма
      │  │     ├─ отвод p[139] · 370 ← см. B9
      │  │     └─ вход R
      │  └─ отвод p[120] · 10 ← см. B10
      ├─ отвод p[45] · 2166 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 398 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 3146 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 3146 ← ↩ B15
      │  │  │  └─ отвод p[201] · 38 ← см. B17
      │  │  └─ отвод p[201] · 38 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 398 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 576 ← см. B7
      │     └─ отвод p[186] · 5927 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 2147 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 2271 ← см. B15
      ├─ отвод p[39] · 5301 ← см. B3
      ├─ отвод p[35] · 1909 ← см. B3
      ├─ отвод p[33] · 731 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 2147 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[249] · 8834 ← см. B7
      │  │  ├─ отвод p[233] · 1 ← B19 · p[246] · сумма
      │  │  │  ├─ отвод p[233] · 1 ← ↩ B19
      │  │  │  └─ отвод p[230] · 8123 ← см. B13
      │  │  └─ отвод p[230] · 8123 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 1111 ← см. B12
      │  │     ├─ отвод p[162] · 13581 ← см. B7
      │  │     ├─ отвод p[158] · 2946 ← см. B7
      │  │     ├─ отвод p[132] · 4519 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 6681 ← см. B13
      ├─ отвод p[19] · 2773 ← см. B13
      ├─ отвод p[84] · 1974 ← см. A17
      ├─ отвод p[81] · 542 ← см. A14
      ├─ отвод p[77] · 3686 ← см. A3
      ├─ отвод p[73] · 2071 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 2166 ← ↩ A2
      │  ├─ отвод p[1] · 5342 ← см. A9
      │  ├─ кадр −1 ← Z1 · сумма
      │  │  ├─ отвод p[239] · 6850 ← A12 · p[195] · сумма
      │  │  │  ├─ отвод p[178] · 1225 ← см. A11
      │  │  │  ├─ отвод p[168] · 10770 ← см. A9
      │  │  │  ├─ отвод p[164] · 1566 ← см. A9
      │  │  │  ├─ отвод p[147] · 4493 ← см. B18
      │  │  │  └─ отвод p[171] · 1 ← см. A10
      │  │  └─ отвод p[235] · 1 ← A18 · p[251] · сумма
      │  │     ├─ отвод p[239] · 6850 ← см. A12
      │  │     └─ отвод p[235] · 1 ← ↩ A18
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 6850 ← см. A12
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ отвод p[1] · 5342 ← см. A9
      │     ├─ кадр −1 ← см. Z1
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 5844 ← см. A12
      ├─ отвод p[67] · 3548 ← см. A12
      ├─ отвод p[61] · 206 ← см. A12
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[101] · 674 ← см. A9
         ├─ отвод p[93] · 4520 ← см. A17
         ├─ отвод p[47] · 1922 ← см. B7
         ├─ отвод p[45] · 2166 ← см. B18
         ├─ отвод p[41] · 2271 ← см. B15
         ├─ отвод p[39] · 5301 ← см. B3
         ├─ отвод p[35] · 1909 ← см. B3
         ├─ отвод p[33] · 731 ← см. B2
         ├─ отвод p[27] · 6681 ← см. B13
         ├─ отвод p[19] · 2773 ← см. B13
         ├─ отвод p[84] · 1974 ← см. A17
         ├─ отвод p[81] · 542 ← см. A14
         ├─ отвод p[77] · 3686 ← см. A3
         ├─ отвод p[73] · 2071 ← см. A2
         ├─ отвод p[71] · 5844 ← см. A12
         ├─ отвод p[67] · 3548 ← см. A12
         ├─ отвод p[61] · 206 ← см. A12
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[91] · 962 ← см. B7
      ├─ отвод p[88] · 3563 ← см. B18
      ├─ отвод p[59] · 2306 ← см. A9
      ├─ отвод p[55] · 3674 ← см. A17
      ├─ отвод p[53] · 178 ← см. A17
      ├─ отвод p[49] · 5747 ← см. A3
      ├─ отвод p[43] · 884 ← см. A3
      ├─ отвод p[37] · 625 ← см. A2
      ├─ отвод p[31] · 4999 ← см. A12
      ├─ отвод p[25] · 1782 ← см. A12
      ├─ отвод p[79] · 485 ← см. B18
      ├─ отвод p[75] · 694 ← см. B15
      ├─ отвод p[69] · 4126 ← см. B3
      ├─ отвод p[65] · 289 ← см. B3
      ├─ отвод p[63] · 7858 ← см. B13
      ├─ отвод p[57] · 3966 ← см. B13
      ├─ отвод p[51] · 642 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[91] · 962 ← см. B7
         ├─ отвод p[88] · 3563 ← см. B18
         ├─ отвод p[59] · 2306 ← см. A9
         ├─ отвод p[55] · 3674 ← см. A17
         ├─ отвод p[53] · 178 ← см. A17
         ├─ отвод p[49] · 5747 ← см. A3
         ├─ отвод p[43] · 884 ← см. A3
         ├─ отвод p[37] · 625 ← см. A2
         ├─ отвод p[31] · 4999 ← см. A12
         ├─ отвод p[25] · 1782 ← см. A12
         ├─ отвод p[79] · 485 ← см. B18
         ├─ отвод p[75] · 694 ← см. B15
         ├─ отвод p[69] · 4126 ← см. B3
         ├─ отвод p[65] · 289 ← см. B3
         ├─ отвод p[63] · 7858 ← см. B13
         ├─ отвод p[57] · 3966 ← см. B13
         ├─ отвод p[51] · 642 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B9 · p[148]
├─ отвод p[139] · 370 ← ↩ B9
└─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 1111 ← ↩ B12
├─ отвод p[162] · 13581 ← см. B7
├─ отвод p[158] · 2946 ← см. B7
├─ отвод p[132] · 4519 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[162] · 13581 ← см. B7
   ├─ отвод p[158] · 2946 ← см. B7
   ├─ отвод p[132] · 4519 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
Ветвь A11 · p[187]
├─ отвод p[178] · 1225 ← ↩ A11
├─ отвод p[168] · 10770 ← см. A9
├─ отвод p[164] · 1566 ← см. A9
├─ отвод p[147] · 4493 ← см. B18
└─ отвод p[171] · 1 ← A10 · p[180] · сумма
   ├─ отвод p[168] · 10770 ← см. A9
   ├─ отвод p[164] · 1566 ← см. A9
   ├─ отвод p[147] · 4493 ← см. B18
   └─ отвод p[171] · 1 ← ↩ A10
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2489389,2487407},{2489389,2487418},{2489400,2487418},{2489365,2487440},
     {2489224,2487218},{2489235,2487229},{2489220,2487236},
     {2489220,2487225},{2489227,2487232},{2489234,2487239},{2489223,2487217}},
    {{2489235,2487240},{2489224,2487229},{2489235,2487240},{2489235,2487229},{2489157,2486919}}
};
static constexpr Spin480Spec spin={43,99,37,false,{
    {4,0,137,1,false,{
        {128,17600,29132,1,{{211,96,203,19697,-219,227},{227,92,219,20362,-235,241}}},
        {144,9504,35958,1,{{31,154,25,4698},{37,152,31,7215}}},
        {144,9647,36351,-1,{{67,142,61,2969},{71,140,67,5838}}},
        {144,9647,36351,-1,{{43,150,37,10198},{49,148,43,13115}}},
    }},
    {4,3,113,0,true,{
        {128,11670,31472,-1,{{205,98,198,22025,-214,221},{221,94,214,22880,-230,237}}},
        {144,9647,36351,-1,{{27,156,19,5420},{33,154,27,8783}}},
        {144,9504,35958,1,{{57,146,51,3453},{63,144,57,6892}}},
        {144,11627,35928,-1,{{69,141,65,13162},{75,139,69,16573}}},
    }}
},&scanClock};
static constexpr Model movement={"480-102",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,44,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,120,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,167,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,37,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,23,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,51102,1}, {95,45762,1}, {97,45762,1}, {158,48706,0}, {162,59341,0}, {164,47326,0}, {168,56530,0}, {194,46336,0}, {200,45761,0}, {249,54594,0}
    }},
    {dial(3,0,9,5,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,16,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,27,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,65,"DIF DIFFUSION"), Graph, Network480, {
        {122, DiffuserGain, {}, -80},
        {131, DiffuserGain, {}, 160},
        {135, DiffuserGain, {}, -96},
        {144, DiffuserGain, {}, 192},
        {146, DiffuserGain, {}, -96},
        {150, DiffuserGain, {}, -80},
        {151, DiffuserGain, {}, 192},
        {156, DiffuserGain, {}, 160},
    }},
    {dial(19,0,19,0,"MOD MODE"), Graph, RandomMode480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, RandomMix480, {}},
    {dial(8,0,26,17,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,17,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,18,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,18,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,43,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,99,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,7,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,10,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,20,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,24,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,0,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-102",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-102","11.2 LG RHALL+STG",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
