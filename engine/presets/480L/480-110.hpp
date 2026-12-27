#pragma once
// 480L · 480-110 · 11.0 AUTO PARK R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_110 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 11.0 AUTO PARK R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 34, WANDER 88, SIZE 38.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        53   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255      149   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255      255   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        38   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        39   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255       12   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        24   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        32   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        98   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26        17   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26        17   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26        14   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26        14   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        34   SPN SPIN RATE               Graph · Rate
  21       0 … 255       88   WND WANDER                  Graph · Depth
   7       0 … 205       11   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        8   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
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
      ├─ отвод p[101] · 1058 ← A9 · p[159] · сумма
      │  ├─ отвод p[145] · 722 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 722 ← ↩ A8
      │  │  ├─ отвод p[130] · 438 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 438 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 438 ← см. A7
      │  └─ вход L
      ├─ отвод p[93] · 4475 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 529 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 2056 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 2056 ← ↩ A14
      │  │  │  └─ отвод p[207] · 39 ← см. A16
      │  │  └─ отвод p[207] · 39 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 529 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211]
      │     └─ отвод p[192] · 6063 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 2223 ← см. A2
      │        ├─ отвод p[1] · 9078 ← см. A9
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[47] · 1922 ← B7 · p[133] · сумма
      │  ├─ отвод p[119] · 595 ← B6 · p[127] · сумма
      │  │  ├─ отвод p[119] · 595 ← ↩ B6
      │  │  └─ отвод p[120] · 10 ← B10 · p[154] · сумма
      │  │     ├─ отвод p[139] · 380 ← см. B9
      │  │     └─ вход R
      │  └─ отвод p[120] · 10 ← см. B10
      ├─ отвод p[45] · 1874 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 1164 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 2822 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 2822 ← ↩ B15
      │  │  │  └─ отвод p[201] · 39 ← см. B17
      │  │  └─ отвод p[201] · 39 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 1164 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205]
      │     └─ отвод p[186] · 6083 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 2204 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 2331 ← см. B15
      ├─ отвод p[39] · 5440 ← см. B3
      ├─ отвод p[35] · 1959 ← см. B3
      ├─ отвод p[33] · 751 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 2204 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[249] · 14261 ← см. B7
      │  │  └─ отвод p[230] · 8336 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 1141 ← см. B12
      │  │     ├─ отвод p[162] · 19776 ← см. B7
      │  │     ├─ отвод p[158] · 5523 ← см. B7
      │  │     ├─ отвод p[132] · 4474 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 6586 ← см. B13
      ├─ отвод p[19] · 2592 ← см. B13
      ├─ отвод p[84] · 1862 ← см. A17
      ├─ отвод p[81] · 557 ← см. A14
      ├─ отвод p[77] · 3783 ← см. A3
      ├─ отвод p[73] · 2125 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 2223 ← ↩ A2
      │  ├─ отвод p[1] · 9078 ← см. A9
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 7030 ← A12 · p[195] · сумма
      │  │     ├─ отвод p[178] · 1258 ← см. A11
      │  │     ├─ отвод p[168] · 17133 ← см. A9
      │  │     ├─ отвод p[164] · 3475 ← см. A9
      │  │     ├─ отвод p[147] · 4262 ← см. B18
      │  │     └─ отвод p[171] · 1 ← см. A10
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ отвод p[1] · 9078 ← см. A9
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 5997 ← см. A12
      ├─ отвод p[67] · 3431 ← см. A12
      ├─ отвод p[61] · 1069 ← A11 · p[187] · сумма
      │  ├─ отвод p[178] · 1258 ← ↩ A11
      │  ├─ отвод p[168] · 17133 ← см. A9
      │  ├─ отвод p[164] · 3475 ← см. A9
      │  ├─ отвод p[147] · 4262 ← см. B18
      │  └─ отвод p[171] · 1 ← A10 · p[180] · сумма
      │     ├─ отвод p[168] · 17133 ← см. A9
      │     ├─ отвод p[164] · 3475 ← см. A9
      │     ├─ отвод p[147] · 4262 ← см. B18
      │     └─ отвод p[171] · 1 ← ↩ A10
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[101] · 1058 ← см. A9
         ├─ отвод p[93] · 4475 ← см. A17
         ├─ отвод p[47] · 1922 ← см. B7
         ├─ отвод p[45] · 1874 ← см. B18
         ├─ отвод p[41] · 2331 ← см. B15
         ├─ отвод p[39] · 5440 ← см. B3
         ├─ отвод p[35] · 1959 ← см. B3
         ├─ отвод p[33] · 751 ← см. B2
         ├─ отвод p[27] · 6586 ← см. B13
         ├─ отвод p[19] · 2592 ← см. B13
         ├─ отвод p[84] · 1862 ← см. A17
         ├─ отвод p[81] · 557 ← см. A14
         ├─ отвод p[77] · 3783 ← см. A3
         ├─ отвод p[73] · 2125 ← см. A2
         ├─ отвод p[71] · 5997 ← см. A12
         ├─ отвод p[67] · 3431 ← см. A12
         ├─ отвод p[61] · 1069 ← см. A11
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[91] · 770 ← см. B7
      ├─ отвод p[88] · 3308 ← см. B18
      ├─ отвод p[59] · 2306 ← см. A9
      ├─ отвод p[55] · 3607 ← см. A17
      ├─ отвод p[53] · 19 ← см. A17
      ├─ отвод p[49] · 5898 ← см. A3
      ├─ отвод p[43] · 1256 ← см. A3
      ├─ отвод p[37] · 1067 ← см. A2
      ├─ отвод p[31] · 4860 ← см. A12
      ├─ отвод p[25] · 1734 ← см. A12
      ├─ отвод p[79] · 149 ← см. B18
      ├─ отвод p[75] · 712 ← см. B15
      ├─ отвод p[69] · 4025 ← см. B3
      ├─ отвод p[65] · 716 ← см. B3
      ├─ отвод p[63] · 8064 ← см. B13
      ├─ отвод p[57] · 4233 ← см. B13
      ├─ отвод p[51] · 858 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[91] · 770 ← см. B7
         ├─ отвод p[88] · 3308 ← см. B18
         ├─ отвод p[59] · 2306 ← см. A9
         ├─ отвод p[55] · 3607 ← см. A17
         ├─ отвод p[53] · 19 ← см. A17
         ├─ отвод p[49] · 5898 ← см. A3
         ├─ отвод p[43] · 1256 ← см. A3
         ├─ отвод p[37] · 1067 ← см. A2
         ├─ отвод p[31] · 4860 ← см. A12
         ├─ отвод p[25] · 1734 ← см. A12
         ├─ отвод p[79] · 149 ← см. B18
         ├─ отвод p[75] · 712 ← см. B15
         ├─ отвод p[69] · 4025 ← см. B3
         ├─ отвод p[65] · 716 ← см. B3
         ├─ отвод p[63] · 8064 ← см. B13
         ├─ отвод p[57] · 4233 ← см. B13
         ├─ отвод p[51] · 858 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B9 · p[148]
├─ отвод p[139] · 380 ← ↩ B9
└─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 1141 ← ↩ B12
├─ отвод p[162] · 19776 ← см. B7
├─ отвод p[158] · 5523 ← см. B7
├─ отвод p[132] · 4474 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[162] · 19776 ← см. B7
   ├─ отвод p[158] · 5523 ← см. B7
   ├─ отвод p[132] · 4474 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2493547,2490328},{2493534,2490328},{2493534,2490339},{2493545,2490304},
     {2493545,2490326},{2493545,2490326},{2493646,2490469},
     {2493541,2490322},{2493548,2490329},{2493649,2490461},{2493544,2490325}},
    {{2493682,2490441},{2493602,2490361},{2493716,2490521},{2493545,2490326},{2493545,2490326}}
};
static constexpr Spin480Spec spin={34,88,38,false,{
    {4,2,101,1,true,{
        {128,8821,32076,-1,{{211,96,203,20208,-219,227},{227,92,219,20891,-235,241}}},
        {144,21351,32318,-1,{{31,154,25,4814},{37,152,31,7398}}},
        {144,34428,15660,-1,{{67,142,61,3040},{71,140,67,5984}}},
        {144,34484,15480,-1,{{43,150,37,10459},{49,148,43,13453}}},
    }},
    {4,1,251,1,true,{
        {128,31231,11680,-1,{{205,98,198,22597,-214,221},{221,94,214,23475,-230,237}}},
        {144,34484,15480,-1,{{27,156,19,5555},{33,154,27,9007}}},
        {144,21711,32144,-1,{{57,146,51,3537},{63,144,57,7066}}},
        {144,35102,13320,-1,{{69,141,65,13501},{75,139,69,17002}}},
    }}
},&scanClock};
static constexpr Model movement={"480-110",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,53,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,149,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,255,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,38,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,39,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,12,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,53686,1}, {95,45762,1}, {97,45762,1}, {158,50131,0}, {164,48083,0}, {168,61741,0}, {194,46614,0}, {200,45761,0}, {249,58869,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,24,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,32,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,98,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(12,0,26,14,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,14,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,88,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,11,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,8,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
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

static constexpr PanelSpec panel={"480-110",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-110","11.0 AUTO PARK R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
