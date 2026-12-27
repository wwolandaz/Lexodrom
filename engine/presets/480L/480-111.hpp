#pragma once
// 480L · 480-111 · 12.1 MUSIC CLUB R
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_111 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.1 MUSIC CLUB R
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 43, WANDER 74, SIZE 25.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        34   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       40   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255       88   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        25   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        39   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        24   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        25   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        78   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26         0   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26         0   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26         0   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26         0   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        43   SPN SPIN RATE               Graph · Rate
  21       0 … 255       74   WND WANDER                  Graph · Depth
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
      ├─ отвод p[93] · 3191 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 340 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 1176 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 1176 ← ↩ A14
      │  │  │  └─ отвод p[207] · 26 ← см. A16
      │  │  └─ отвод p[207] · 26 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 340 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← A9 · p[159] · сумма
      │     │  ├─ отвод p[145] · 481 ← см. A8
      │     │  ├─ отвод p[130] · 292 ← см. A7
      │     │  └─ вход L
      │     └─ отвод p[192] · 4042 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 1482 ← см. A2
      │        ├─ отвод p[1] · 2442 ← см. A9
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[45] · 963 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 629 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 2315 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 2315 ← ↩ B15
      │  │  │  └─ отвод p[201] · 26 ← см. B17
      │  │  └─ отвод p[201] · 26 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 629 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 263 ← B7 · p[133] · сумма
      │     │  ├─ отвод p[119] · 397 ← см. B6
      │     │  └─ отвод p[120] · 7 ← см. B10
      │     └─ отвод p[186] · 4055 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 1469 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 1554 ← см. B15
      ├─ отвод p[39] · 3627 ← см. B3
      ├─ отвод p[35] · 1306 ← см. B3
      ├─ отвод p[33] · 500 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 1469 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[249] · 4037 ← см. B7
      │  │  └─ отвод p[230] · 5558 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 760 ← см. B12
      │  │     ├─ отвод p[158] · 1346 ← см. B7
      │  │     ├─ отвод p[132] · 3190 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 4220 ← см. B13
      ├─ отвод p[19] · 1888 ← см. B13
      ├─ отвод p[84] · 1449 ← см. A17
      ├─ отвод p[81] · 371 ← см. A14
      ├─ отвод p[77] · 2522 ← см. A3
      ├─ отвод p[73] · 1417 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 1482 ← ↩ A2
      │  ├─ отвод p[1] · 2442 ← см. A9
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 4687 ← A12 · p[195] · сумма
      │  │     ├─ отвод p[178] · 838 ← см. A11
      │  │     ├─ отвод p[164] · 716 ← см. A9
      │  │     ├─ отвод p[147] · 2555 ← см. B18
      │  │     └─ отвод p[171] · 1 ← см. A10
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ отвод p[1] · 2442 ← см. A9
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 3999 ← см. A12
      ├─ отвод p[67] · 2171 ← см. A12
      ├─ отвод p[61] · 314 ← см. A12
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[93] · 3191 ← см. A17
         ├─ отвод p[45] · 963 ← см. B18
         ├─ отвод p[41] · 1554 ← см. B15
         ├─ отвод p[39] · 3627 ← см. B3
         ├─ отвод p[35] · 1306 ← см. B3
         ├─ отвод p[33] · 500 ← см. B2
         ├─ отвод p[27] · 4220 ← см. B13
         ├─ отвод p[19] · 1888 ← см. B13
         ├─ отвод p[84] · 1449 ← см. A17
         ├─ отвод p[81] · 371 ← см. A14
         ├─ отвод p[77] · 2522 ← см. A3
         ├─ отвод p[73] · 1417 ← см. A2
         ├─ отвод p[71] · 3999 ← см. A12
         ├─ отвод p[67] · 2171 ← см. A12
         ├─ отвод p[61] · 314 ← см. A12
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[88] · 1919 ← см. B18
      ├─ отвод p[55] · 2612 ← см. A17
      ├─ отвод p[53] · 220 ← см. A17
      ├─ отвод p[49] · 3932 ← см. A3
      ├─ отвод p[43] · 1124 ← см. A3
      ├─ отвод p[37] · 278 ← см. A2
      ├─ отвод p[31] · 3069 ← см. A12
      ├─ отвод p[25] · 1161 ← см. A12
      ├─ отвод p[79] · 442 ← см. B16
      ├─ отвод p[75] · 475 ← см. B15
      ├─ отвод p[69] · 2566 ← см. B3
      ├─ отвод p[65] · 38 ← см. B3
      ├─ отвод p[63] · 5377 ← см. B13
      ├─ отвод p[57] · 2616 ← см. B13
      ├─ отвод p[51] · 378 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[88] · 1919 ← см. B18
         ├─ отвод p[55] · 2612 ← см. A17
         ├─ отвод p[53] · 220 ← см. A17
         ├─ отвод p[49] · 3932 ← см. A3
         ├─ отвод p[43] · 1124 ← см. A3
         ├─ отвод p[37] · 278 ← см. A2
         ├─ отвод p[31] · 3069 ← см. A12
         ├─ отвод p[25] · 1161 ← см. A12
         ├─ отвод p[79] · 442 ← см. B16
         ├─ отвод p[75] · 475 ← см. B15
         ├─ отвод p[69] · 2566 ← см. B3
         ├─ отвод p[65] · 38 ← см. B3
         ├─ отвод p[63] · 5377 ← см. B13
         ├─ отвод p[57] · 2616 ← см. B13
         ├─ отвод p[51] · 378 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь A8 · p[152]
├─ отвод p[145] · 481 ← ↩ A8
├─ отвод p[130] · 292 ← A7 · p[140] · сумма
│  ├─ отвод p[130] · 292 ← ↩ A7
│  └─ вход L
└─ вход L
Ветвь B6 · p[127]
├─ отвод p[119] · 397 ← ↩ B6
└─ отвод p[120] · 7 ← B10 · p[154] · сумма
   ├─ отвод p[139] · 253 ← B9 · p[148] · сумма
   │  ├─ отвод p[139] · 253 ← ↩ B9
   │  └─ вход R
   └─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 760 ← ↩ B12
├─ отвод p[158] · 1346 ← см. B7
├─ отвод p[132] · 3190 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[158] · 1346 ← см. B7
   ├─ отвод p[132] · 3190 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
Ветвь A11 · p[187]
├─ отвод p[178] · 838 ← ↩ A11
├─ отвод p[164] · 716 ← см. A9
├─ отвод p[147] · 2555 ← см. B18
└─ отвод p[171] · 1 ← A10 · p[180] · сумма
   ├─ отвод p[164] · 716 ← см. A9
   ├─ отвод p[147] · 2555 ← см. B18
   └─ отвод p[171] · 1 ← ↩ A10
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2488638,2486692},{2488660,2486703},{2488625,2486668},{2488625,2486668},
     {2488636,2486679},{2488636,2486690},{2488790,2486765},
     {2488632,2486675},{2488639,2486671},{2488793,2486790},{2488771,2486768}},
    {{2489462,2487531},{2488819,2486827},{2488762,2486827},{2488636,2486690},{2488636,2486690}}
};
static constexpr Spin480Spec spin={43,74,25,false,{
    {4,3,417,1,false,{
        {128,17600,29277,1,{{211,96,203,13562,-219,227},{227,92,219,14017,-235,241}}},
        {144,9504,35958,1,{{31,154,25,3300},{37,152,31,5022}}},
        {144,9647,36351,-1,{{67,142,61,2117},{71,140,67,4080}}},
        {144,10043,36351,-1,{{43,150,37,7063},{49,148,43,9059}}},
    }},
    {4,1,414,1,false,{
        {128,11670,31472,-1,{{205,98,198,15155,-214,221},{221,94,214,15740,-230,237}}},
        {144,10043,36351,-1,{{27,156,19,3794},{33,154,27,6095}}},
        {144,9108,36029,1,{{57,146,51,2448},{63,144,57,4801}}},
        {144,12023,35840,-1,{{69,141,65,9091},{75,139,69,11425}}},
    }}
},&scanClock};
static constexpr Model movement={"480-111",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,34,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,40,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,88,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,25,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,39,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,48202,1}, {95,45762,1}, {97,45762,1}, {158,47106,0}, {162,51967,0}, {164,46476,0}, {168,50682,0}, {194,46023,0}, {200,45761,0}, {249,49797,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,24,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,25,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
    {dial(18,0,99,78,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(21,0,255,74,"WND WANDER"), Graph, Depth, {}},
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

static constexpr PanelSpec panel={"480-111",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-111","12.1 MUSIC CLUB R",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
