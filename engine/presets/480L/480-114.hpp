#pragma once
// 480L · 480-114 · 12.4 SMALL ROOM R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_114 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.4 SMALL ROOM R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 54, SIZE 10.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        27   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       16   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255        0   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        10   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        40   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY            Graph · RandomBass480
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
  21       0 … 255       54   WND WANDER                  Graph · Depth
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
      │  ├─ отвод p[145] · 204 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 204 ← ↩ A8
      │  │  ├─ отвод p[130] · 123 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 123 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 123 ← см. A7
      │  └─ вход L
      ├─ отвод p[93] · 1219 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 31 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 742 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 742 ← ↩ A14
      │  │  │  └─ отвод p[207] · 11 ← см. A16
      │  │  └─ отвод p[207] · 11 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 31 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← см. A9
      │     └─ отвод p[192] · 1709 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 627 ← см. A2
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[45] · 325 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 248 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 1080 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 1080 ← ↩ B15
      │  │  │  └─ отвод p[201] · 11 ← см. B17
      │  │  └─ отвод p[201] · 11 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 248 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 87 ← B7 · p[133] · сумма
      │     │  ├─ отвод p[119] · 168 ← см. B6
      │     │  └─ отвод p[120] · 3 ← см. B10
      │     └─ отвод p[186] · 1715 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 622 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 658 ← см. B15
      ├─ отвод p[39] · 1534 ← см. B3
      ├─ отвод p[35] · 552 ← см. B3
      ├─ отвод p[33] · 212 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 622 ← ↩ B2
      │  ├─ кадр −1 ← Z2
      │  │  └─ отвод p[230] · 2351 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 322 ← см. B12
      │  │     ├─ отвод p[158] · 444 ← см. B7
      │  │     ├─ отвод p[132] · 1218 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 1881 ← см. B13
      ├─ отвод p[19] · 720 ← см. B13
      ├─ отвод p[84] · 482 ← см. A17
      ├─ отвод p[81] · 158 ← см. A14
      ├─ отвод p[77] · 1067 ← см. A3
      ├─ отвод p[73] · 599 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 627 ← ↩ A2
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 1983 ← A12 · p[195] · сумма
      │  │     ├─ отвод p[178] · 355 ← см. A11
      │  │     ├─ отвод p[164] · 236 ← см. A9
      │  │     ├─ отвод p[147] · 998 ← см. B18
      │  │     └─ отвод p[171] · 1 ← см. A10
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 1692 ← см. A12
      ├─ отвод p[67] · 936 ← см. A12
      ├─ отвод p[61] · 263 ← A11 · p[187] · сумма
      │  ├─ отвод p[178] · 355 ← ↩ A11
      │  ├─ отвод p[164] · 236 ← см. A9
      │  ├─ отвод p[147] · 998 ← см. B18
      │  └─ отвод p[171] · 1 ← A10 · p[180] · сумма
      │     ├─ отвод p[164] · 236 ← см. A9
      │     ├─ отвод p[147] · 998 ← см. B18
      │     └─ отвод p[171] · 1 ← ↩ A10
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[97] · 2 ← см. A9
         ├─ отвод p[93] · 1219 ← см. A17
         ├─ отвод p[45] · 325 ← см. B18
         ├─ отвод p[41] · 658 ← см. B15
         ├─ отвод p[39] · 1534 ← см. B3
         ├─ отвод p[35] · 552 ← см. B3
         ├─ отвод p[33] · 212 ← см. B2
         ├─ отвод p[27] · 1881 ← см. B13
         ├─ отвод p[19] · 720 ← см. B13
         ├─ отвод p[84] · 482 ← см. A17
         ├─ отвод p[81] · 158 ← см. A14
         ├─ отвод p[77] · 1067 ← см. A3
         ├─ отвод p[73] · 599 ← см. A2
         ├─ отвод p[71] · 1692 ← см. A12
         ├─ отвод p[67] · 936 ← см. A12
         ├─ отвод p[61] · 263 ← см. A11
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[95] · 2 ← см. B7
      ├─ отвод p[88] · 730 ← см. B18
      ├─ отвод p[55] · 974 ← см. A17
      ├─ отвод p[53] · 735 ← см. A14
      ├─ отвод p[49] · 1663 ← см. A3
      ├─ отвод p[43] · 558 ← см. A3
      ├─ отвод p[37] · 340 ← см. A2
      ├─ отвод p[31] · 1394 ← см. A12
      ├─ отвод p[25] · 633 ← см. A12
      ├─ отвод p[79] · 87 ← см. B16
      ├─ отвод p[75] · 201 ← см. B15
      ├─ отвод p[69] · 1103 ← см. B3
      ├─ отвод p[65] · 539 ← см. B2
      ├─ отвод p[63] · 2275 ← см. B13
      ├─ отвод p[57] · 1238 ← см. B13
      ├─ отвод p[51] · 405 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[95] · 2 ← см. B7
         ├─ отвод p[88] · 730 ← см. B18
         ├─ отвод p[55] · 974 ← см. A17
         ├─ отвод p[53] · 735 ← см. A14
         ├─ отвод p[49] · 1663 ← см. A3
         ├─ отвод p[43] · 558 ← см. A3
         ├─ отвод p[37] · 340 ← см. A2
         ├─ отвод p[31] · 1394 ← см. A12
         ├─ отвод p[25] · 633 ← см. A12
         ├─ отвод p[79] · 87 ← см. B16
         ├─ отвод p[75] · 201 ← см. B15
         ├─ отвод p[69] · 1103 ← см. B3
         ├─ отвод p[65] · 539 ← см. B2
         ├─ отвод p[63] · 2275 ← см. B13
         ├─ отвод p[57] · 1238 ← см. B13
         ├─ отвод p[51] · 405 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B6 · p[127]
├─ отвод p[119] · 168 ← ↩ B6
└─ отвод p[120] · 3 ← B10 · p[154] · сумма
   ├─ отвод p[139] · 107 ← B9 · p[148] · сумма
   │  ├─ отвод p[139] · 107 ← ↩ B9
   │  └─ вход R
   └─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 322 ← ↩ B12
├─ отвод p[158] · 444 ← см. B7
├─ отвод p[132] · 1218 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[158] · 444 ← см. B7
   ├─ отвод p[132] · 1218 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2485977,2482743},{2485953,2482743},{2485953,2482754},{2485953,2482754},
     {2484094,2482091},{2484094,2482056},{2484101,2482085},
     {2484090,2482087},{2484097,2482059},{2484104,2482055},{2484093,2482090}},
    {{2484116,2482102},{2484094,2482056},{2484174,2482136},{2484094,2482056},{2484094,2482056}}
};
static constexpr Spin480Spec spin={43,54,10,false,{
    {4,3,90,0,true,{
        {128,16896,29567,1,{{211,96,203,5893,-219,227},{227,92,219,6086,-235,241}}},
        {144,8712,36100,1,{{31,154,25,1552},{37,152,31,2281}}},
        {144,10439,36192,-1,{{67,142,61,1052},{71,140,67,1882}}},
        {144,10439,36192,-1,{{43,150,37,3144},{49,148,43,3989}}},
    }},
    {4,2,204,0,true,{
        {128,12374,31279,-1,{{205,98,198,6567,-214,221},{221,94,214,6815,-230,237}}},
        {144,10439,36192,-1,{{27,156,19,1761},{33,154,27,2735}}},
        {144,8712,36100,1,{{57,146,51,1192},{63,144,57,2187}}},
        {144,12815,35630,-1,{{69,141,65,4002},{75,139,69,4990}}},
    }}
},&scanClock};
static constexpr Model movement={"480-114",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,27,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,16,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,10,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,40,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,46565,1}, {95,45762,1}, {97,45762,1}, {158,46204,0}, {162,47805,0}, {164,45996,0}, {168,47382,0}, {194,45847,0}, {200,45761,0}, {249,47090,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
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
    {dial(21,0,255,54,"WND WANDER"), Graph, Depth, {}},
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

static constexpr PanelSpec panel={"480-114",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-114","12.4 SMALL ROOM R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
