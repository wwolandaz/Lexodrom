#pragma once
// 480L · 480-115 · 12.5 VERY SMALL R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_115 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.5 VERY SMALL R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 52, SIZE 4.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        27   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255        8   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255        0   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38         4   SIZ SIZE METERS             Graph · RandomSize480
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
      ├─ отвод p[97] · 2 ← A9 · p[159] · сумма
      │  ├─ отвод p[145] · 93 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 93 ← ↩ A8
      │  │  ├─ отвод p[130] · 56 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 56 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 56 ← см. A7
      │  └─ вход L
      ├─ отвод p[93] · 496 ← A15 · p[227] · сумма
      │  ├─ отвод p[203] · 68 ← A17 · p[241] · сумма
      │  │  ├─ отвод p[219] · 342 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 68 ← ↩ A17
      │  │  │  └─ отвод p[207] · 5 ← см. A16
      │  │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │  │     ├─ отвод p[200] · 1 ← см. A9
      │  │     └─ отвод p[192] · 776 ← см. A3
      │  └─ отвод p[207] · 5 ← A16 · p[231] · сумма
      │     ├─ отвод p[219] · 342 ← см. A14
      │     └─ отвод p[223] · 0 ← см. A13
      ├─ отвод p[45] · 76 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 113 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 563 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 563 ← ↩ B15
      │  │  │  └─ отвод p[201] · 5 ← см. B17
      │  │  └─ отвод p[201] · 5 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 113 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 87 ← B7 · p[133] · сумма
      │     │  ├─ отвод p[119] · 77 ← см. B6
      │     │  └─ отвод p[120] · 2 ← см. B10
      │     └─ отвод p[186] · 779 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 283 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 299 ← см. B15
      ├─ отвод p[39] · 697 ← см. B3
      ├─ отвод p[35] · 251 ← см. B3
      ├─ отвод p[33] · 96 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 283 ← ↩ B2
      │  ├─ кадр −1 ← Z2
      │  │  └─ отвод p[230] · 1069 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 146 ← см. B12
      │  │     ├─ отвод p[132] · 495 ← см. A15
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 924 ← см. B13
      ├─ отвод p[19] · 262 ← см. B13
      ├─ отвод p[84] · 161 ← см. A15
      ├─ отвод p[81] · 72 ← см. A14
      ├─ отвод p[77] · 485 ← A3 · p[28] · сумма
      │  ├─ отвод p[11] · 285 ← A2 · p[20] · сумма
      │  │  ├─ отвод p[11] · 285 ← ↩ A2
      │  │  ├─ кадр −1 ← Z0
      │  │  │  └─ отвод p[239] · 902 ← см. A12
      │  │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │  │     ├─ кадр −1 ← см. Z0
      │  │     └─ отвод p[4] · 1 ← ↩ A1
      │  ├─ кадр −1 ← см. Z0
      │  └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[73] · 272 ← см. A2
      ├─ отвод p[71] · 770 ← A12 · p[195] · сумма
      │  ├─ отвод p[178] · 161 ← A11 · p[187] · сумма
      │  │  ├─ отвод p[178] · 161 ← ↩ A11
      │  │  ├─ отвод p[147] · 381 ← см. B18
      │  │  └─ отвод p[171] · 1 ← A10 · p[180] · сумма
      │  │     ├─ отвод p[147] · 381 ← см. B18
      │  │     └─ отвод p[171] · 1 ← ↩ A10
      │  ├─ отвод p[147] · 381 ← см. B18
      │  └─ отвод p[171] · 1 ← см. A10
      ├─ отвод p[67] · 462 ← см. A12
      ├─ отвод p[61] · 48 ← см. A11
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[97] · 2 ← см. A9
         ├─ отвод p[93] · 496 ← см. A15
         ├─ отвод p[45] · 76 ← см. B18
         ├─ отвод p[41] · 299 ← см. B15
         ├─ отвод p[39] · 697 ← см. B3
         ├─ отвод p[35] · 251 ← см. B3
         ├─ отвод p[33] · 96 ← см. B2
         ├─ отвод p[27] · 924 ← см. B13
         ├─ отвод p[19] · 262 ← см. B13
         ├─ отвод p[84] · 161 ← см. A15
         ├─ отвод p[81] · 72 ← см. A14
         ├─ отвод p[77] · 485 ← см. A3
         ├─ отвод p[73] · 272 ← см. A2
         ├─ отвод p[71] · 770 ← см. A12
         ├─ отвод p[67] · 462 ← см. A12
         ├─ отвод p[61] · 48 ← см. A11
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[95] · 2 ← см. B7
      ├─ отвод p[88] · 260 ← см. B18
      ├─ отвод p[55] · 385 ← см. A15
      ├─ отвод p[53] · 335 ← см. A14
      ├─ отвод p[49] · 756 ← см. A3
      ├─ отвод p[43] · 326 ← см. A3
      ├─ отвод p[37] · 227 ← см. A2
      ├─ отвод p[31] · 702 ← см. A12
      ├─ отвод p[25] · 307 ← см. A12
      ├─ отвод p[79] · 531 ← см. B15
      ├─ отвод p[75] · 92 ← см. B15
      ├─ отвод p[69] · 537 ← см. B3
      ├─ отвод p[65] · 173 ← см. B2
      ├─ отвод p[63] · 1035 ← см. B13
      ├─ отвод p[57] · 555 ← см. B13
      ├─ отвод p[51] · 257 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[95] · 2 ← см. B7
         ├─ отвод p[88] · 260 ← см. B18
         ├─ отвод p[55] · 385 ← см. A15
         ├─ отвод p[53] · 335 ← см. A14
         ├─ отвод p[49] · 756 ← см. A3
         ├─ отвод p[43] · 326 ← см. A3
         ├─ отвод p[37] · 227 ← см. A2
         ├─ отвод p[31] · 702 ← см. A12
         ├─ отвод p[25] · 307 ← см. A12
         ├─ отвод p[79] · 531 ← см. B15
         ├─ отвод p[75] · 92 ← см. B15
         ├─ отвод p[69] · 537 ← см. B3
         ├─ отвод p[65] · 173 ← см. B2
         ├─ отвод p[63] · 1035 ← см. B13
         ├─ отвод p[57] · 555 ← см. B13
         ├─ отвод p[51] · 257 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B6 · p[127]
├─ отвод p[119] · 77 ← ↩ B6
└─ отвод p[120] · 2 ← B10 · p[154] · сумма
   ├─ отвод p[139] · 48 ← B9 · p[148] · сумма
   │  ├─ отвод p[139] · 48 ← ↩ B9
   │  └─ вход R
   └─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 146 ← ↩ B12
├─ отвод p[132] · 495 ← см. A15
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[132] · 495 ← см. A15
   └─ отвод p[166] · 1 ← ↩ B11
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2485813,2482831},{2485789,2482842},{2485789,2482842},{2485789,2482807},
     {2484454,2482197},{2484454,2482208},{2484461,2482204},
     {2484450,2482228},{2484457,2482211},{2484464,2482207},{2484453,2482196}},
    {{2484625,2482414},{2484614,2482414},{2484465,2482243},{2484454,2482208},{2484122,2482128}}
};
static constexpr Spin480Spec spin={43,52,4,false,{
    {4,3,60,0,true,{
        {128,16896,29567,1,{{211,96,203,2826,-219,227},{227,92,219,2913,-235,241}}},
        {144,8712,36100,1,{{31,154,25,853},{37,152,31,1184}}},
        {144,10439,36192,-1,{{67,142,61,626},{71,140,67,1003}}},
        {144,10439,36192,-1,{{43,150,37,1577},{49,148,43,1961}}},
    }},
    {4,2,147,1,false,{
        {128,12374,31279,-1,{{205,98,198,3132,-214,221},{221,94,214,3245,-230,237}}},
        {144,10439,36192,-1,{{27,156,19,948},{33,154,27,1391}}},
        {144,8316,36100,1,{{57,146,51,689},{63,144,57,1142}}},
        {144,12815,35630,-1,{{69,141,65,1967},{75,139,69,2416}}},
    }}
},&scanClock};
static constexpr Model movement={"480-115",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,27,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,8,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,4,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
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

static constexpr PanelSpec panel={"480-115",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-115","12.5 VERY SMALL R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
