#pragma once
// 480L · 480-118 · 12.8 SM&BRIGHT  R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_118 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.8 SM&BRIGHT  R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 52, SIZE 9.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        44   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       40   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      166   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38         9   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        47   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          3   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        32   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        40   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        70   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       52   WND WANDER                  Graph · Depth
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
      ├─ отвод p[93] · 1118 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 20 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 673 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 673 ← ↩ A14
      │  │  │  └─ отвод p[207] · 10 ← см. A16
      │  │  └─ отвод p[207] · 10 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 20 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← A9 · p[159] · сумма
      │     │  ├─ отвод p[145] · 185 ← см. A8
      │     │  ├─ отвод p[130] · 112 ← см. A7
      │     │  └─ вход L
      │     └─ отвод p[192] · 1554 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 570 ← см. A2
      │        ├─ отвод p[1] · 1983 ← см. A9
      │        ├─ кадр −1 ← см. Z1
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[45] · 297 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 225 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 981 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 981 ← ↩ B15
      │  │  │  └─ отвод p[201] · 10 ← см. B17
      │  │  └─ отвод p[201] · 10 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 225 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 214 ← B7 · p[133] · сумма
      │     │  ├─ отвод p[119] · 153 ← см. B6
      │     │  └─ отвод p[120] · 3 ← см. B10
      │     └─ отвод p[186] · 1559 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 565 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 598 ← см. B15
      ├─ отвод p[39] · 1395 ← см. B3
      ├─ отвод p[35] · 502 ← см. B3
      ├─ отвод p[33] · 192 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 565 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[249] · 3278 ← см. B7
      │  │  ├─ отвод p[233] · 1 ← B19 · p[246] · сумма
      │  │  │  ├─ отвод p[233] · 1 ← ↩ B19
      │  │  │  └─ отвод p[230] · 2138 ← см. B13
      │  │  └─ отвод p[230] · 2138 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 292 ← см. B12
      │  │     ├─ отвод p[158] · 1093 ← см. B7
      │  │     ├─ отвод p[132] · 1117 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 1735 ← см. B13
      ├─ отвод p[19] · 631 ← см. B13
      ├─ отвод p[84] · 448 ← см. A17
      ├─ отвод p[81] · 143 ← см. A14
      ├─ отвод p[77] · 970 ← см. A3
      ├─ отвод p[73] · 545 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 570 ← ↩ A2
      │  ├─ отвод p[1] · 1983 ← см. A9
      │  ├─ кадр −1 ← Z1 · сумма
      │  │  ├─ отвод p[239] · 1803 ← A12 · p[195] · сумма
      │  │  │  ├─ отвод p[178] · 322 ← см. A11
      │  │  │  ├─ отвод p[164] · 581 ← см. A9
      │  │  │  ├─ отвод p[147] · 909 ← см. B18
      │  │  │  └─ отвод p[171] · 1 ← см. A10
      │  │  └─ отвод p[235] · 1 ← A18 · p[251] · сумма
      │  │     ├─ отвод p[239] · 1803 ← см. A12
      │  │     └─ отвод p[235] · 1 ← ↩ A18
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 1803 ← см. A12
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ отвод p[1] · 1983 ← см. A9
      │     ├─ кадр −1 ← см. Z1
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 1539 ← см. A12
      ├─ отвод p[67] · 871 ← см. A12
      ├─ отвод p[61] · 240 ← A11 · p[187] · сумма
      │  ├─ отвод p[178] · 322 ← ↩ A11
      │  ├─ отвод p[164] · 581 ← см. A9
      │  ├─ отвод p[147] · 909 ← см. B18
      │  └─ отвод p[171] · 1 ← A10 · p[180] · сумма
      │     ├─ отвод p[164] · 581 ← см. A9
      │     ├─ отвод p[147] · 909 ← см. B18
      │     └─ отвод p[171] · 1 ← ↩ A10
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[93] · 1118 ← см. A17
         ├─ отвод p[45] · 297 ← см. B18
         ├─ отвод p[41] · 598 ← см. B15
         ├─ отвод p[39] · 1395 ← см. B3
         ├─ отвод p[35] · 502 ← см. B3
         ├─ отвод p[33] · 192 ← см. B2
         ├─ отвод p[27] · 1735 ← см. B13
         ├─ отвод p[19] · 631 ← см. B13
         ├─ отвод p[84] · 448 ← см. A17
         ├─ отвод p[81] · 143 ← см. A14
         ├─ отвод p[77] · 970 ← см. A3
         ├─ отвод p[73] · 545 ← см. A2
         ├─ отвод p[71] · 1539 ← см. A12
         ├─ отвод p[67] · 871 ← см. A12
         ├─ отвод p[61] · 240 ← см. A11
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[88] · 665 ← см. B18
      ├─ отвод p[55] · 895 ← см. A17
      ├─ отвод p[53] · 668 ← см. A14
      ├─ отвод p[49] · 1512 ← см. A3
      ├─ отвод p[43] · 506 ← см. A3
      ├─ отвод p[37] · 308 ← см. A2
      ├─ отвод p[31] · 1292 ← см. A12
      ├─ отвод p[25] · 566 ← см. A12
      ├─ отвод p[79] · 80 ← см. B16
      ├─ отвод p[75] · 183 ← см. B15
      ├─ отвод p[69] · 1022 ← см. B3
      ├─ отвод p[65] · 491 ← см. B2
      ├─ отвод p[63] · 2069 ← см. B13
      ├─ отвод p[57] · 1117 ← см. B13
      ├─ отвод p[51] · 367 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[88] · 665 ← см. B18
         ├─ отвод p[55] · 895 ← см. A17
         ├─ отвод p[53] · 668 ← см. A14
         ├─ отвод p[49] · 1512 ← см. A3
         ├─ отвод p[43] · 506 ← см. A3
         ├─ отвод p[37] · 308 ← см. A2
         ├─ отвод p[31] · 1292 ← см. A12
         ├─ отвод p[25] · 566 ← см. A12
         ├─ отвод p[79] · 80 ← см. B16
         ├─ отвод p[75] · 183 ← см. B15
         ├─ отвод p[69] · 1022 ← см. B3
         ├─ отвод p[65] · 491 ← см. B2
         ├─ отвод p[63] · 2069 ← см. B13
         ├─ отвод p[57] · 1117 ← см. B13
         ├─ отвод p[51] · 367 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь A8 · p[152]
├─ отвод p[145] · 185 ← ↩ A8
├─ отвод p[130] · 112 ← A7 · p[140] · сумма
│  ├─ отвод p[130] · 112 ← ↩ A7
│  └─ вход L
└─ вход L
Ветвь B6 · p[127]
├─ отвод p[119] · 153 ← ↩ B6
└─ отвод p[120] · 3 ← B10 · p[154] · сумма
   ├─ отвод p[139] · 97 ← B9 · p[148] · сумма
   │  ├─ отвод p[139] · 97 ← ↩ B9
   │  └─ вход R
   └─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 292 ← ↩ B12
├─ отвод p[158] · 1093 ← см. B7
├─ отвод p[132] · 1117 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[158] · 1093 ← см. B7
   ├─ отвод p[132] · 1117 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2489283,2487059},{2489283,2487059},{2489270,2487070},{2489270,2487046},
     {2489236,2486979},{2488175,2485939},{2488147,2485935},
     {2489232,2486975},{2488143,2485931},{2488174,2485914},{2488163,2485938}},
    {{2488210,2485985},{2488346,2486110},{2488220,2486008},{2488175,2485939},{2488140,2485893}}
};
static constexpr Spin480Spec spin={43,52,9,false,{
    {4,0,896,1,false,{
        {128,17248,29277,1,{{211,96,203,5382,-219,227},{227,92,219,5557,-235,241}}},
        {144,9108,36029,1,{{31,154,25,1436},{37,152,31,2098}}},
        {144,10043,36280,-1,{{67,142,61,981},{71,140,67,1736}}},
        {144,10043,36280,-1,{{43,150,37,2883},{49,148,43,3651}}},
    }},
    {4,2,174,1,false,{
        {128,12022,31384,-1,{{205,98,198,5995,-214,221},{221,94,214,6220,-230,237}}},
        {144,10043,36280,-1,{{27,156,19,1626},{33,154,27,2511}}},
        {144,8712,36029,1,{{57,146,51,1108},{63,144,57,2013}}},
        {144,12419,35735,-1,{{69,141,65,3663},{75,139,69,4561}}},
    }}
},&scanClock};
static constexpr Model movement={"480-118",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,44,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,40,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,166,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,9,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,47,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,47743,1}, {95,45762,1}, {97,45762,1}, {158,46853,0}, {162,50798,0}, {164,46341,0}, {168,49756,0}, {194,45974,0}, {200,45761,0}, {249,49038,0}
    }},
    {dial(3,0,9,3,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,32,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,40,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,70,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(21,0,255,52,"WND WANDER"), Graph, Depth, {}},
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

static constexpr PanelSpec panel={"480-118",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-118","12.8 SM&BRIGHT  R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
