#pragma once
// 480L · 480-112 · 12.2 LARGE ROOM R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_112 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.2 LARGE ROOM R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 99, SIZE 19.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        31   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       52   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      167   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        19   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        37   HFC HF CUTOFF HZ            Graph · RandomCutoff480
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
  21       0 … 255       99   WND WANDER                  Graph · Depth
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
      ├─ отвод p[93] · 2526 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 235 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 860 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 860 ← ↩ A14
      │  │  │  └─ отвод p[207] · 20 ← см. A16
      │  │  └─ отвод p[207] · 20 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 235 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← A9 · p[159] · сумма
      │     │  ├─ отвод p[145] · 370 ← см. A8
      │     │  ├─ отвод p[130] · 225 ← см. A7
      │     │  └─ вход L
      │     └─ отвод p[192] · 3109 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 1140 ← см. A2
      │        ├─ отвод p[1] · 3188 ← см. A9
      │        ├─ кадр −1 ← см. Z1
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[45] · 1363 ← B16 · p[221] · сумма
      │  ├─ отвод p[198] · 7 ← B18 · p[237] · сумма
      │  │  ├─ отвод p[214] · 1636 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 7 ← ↩ B18
      │  │  │  └─ отвод p[201] · 20 ← см. B17
      │  │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │  │     ├─ отвод p[194] · 344 ← см. B7
      │  │     └─ отвод p[186] · 3119 ← см. B3
      │  └─ отвод p[201] · 20 ← B17 · p[224] · сумма
      │     ├─ отвод p[214] · 1636 ← см. B15
      │     └─ отвод p[217] · 0 ← см. B14
      ├─ отвод p[41] · 1196 ← см. B15
      ├─ отвод p[39] · 2790 ← B3 · p[22] · сумма
      │  ├─ отвод p[6] · 1130 ← B2 · p[15] · сумма
      │  │  ├─ отвод p[6] · 1130 ← ↩ B2
      │  │  ├─ кадр −1 ← Z2 · сумма
      │  │  │  ├─ отвод p[249] · 5272 ← см. B7
      │  │  │  ├─ отвод p[233] · 1 ← см. B19
      │  │  │  └─ отвод p[230] · 4275 ← см. B13
      │  │  └─ кадр −1 ← Z3
      │  │     └─ отвод p[254] · 0 ← см. B1
      │  ├─ кадр −1 ← см. Z2
      │  └─ кадр −1 ← см. Z3
      ├─ отвод p[35] · 1005 ← см. B3
      ├─ отвод p[33] · 385 ← см. B2
      ├─ отвод p[27] · 3760 ← B13 · p[189] · сумма
      │  ├─ отвод p[173] · 585 ← B12 · p[182] · сумма
      │  │  ├─ отвод p[173] · 585 ← ↩ B12
      │  │  ├─ отвод p[162] · 8105 ← B7 · p[133] · сумма
      │  │  │  ├─ отвод p[119] · 306 ← см. B6
      │  │  │  └─ отвод p[120] · 5 ← см. B10
      │  │  ├─ отвод p[158] · 1758 ← см. B7
      │  │  ├─ отвод p[132] · 2525 ← см. A17
      │  │  └─ отвод p[166] · 1 ← B11 · p[175] · сумма
      │  │     ├─ отвод p[162] · 8105 ← см. B7
      │  │     ├─ отвод p[158] · 1758 ← см. B7
      │  │     ├─ отвод p[132] · 2525 ← см. A17
      │  │     └─ отвод p[166] · 1 ← ↩ B11
      │  ├─ отвод p[162] · 8105 ← см. B7
      │  ├─ отвод p[158] · 1758 ← см. B7
      │  ├─ отвод p[132] · 2525 ← см. A17
      │  └─ отвод p[166] · 1 ← см. B11
      ├─ отвод p[19] · 1445 ← см. B13
      ├─ отвод p[84] · 1186 ← см. A17
      ├─ отвод p[81] · 286 ← см. A14
      ├─ отвод p[77] · 1940 ← см. A3
      ├─ отвод p[73] · 1090 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 1140 ← ↩ A2
      │  ├─ отвод p[1] · 3188 ← см. A9
      │  ├─ кадр −1 ← Z1 · сумма
      │  │  ├─ отвод p[239] · 3605 ← A12 · p[195] · сумма
      │  │  │  ├─ отвод p[178] · 645 ← см. A11
      │  │  │  ├─ отвод p[168] · 6428 ← см. A9
      │  │  │  ├─ отвод p[164] · 935 ← см. A9
      │  │  │  ├─ отвод p[147] · 2587 ← см. B16
      │  │  │  └─ отвод p[171] · 1 ← см. A10
      │  │  └─ отвод p[235] · 1 ← A18 · p[251] · сумма
      │  │     ├─ отвод p[239] · 3605 ← см. A12
      │  │     └─ отвод p[235] · 1 ← ↩ A18
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 3605 ← см. A12
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ отвод p[1] · 3188 ← см. A9
      │     ├─ кадр −1 ← см. Z1
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 3076 ← см. A12
      ├─ отвод p[67] · 2076 ← см. A12
      ├─ отвод p[61] · 93 ← см. A12
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[93] · 2526 ← см. A17
         ├─ отвод p[45] · 1363 ← см. B16
         ├─ отвод p[41] · 1196 ← см. B15
         ├─ отвод p[39] · 2790 ← см. B3
         ├─ отвод p[35] · 1005 ← см. B3
         ├─ отвод p[33] · 385 ← см. B2
         ├─ отвод p[27] · 3760 ← см. B13
         ├─ отвод p[19] · 1445 ← см. B13
         ├─ отвод p[84] · 1186 ← см. A17
         ├─ отвод p[81] · 286 ← см. A14
         ├─ отвод p[77] · 1940 ← см. A3
         ├─ отвод p[73] · 1090 ← см. A2
         ├─ отвод p[71] · 3076 ← см. A12
         ├─ отвод p[67] · 2076 ← см. A12
         ├─ отвод p[61] · 93 ← см. A12
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[88] · 2098 ← см. B16
      ├─ отвод p[55] · 2081 ← см. A17
      ├─ отвод p[53] · 241 ← см. A17
      ├─ отвод p[49] · 3025 ← см. A3
      ├─ отвод p[43] · 236 ← см. A3
      ├─ отвод p[37] · 333 ← см. A2
      ├─ отвод p[31] · 2875 ← см. A12
      ├─ отвод p[25] · 850 ← см. A12
      ├─ отвод p[79] · 478 ← см. B16
      ├─ отвод p[75] · 366 ← см. B15
      ├─ отвод p[69] · 2380 ← см. B3
      ├─ отвод p[65] · 159 ← см. B3
      ├─ отвод p[63] · 4136 ← см. B13
      ├─ отвод p[57] · 1941 ← см. B13
      ├─ отвод p[51] · 246 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[88] · 2098 ← см. B16
         ├─ отвод p[55] · 2081 ← см. A17
         ├─ отвод p[53] · 241 ← см. A17
         ├─ отвод p[49] · 3025 ← см. A3
         ├─ отвод p[43] · 236 ← см. A3
         ├─ отвод p[37] · 333 ← см. A2
         ├─ отвод p[31] · 2875 ← см. A12
         ├─ отвод p[25] · 850 ← см. A12
         ├─ отвод p[79] · 478 ← см. B16
         ├─ отвод p[75] · 366 ← см. B15
         ├─ отвод p[69] · 2380 ← см. B3
         ├─ отвод p[65] · 159 ← см. B3
         ├─ отвод p[63] · 4136 ← см. B13
         ├─ отвод p[57] · 1941 ← см. B13
         ├─ отвод p[51] · 246 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь A8 · p[152]
├─ отвод p[145] · 370 ← ↩ A8
├─ отвод p[130] · 225 ← A7 · p[140] · сумма
│  ├─ отвод p[130] · 225 ← ↩ A7
│  └─ вход L
└─ вход L
Ветвь B19 · p[246]
├─ отвод p[233] · 1 ← ↩ B19
└─ отвод p[230] · 4275 ← см. B13
Ветвь B1 · p[8]
├─ кадр −1 ← см. Z2
└─ кадр −1 ← см. Z3
Ветвь B6 · p[127]
├─ отвод p[119] · 306 ← ↩ B6
└─ отвод p[120] · 5 ← B10 · p[154] · сумма
   ├─ отвод p[139] · 195 ← B9 · p[148] · сумма
   │  ├─ отвод p[139] · 195 ← ↩ B9
   │  └─ вход R
   └─ вход R
Ветвь A11 · p[187]
├─ отвод p[178] · 645 ← ↩ A11
├─ отвод p[168] · 6428 ← см. A9
├─ отвод p[164] · 935 ← см. A9
├─ отвод p[147] · 2587 ← см. B16
└─ отвод p[171] · 1 ← A10 · p[180] · сумма
   ├─ отвод p[168] · 6428 ← см. A9
   ├─ отвод p[164] · 935 ← см. A9
   ├─ отвод p[147] · 2587 ← см. B16
   └─ отвод p[171] · 1 ← ↩ A10
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2496695,2494449},{2496706,2494460},{2496671,2494460},{2496671,2494460},
     {2496313,2494310},{2496324,2494332},{2496320,2494304},
     {2496298,2494306},{2496327,2494335},{2496323,2494307},{2496325,2494309}},
    {{2496428,2494412},{2496764,2494527},{2496428,2494412},{2496324,2494332},{2496324,2494332}}
};
static constexpr Spin480Spec spin={43,99,19,false,{
    {4,0,430,1,false,{
        {128,18304,28842,1,{{211,96,203,10495,-219,227},{227,92,219,10845,-235,241}}},
        {144,10296,35816,1,{{31,154,25,2601},{37,152,31,3926}}},
        {144,8855,36493,-1,{{67,142,61,1691},{71,140,67,3201}}},
        {144,8855,36493,-1,{{43,150,37,5496},{49,148,43,7031}}},
    }},
    {4,3,281,1,false,{
        {128,10966,31648,-1,{{205,98,198,11720,-214,221},{221,94,214,12170,-230,237}}},
        {144,8855,36493,-1,{{27,156,19,2981},{33,154,27,4751}}},
        {144,10296,35816,1,{{57,146,51,1946},{63,144,57,3756}}},
        {144,11231,36104,-1,{{69,141,65,7056},{75,139,69,8851}}},
    }}
},&scanClock};
static constexpr Model movement={"480-112",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,31,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,52,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,167,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,19,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,37,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,48948,1}, {95,45762,1}, {97,45762,1}, {158,47518,0}, {162,53865,0}, {164,46695,0}, {168,52188,0}, {194,46104,0}, {200,45761,0}, {249,51032,0}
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
    {dial(21,0,255,99,"WND WANDER"), Graph, Depth, {}},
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

static constexpr PanelSpec panel={"480-112",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-112","12.2 LARGE ROOM R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
