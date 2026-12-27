#pragma once
// 480L · 480-104 · 11.4 MED RHAL+STG
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_104 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.4 MED RHAL+STG
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 99, SIZE 29.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        44   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255      120   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      170   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        29   SIZ SIZE METERS             Graph · RandomSize480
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
      │  ├─ отвод p[145] · 555 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 555 ← ↩ A8
      │  │  ├─ отвод p[130] · 337 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 337 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 337 ← см. A7
      │  └─ вход L
      ├─ отвод p[93] · 3634 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 410 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 1387 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 1387 ← ↩ A14
      │  │  │  └─ отвод p[207] · 30 ← см. A16
      │  │  └─ отвод p[207] · 30 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 410 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← см. A9
      │     └─ отвод p[192] · 4664 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 1710 ← см. A2
      │        ├─ отвод p[1] · 4452 ← см. A9
      │        ├─ кадр −1 ← см. Z1
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[47] · 1922 ← B7 · p[133] · сумма
      │  ├─ отвод p[119] · 458 ← B6 · p[127] · сумма
      │  │  ├─ отвод p[119] · 458 ← ↩ B6
      │  │  └─ отвод p[120] · 8 ← B10 · p[154] · сумма
      │  │     ├─ отвод p[139] · 292 ← см. B9
      │  │     └─ вход R
      │  └─ отвод p[120] · 8 ← см. B10
      ├─ отвод p[45] · 1812 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 218 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 2478 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 2478 ← ↩ B15
      │  │  │  └─ отвод p[201] · 30 ← см. B17
      │  │  └─ отвод p[201] · 30 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 218 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 480 ← см. B7
      │     └─ отвод p[186] · 4679 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 1695 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 1793 ← см. B15
      ├─ отвод p[39] · 4185 ← см. B3
      ├─ отвод p[35] · 1507 ← см. B3
      ├─ отвод p[33] · 577 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 1695 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[249] · 7362 ← см. B7
      │  │  ├─ отвод p[233] · 1 ← B19 · p[246] · сумма
      │  │  │  ├─ отвод p[233] · 1 ← ↩ B19
      │  │  │  └─ отвод p[230] · 6413 ← см. B13
      │  │  └─ отвод p[230] · 6413 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 877 ← см. B12
      │  │     ├─ отвод p[162] · 11318 ← см. B7
      │  │     ├─ отвод p[158] · 2455 ← см. B7
      │  │     ├─ отвод p[132] · 3633 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 5383 ← см. B13
      ├─ отвод p[19] · 2183 ← см. B13
      ├─ отвод p[84] · 1624 ← см. A17
      ├─ отвод p[81] · 428 ← см. A14
      ├─ отвод p[77] · 2910 ← см. A3
      ├─ отвод p[73] · 1635 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 1710 ← ↩ A2
      │  ├─ отвод p[1] · 4452 ← см. A9
      │  ├─ кадр −1 ← Z1 · сумма
      │  │  ├─ отвод p[239] · 5408 ← A12 · p[195] · сумма
      │  │  │  ├─ отвод p[178] · 967 ← см. A11
      │  │  │  ├─ отвод p[168] · 8975 ← см. A9
      │  │  │  ├─ отвод p[164] · 1305 ← см. A9
      │  │  │  ├─ отвод p[147] · 3649 ← см. B18
      │  │  │  └─ отвод p[171] · 1 ← см. A10
      │  │  └─ отвод p[235] · 1 ← A18 · p[251] · сумма
      │  │     ├─ отвод p[239] · 5408 ← см. A12
      │  │     └─ отвод p[235] · 1 ← ↩ A18
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 5408 ← см. A12
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ отвод p[1] · 4452 ← см. A9
      │     ├─ кадр −1 ← см. Z1
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 4614 ← см. A12
      ├─ отвод p[67] · 2894 ← см. A12
      ├─ отвод p[61] · 156 ← см. A12
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[101] · 674 ← см. A9
         ├─ отвод p[93] · 3634 ← см. A17
         ├─ отвод p[47] · 1922 ← см. B7
         ├─ отвод p[45] · 1812 ← см. B18
         ├─ отвод p[41] · 1793 ← см. B15
         ├─ отвод p[39] · 4185 ← см. B3
         ├─ отвод p[35] · 1507 ← см. B3
         ├─ отвод p[33] · 577 ← см. B2
         ├─ отвод p[27] · 5383 ← см. B13
         ├─ отвод p[19] · 2183 ← см. B13
         ├─ отвод p[84] · 1624 ← см. A17
         ├─ отвод p[81] · 428 ← см. A14
         ├─ отвод p[77] · 2910 ← см. A3
         ├─ отвод p[73] · 1635 ← см. A2
         ├─ отвод p[71] · 4614 ← см. A12
         ├─ отвод p[67] · 2894 ← см. A12
         ├─ отвод p[61] · 156 ← см. A12
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[91] · 962 ← см. B7
      ├─ отвод p[88] · 2915 ← см. B18
      ├─ отвод p[59] · 2306 ← см. A9
      ├─ отвод p[55] · 2966 ← см. A17
      ├─ отвод p[53] · 206 ← см. A17
      ├─ отвод p[49] · 4537 ← см. A3
      ├─ отвод p[43] · 596 ← см. A3
      ├─ отвод p[37] · 495 ← см. A2
      ├─ отвод p[31] · 4055 ← см. A12
      ├─ отвод p[25] · 1368 ← см. A12
      ├─ отвод p[79] · 485 ← см. B18
      ├─ отвод p[75] · 548 ← см. B15
      ├─ отвод p[69] · 3350 ← см. B3
      ├─ отвод p[65] · 231 ← см. B3
      ├─ отвод p[63] · 6204 ← см. B13
      ├─ отвод p[57] · 3066 ← см. B13
      ├─ отвод p[51] · 466 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[91] · 962 ← см. B7
         ├─ отвод p[88] · 2915 ← см. B18
         ├─ отвод p[59] · 2306 ← см. A9
         ├─ отвод p[55] · 2966 ← см. A17
         ├─ отвод p[53] · 206 ← см. A17
         ├─ отвод p[49] · 4537 ← см. A3
         ├─ отвод p[43] · 596 ← см. A3
         ├─ отвод p[37] · 495 ← см. A2
         ├─ отвод p[31] · 4055 ← см. A12
         ├─ отвод p[25] · 1368 ← см. A12
         ├─ отвод p[79] · 485 ← см. B18
         ├─ отвод p[75] · 548 ← см. B15
         ├─ отвод p[69] · 3350 ← см. B3
         ├─ отвод p[65] · 231 ← см. B3
         ├─ отвод p[63] · 6204 ← см. B13
         ├─ отвод p[57] · 3066 ← см. B13
         ├─ отвод p[51] · 466 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B9 · p[148]
├─ отвод p[139] · 292 ← ↩ B9
└─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 877 ← ↩ B12
├─ отвод p[162] · 11318 ← см. B7
├─ отвод p[158] · 2455 ← см. B7
├─ отвод p[132] · 3633 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[162] · 11318 ← см. B7
   ├─ отвод p[158] · 2455 ← см. B7
   ├─ отвод p[132] · 3633 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
Ветвь A11 · p[187]
├─ отвод p[178] · 967 ← ↩ A11
├─ отвод p[168] · 8975 ← см. A9
├─ отвод p[164] · 1305 ← см. A9
├─ отвод p[147] · 3649 ← см. B18
└─ отвод p[171] · 1 ← A10 · p[180] · сумма
   ├─ отвод p[168] · 8975 ← см. A9
   ├─ отвод p[164] · 1305 ← см. A9
   ├─ отвод p[147] · 3649 ← см. B18
   └─ отвод p[171] · 1 ← ↩ A10
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2489647,2487682},{2489647,2487682},{2489612,2487693},{2489634,2487658},
     {2489634,2487669},{2489253,2487242},{2489236,2487249},
     {2489249,2487249},{2489245,2487245},{2489239,2487252},{2489252,2487241}},
    {{2489184,2487208},{2489253,2487253},{2489184,2487208},{2489253,2487242},{2489242,2487242}}
};
static constexpr Spin480Spec spin={43,99,29,false,{
    {4,0,119,1,false,{
        {128,17600,29132,1,{{211,96,203,15607,-219,227},{227,92,219,16132,-235,241}}},
        {144,9504,35958,1,{{31,154,25,3766},{37,152,31,5753}}},
        {144,9647,36351,-1,{{67,142,61,2401},{71,140,67,4666}}},
        {144,9647,36351,-1,{{43,150,37,8108},{49,148,43,10411}}},
    }},
    {4,3,100,0,true,{
        {128,11670,31472,-1,{{205,98,198,17445,-214,221},{221,94,214,18120,-230,237}}},
        {144,9647,36351,-1,{{27,156,19,4336},{33,154,27,6991}}},
        {144,9504,35958,1,{{57,146,51,2783},{63,144,57,5498}}},
        {144,11627,35928,-1,{{69,141,65,10448},{75,139,69,13141}}},
    }}
},&scanClock};
static constexpr Model movement={"480-104",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,44,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,120,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,170,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,29,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,23,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,50212,1}, {95,45762,1}, {97,45762,1}, {158,48215,0}, {162,57078,0}, {164,47065,0}, {168,54735,0}, {194,46240,0}, {200,45761,0}, {249,53122,0}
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

static constexpr PanelSpec panel={"480-104",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-104","11.4 MED RHAL+STG",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
