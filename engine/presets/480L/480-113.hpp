#pragma once
// 480L · 480-113 · 12.3 MEDUM ROOM R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_113 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.3 MEDUM ROOM R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 67, SIZE 19.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        23   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       22   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255       21   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        19   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        40   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          5   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        16   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        27   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        65   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       67   WND WANDER                  Graph · Depth
   7       0 … 205        0   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        0   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205        0   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205        0   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255        0   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Дерево сигнала при заводских настройках · от выхода к источникам
Random Hall. SPIN задаёт скорость смены весов, WANDER сдвигает затихшие отводы.
Память · записей A = 18, B = 19. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[107] · 1 ← A5 · p[125] · сумма
      ├─ отвод p[97] · 2 ← A9 · p[159] · сумма
      │  ├─ отвод p[145] · 370 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 370 ← ↩ A8
      │  │  ├─ отвод p[130] · 225 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 225 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 225 ← см. A7
      │  └─ вход L
      ├─ отвод p[93] · 2216 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 545 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 860 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 860 ← ↩ A14
      │  │  │  └─ отвод p[207] · 20 ← см. A16
      │  │  └─ отвод p[207] · 20 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 545 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← см. A9
      │     └─ отвод p[192] · 3109 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 1140 ← см. A2
      │        ├─ кадр −1 ← см. Z1
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[45] · 698 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 438 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 1870 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 1870 ← ↩ B15
      │  │  │  └─ отвод p[201] · 20 ← см. B17
      │  │  └─ отвод p[201] · 20 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 438 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 118 ← B7 · p[133] · сумма
      │     │  ├─ отвод p[119] · 306 ← см. B6
      │     │  └─ отвод p[120] · 5 ← см. B10
      │     └─ отвод p[186] · 3119 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 1130 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 1196 ← см. B15
      ├─ отвод p[39] · 2790 ← см. B3
      ├─ отвод p[35] · 1005 ← см. B3
      ├─ отвод p[33] · 385 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 1130 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[233] · 1 ← B19 · p[246] · сумма
      │  │  │  ├─ отвод p[233] · 1 ← ↩ B19
      │  │  │  └─ отвод p[230] · 4275 ← см. B13
      │  │  └─ отвод p[230] · 4275 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 585 ← см. B12
      │  │     ├─ отвод p[158] · 602 ← см. B7
      │  │     ├─ отвод p[132] · 2215 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 3246 ← см. B13
      ├─ отвод p[19] · 1488 ← см. B13
      ├─ отвод p[84] · 876 ← см. A17
      ├─ отвод p[81] · 286 ← см. A14
      ├─ отвод p[77] · 1940 ← см. A3
      ├─ отвод p[73] · 1090 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 1140 ← ↩ A2
      │  ├─ кадр −1 ← Z1 · сумма
      │  │  ├─ отвод p[239] · 3605 ← A12 · p[195] · сумма
      │  │  │  ├─ отвод p[178] · 645 ← см. A11
      │  │  │  ├─ отвод p[164] · 320 ← см. A9
      │  │  │  ├─ отвод p[147] · 1922 ← см. B18
      │  │  │  └─ отвод p[171] · 1 ← см. A10
      │  │  └─ отвод p[235] · 1 ← A18 · p[251] · сумма
      │  │     ├─ отвод p[239] · 3605 ← см. A12
      │  │     └─ отвод p[235] · 1 ← ↩ A18
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 3605 ← см. A12
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ кадр −1 ← см. Z1
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 3076 ← см. A12
      ├─ отвод p[67] · 1680 ← см. A12
      ├─ отвод p[61] · 332 ← см. A12
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[97] · 2 ← см. A9
         ├─ отвод p[93] · 2216 ← см. A17
         ├─ отвод p[45] · 698 ← см. B18
         ├─ отвод p[41] · 1196 ← см. B15
         ├─ отвод p[39] · 2790 ← см. B3
         ├─ отвод p[35] · 1005 ← см. B3
         ├─ отвод p[33] · 385 ← см. B2
         ├─ отвод p[27] · 3246 ← см. B13
         ├─ отвод p[19] · 1488 ← см. B13
         ├─ отвод p[84] · 876 ← см. A17
         ├─ отвод p[81] · 286 ← см. A14
         ├─ отвод p[77] · 1940 ← см. A3
         ├─ отвод p[73] · 1090 ← см. A2
         ├─ отвод p[71] · 3076 ← см. A12
         ├─ отвод p[67] · 1680 ← см. A12
         ├─ отвод p[61] · 332 ← см. A12
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[95] · 2 ← см. B7
      ├─ отвод p[88] · 1433 ← см. B18
      ├─ отвод p[55] · 1771 ← см. A17
      ├─ отвод p[53] · 476 ← см. A15
      ├─ отвод p[49] · 3025 ← см. A3
      ├─ отвод p[43] · 908 ← см. A3
      ├─ отвод p[37] · 125 ← см. A2
      ├─ отвод p[31] · 2361 ← см. A12
      ├─ отвод p[25] · 893 ← см. A12
      ├─ отвод p[79] · 251 ← см. B16
      ├─ отвод p[75] · 366 ← см. B15
      ├─ отвод p[69] · 1984 ← см. B3
      ├─ отвод p[65] · 1069 ← см. B2
      ├─ отвод p[63] · 4136 ← см. B13
      ├─ отвод p[57] · 2251 ← см. B13
      ├─ отвод p[51] · 246 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[95] · 2 ← см. B7
         ├─ отвод p[88] · 1433 ← см. B18
         ├─ отвод p[55] · 1771 ← см. A17
         ├─ отвод p[53] · 476 ← см. A15
         ├─ отвод p[49] · 3025 ← см. A3
         ├─ отвод p[43] · 908 ← см. A3
         ├─ отвод p[37] · 125 ← см. A2
         ├─ отвод p[31] · 2361 ← см. A12
         ├─ отвод p[25] · 893 ← см. A12
         ├─ отвод p[79] · 251 ← см. B16
         ├─ отвод p[75] · 366 ← см. B15
         ├─ отвод p[69] · 1984 ← см. B3
         ├─ отвод p[65] · 1069 ← см. B2
         ├─ отвод p[63] · 4136 ← см. B13
         ├─ отвод p[57] · 2251 ← см. B13
         ├─ отвод p[51] · 246 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B6 · p[127]
├─ отвод p[119] · 306 ← ↩ B6
└─ отвод p[120] · 5 ← B10 · p[154] · сумма
   ├─ отвод p[139] · 195 ← B9 · p[148] · сумма
   │  ├─ отвод p[139] · 195 ← ↩ B9
   │  └─ вход R
   └─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 585 ← ↩ B12
├─ отвод p[158] · 602 ← см. B7
├─ отвод p[132] · 2215 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[158] · 602 ← см. B7
   ├─ отвод p[132] · 2215 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
Ветвь A11 · p[187]
├─ отвод p[178] · 645 ← ↩ A11
├─ отвод p[164] · 320 ← см. A9
├─ отвод p[147] · 1922 ← см. B18
└─ отвод p[171] · 1 ← A10 · p[180] · сумма
   ├─ отвод p[164] · 320 ← см. A9
   ├─ отвод p[147] · 1922 ← см. B18
   └─ отвод p[171] · 1 ← ↩ A10
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2486049,2482859},{2486060,2482859},{2486060,2482859},{2486036,2482846},
     {2484307,2482322},{2484272,2482298},{2484279,2482305},
     {2484303,2482307},{2484275,2482301},{2484282,2482297},{2484306,2482310}},
    {{2484272,2482287},{2484272,2482276},{2484441,2482412},{2484272,2482298},{2484272,2482298}}
};
static constexpr Spin480Spec spin={43,67,19,false,{
    {4,1,93,1,false,{
        {128,17248,29422,1,{{211,96,203,10495,-219,227},{227,92,219,10845,-235,241}}},
        {144,8712,36029,1,{{31,154,25,2601},{37,152,31,3926}}},
        {144,10439,36192,-1,{{67,142,61,1691},{71,140,67,3201}}},
        {144,10439,36192,-1,{{43,150,37,5496},{49,148,43,7031}}},
    }},
    {4,0,768,1,false,{
        {128,12374,31384,-1,{{205,98,198,11720,-214,221},{221,94,214,12170,-230,237}}},
        {144,10439,36192,-1,{{27,156,19,2981},{33,154,27,4751}}},
        {144,8712,36100,1,{{57,146,51,1946},{63,144,57,3756}}},
        {144,12419,35735,-1,{{69,141,65,7056},{75,139,69,8851}}},
    }}
},&scanClock};
static constexpr Model movement={"480-113",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,23,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,22,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,21,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,19,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,40,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,46853,1}, {95,45762,1}, {97,45762,1}, {158,46362,0}, {162,48535,0}, {164,46080,0}, {168,47961,0}, {194,45878,0}, {200,45761,0}, {249,47565,0}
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
    {dial(8,0,26,0,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,0,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,43,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,67,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,0,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,0,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,0,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,0,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,0,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-113",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-113","12.3 MEDUM ROOM R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
