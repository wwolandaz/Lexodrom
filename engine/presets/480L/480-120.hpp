#pragma once
// 480L · 480-120 · 12.0 WET & TACKY
// Один пресет. Общая арифметика в algorithms/480L/random_hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_random_hall(Dsp &,uint32_t,int,int);
namespace p480_120 {

static constexpr Patch dsp{kernel_480L_random_hall, "480L/random_hall", R"DSP(480L · 12.0 WET & TACKY
48000 Гц · входов 2 · выходов 2 · 255 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ Вращающиеся пары SPIN / WANDER
Коды SPIN 48, WANDER 91, SIZE 23.

Ключ   Диапазон      Старт    Обозначение на панели       Обработчик
   2       0 … 64        41   RTM RT MID SEC              Graph · RandomRT480
   6       0 … 255       23   SHP SHAPE                   Graph · RandomShape480
   5       0 … 255       60   SPR SPREAD                  Graph · RandomSpread480
   0       0 … 38        23   SIZ SIZE METERS             Graph · RandomSize480
  16       0 … 63        40   HFC HF CUTOFF HZ            Graph · RandomCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC           Graph · Predelay480
   3       0 … 9          3   BAS BASS MULTPLY            Graph · RandomBass480
  17       0 … 92        32   XOV CROSSOVER HZ            Graph · RandomXover480
  15       0 … 63        29   RTC RT HF CUT HZ            Graph · RandomLoopCut480
  18       0 … 99        70   DIF DIFFUSION               Graph · Network480
  19       0 … 19         0   MOD MODE                    Graph · RandomMode480
   1       0 … 255      255   MIX WET/DRY MIX             Graph · RandomMix480
   8       0 … 26        13   PRE ECHO LEVEL 1 L>L        Graph · PreEchoLevel480
  10       0 … 26        13   -ECH ECHO LEVEL 2 R>R       Graph · PreEchoLevel480
  12       0 … 26        13   O LE ECHO LEVEL 3 R>L       Graph · PreEchoLevel480
  14       0 … 26        13   VELS ECHO LEVEL 4 L>R       Graph · PreEchoLevel480
  20       0 … 48        48   SPN SPIN RATE               Graph · Rate
  21       0 … 255       91   WND WANDER                  Graph · Depth
   7       0 … 205        7   PRE ECHO DELAY 1 MS         Graph · PreEchoDelay480
   9       0 … 205        9   -ECH ECHO DELAY 2 MS        Graph · PreEchoDelay480
  11       0 … 205       14   O DE ECHO DELAY 3 MS        Graph · PreEchoDelay480
  13       0 … 205       17   LAYS ECHO DELAY 4 MS        Graph · PreEchoDelay480
  24       0 … 255        0   SHL OUTPUT SHELF            Graph · RandomShelf480
  23       0 … 254      160   LEV REVERB LEVEL NORM=160   Graph · RandomLevel480

Дерево сигнала при заводских настройках · от выхода к источникам
Random Hall. SPIN задаёт скорость смены весов, WANDER сдвигает затихшие отводы.
Память · записей A = 18, B = 19. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z4
   └─ отвод p[107] · 1 ← A5 · p[125] · сумма
      ├─ отвод p[101] · 674 ← A9 · p[159] · сумма
      │  ├─ отвод p[145] · 444 ← A8 · p[152] · сумма
      │  │  ├─ отвод p[145] · 444 ← ↩ A8
      │  │  ├─ отвод p[130] · 270 ← A7 · p[140] · сумма
      │  │  │  ├─ отвод p[130] · 270 ← ↩ A7
      │  │  │  └─ вход L
      │  │  └─ вход L
      │  ├─ отвод p[130] · 270 ← см. A7
      │  └─ вход L
      ├─ отвод p[97] · 2 ← см. A9
      ├─ отвод p[93] · 2673 ← A17 · p[241] · сумма
      │  ├─ отвод p[219] · 387 ← A15 · p[227] · сумма
      │  │  ├─ отвод p[203] · 1285 ← A14 · p[215] · сумма
      │  │  │  ├─ отвод p[203] · 1285 ← ↩ A14
      │  │  │  └─ отвод p[207] · 24 ← см. A16
      │  │  └─ отвод p[207] · 24 ← A16 · p[231] · сумма
      │  │     ├─ отвод p[219] · 387 ← ↩ A15
      │  │     └─ отвод p[223] · 0 ← см. A13
      │  └─ отвод p[223] · 0 ← A13 · p[211] · сумма
      │     ├─ отвод p[200] · 1 ← см. A9
      │     └─ отвод p[192] · 3731 ← A3 · p[28] · сумма
      │        ├─ отвод p[11] · 1368 ← см. A2
      │        ├─ кадр −1 ← см. Z1
      │        ├─ кадр −1 ← см. Z0
      │        └─ отвод p[4] · 1 ← см. A1
      ├─ отвод p[47] · 1346 ← B7 · p[133] · сумма
      │  ├─ отвод p[119] · 367 ← B6 · p[127] · сумма
      │  │  ├─ отвод p[119] · 367 ← ↩ B6
      │  │  └─ отвод p[120] · 6 ← B10 · p[154] · сумма
      │  │     ├─ отвод p[139] · 234 ← см. B9
      │  │     └─ вход R
      │  └─ отвод p[120] · 6 ← см. B10
      ├─ отвод p[45] · 618 ← B18 · p[237] · сумма
      │  ├─ отвод p[214] · 723 ← B16 · p[221] · сумма
      │  │  ├─ отвод p[198] · 2266 ← B15 · p[208] · сумма
      │  │  │  ├─ отвод p[198] · 2266 ← ↩ B15
      │  │  │  └─ отвод p[201] · 24 ← см. B17
      │  │  └─ отвод p[201] · 24 ← B17 · p[224] · сумма
      │  │     ├─ отвод p[214] · 723 ← ↩ B16
      │  │     └─ отвод p[217] · 0 ← см. B14
      │  └─ отвод p[217] · 0 ← B14 · p[205] · сумма
      │     ├─ отвод p[194] · 198 ← см. B7
      │     └─ отвод p[186] · 3743 ← B3 · p[22] · сумма
      │        ├─ отвод p[6] · 1356 ← см. B2
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← см. Z3
      ├─ отвод p[41] · 1435 ← см. B15
      ├─ отвод p[39] · 3348 ← см. B3
      ├─ отвод p[35] · 1206 ← см. B3
      ├─ отвод p[33] · 462 ← B2 · p[15] · сумма
      │  ├─ отвод p[6] · 1356 ← ↩ B2
      │  ├─ кадр −1 ← Z2 · сумма
      │  │  ├─ отвод p[233] · 1 ← B19 · p[246] · сумма
      │  │  │  ├─ отвод p[233] · 1 ← ↩ B19
      │  │  │  └─ отвод p[230] · 5130 ← см. B13
      │  │  └─ отвод p[230] · 5130 ← B13 · p[189] · сумма
      │  │     ├─ отвод p[173] · 702 ← см. B12
      │  │     ├─ отвод p[158] · 1014 ← см. B7
      │  │     ├─ отвод p[132] · 2672 ← см. A17
      │  │     └─ отвод p[166] · 1 ← см. B11
      │  └─ кадр −1 ← Z3
      │     └─ отвод p[254] · 0 ← B1 · p[8] · сумма
      │        ├─ кадр −1 ← см. Z2
      │        └─ кадр −1 ← ↩ Z3
      ├─ отвод p[27] · 4353 ← см. B13
      ├─ отвод p[19] · 1585 ← см. B13
      ├─ отвод p[84] · 1065 ← см. A17
      ├─ отвод p[81] · 343 ← см. A14
      ├─ отвод p[77] · 2328 ← см. A3
      ├─ отвод p[73] · 1308 ← A2 · p[20] · сумма
      │  ├─ отвод p[11] · 1368 ← ↩ A2
      │  ├─ кадр −1 ← Z1 · сумма
      │  │  ├─ отвод p[239] · 4326 ← A12 · p[195] · сумма
      │  │  │  ├─ отвод p[178] · 774 ← см. A11
      │  │  │  ├─ отвод p[164] · 539 ← см. A9
      │  │  │  ├─ отвод p[147] · 2087 ← см. B18
      │  │  │  └─ отвод p[171] · 1 ← см. A10
      │  │  └─ отвод p[235] · 1 ← A18 · p[251] · сумма
      │  │     ├─ отвод p[239] · 4326 ← см. A12
      │  │     └─ отвод p[235] · 1 ← ↩ A18
      │  ├─ кадр −1 ← Z0
      │  │  └─ отвод p[239] · 4326 ← см. A12
      │  └─ отвод p[4] · 1 ← A1 · p[13] · сумма
      │     ├─ кадр −1 ← см. Z1
      │     ├─ кадр −1 ← см. Z0
      │     └─ отвод p[4] · 1 ← ↩ A1
      ├─ отвод p[71] · 3691 ← см. A12
      ├─ отвод p[67] · 2248 ← см. A12
      ├─ отвод p[61] · 375 ← см. A12
      └─ отвод p[103] · 1 ← A4 · p[113] · сумма
         ├─ отвод p[101] · 674 ← см. A9
         ├─ отвод p[97] · 2 ← см. A9
         ├─ отвод p[93] · 2673 ← см. A17
         ├─ отвод p[47] · 1346 ← см. B7
         ├─ отвод p[45] · 618 ← см. B18
         ├─ отвод p[41] · 1435 ← см. B15
         ├─ отвод p[39] · 3348 ← см. B3
         ├─ отвод p[35] · 1206 ← см. B3
         ├─ отвод p[33] · 462 ← см. B2
         ├─ отвод p[27] · 4353 ← см. B13
         ├─ отвод p[19] · 1585 ← см. B13
         ├─ отвод p[84] · 1065 ← см. A17
         ├─ отвод p[81] · 343 ← см. A14
         ├─ отвод p[77] · 2328 ← см. A3
         ├─ отвод p[73] · 1308 ← см. A2
         ├─ отвод p[71] · 3691 ← см. A12
         ├─ отвод p[67] · 2248 ← см. A12
         ├─ отвод p[61] · 375 ← см. A12
         └─ отвод p[103] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z5
   └─ отвод p[116] · 1 ← B5 · p[123] · сумма
      ├─ отвод p[95] · 2 ← см. B7
      ├─ отвод p[91] · 866 ← см. B7
      ├─ отвод p[88] · 1500 ← см. B18
      ├─ отвод p[59] · 1634 ← см. A9
      ├─ отвод p[55] · 2139 ← см. A17
      ├─ отвод p[53] · 318 ← см. A15
      ├─ отвод p[49] · 3630 ← см. A3
      ├─ отвод p[43] · 1309 ← см. A3
      ├─ отвод p[37] · 652 ← см. A2
      ├─ отвод p[31] · 3291 ← см. A12
      ├─ отвод p[25] · 1393 ← см. A12
      ├─ отвод p[79] · 279 ← см. B16
      ├─ отвод p[75] · 439 ← см. B15
      ├─ отвод p[69] · 2613 ← см. B3
      ├─ отвод p[65] · 398 ← см. B3
      ├─ отвод p[63] · 4963 ← см. B13
      ├─ отвод p[57] · 2687 ← см. B13
      ├─ отвод p[51] · 548 ← см. B13
      └─ отвод p[99] · 1 ← B4 · p[109] · сумма
         ├─ отвод p[95] · 2 ← см. B7
         ├─ отвод p[91] · 866 ← см. B7
         ├─ отвод p[88] · 1500 ← см. B18
         ├─ отвод p[59] · 1634 ← см. A9
         ├─ отвод p[55] · 2139 ← см. A17
         ├─ отвод p[53] · 318 ← см. A15
         ├─ отвод p[49] · 3630 ← см. A3
         ├─ отвод p[43] · 1309 ← см. A3
         ├─ отвод p[37] · 652 ← см. A2
         ├─ отвод p[31] · 3291 ← см. A12
         ├─ отвод p[25] · 1393 ← см. A12
         ├─ отвод p[79] · 279 ← см. B16
         ├─ отвод p[75] · 439 ← см. B15
         ├─ отвод p[69] · 2613 ← см. B3
         ├─ отвод p[65] · 398 ← см. B3
         ├─ отвод p[63] · 4963 ← см. B13
         ├─ отвод p[57] · 2687 ← см. B13
         ├─ отвод p[51] · 548 ← см. B13
         └─ отвод p[99] · 1 ← ↩ B4
Ветвь B9 · p[148]
├─ отвод p[139] · 234 ← ↩ B9
└─ вход R
Ветвь B12 · p[182]
├─ отвод p[173] · 702 ← ↩ B12
├─ отвод p[158] · 1014 ← см. B7
├─ отвод p[132] · 2672 ← см. A17
└─ отвод p[166] · 1 ← B11 · p[175] · сумма
   ├─ отвод p[158] · 1014 ← см. B7
   ├─ отвод p[132] · 2672 ← см. A17
   └─ отвод p[166] · 1 ← ↩ B11
Ветвь A11 · p[187]
├─ отвод p[178] · 774 ← ↩ A11
├─ отвод p[164] · 539 ← см. A9
├─ отвод p[147] · 2087 ← см. B18
└─ отвод p[171] · 1 ← A10 · p[180] · сумма
   ├─ отвод p[164] · 539 ← см. A9
   ├─ отвод p[147] · 2087 ← см. B18
   └─ отвод p[171] · 1 ← ↩ A10
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Initial rotating pairs in Q8. Each tap specifies its signed gain,
// publication phase, delay edge and center at minimum wander.
// Бюджет до старта аудио в тактах двух каналов. Порядок диапазонов
// задан HallClock::duration. Позиции и усиления вычисляются в Spin480::recall.
static constexpr HallClock scanClock{
    {{2490053,2487787},{2490018,2487787},{2490029,2487809},{2490040,2487774},
     {2489659,2487715},{2489659,2487680},{2489666,2487676},
     {2489644,2487711},{2489662,2487683},{2489669,2487679},{2489658,2487714}},
    {{2489426,2487482},{2489712,2487722},{2489426,2487482},{2489666,2487676},{2489472,2487482}}
};
static constexpr Spin480Spec spin={48,91,23,false,{
    {4,0,207,1,false,{
        {128,22528,26446,1,{{211,96,203,12540,-219,227},{227,92,219,12960,-235,241}}},
        {144,17280,33906,1,{{31,154,25,3067},{37,152,31,4657}}},
        {144,2178,36981,-1,{{67,142,61,1975},{71,140,67,3787}}},
        {144,2178,36981,-1,{{43,150,37,6541},{49,148,43,8383}}},
    }},
    {4,2,90,1,false,{
        {128,6820,32628,-1,{{205,98,198,14010,-214,221},{221,94,214,14550,-230,237}}},
        {144,2178,36981,-1,{{27,156,19,3523},{33,154,27,5647}}},
        {144,16704,33906,1,{{57,146,51,2281},{63,144,57,4453}}},
        {144,4482,37064,-1,{{69,141,65,8413},{75,139,69,10567}}},
    }}
},&scanClock};
static constexpr Model movement={"480-120",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=1;
    return opts;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(2,0,64,41,"RTM RT MID SEC"), Graph, RandomRT480, {}},
    {dial(6,0,255,23,"SHP SHAPE"), Graph, RandomShape480, {}},
    {dial(5,0,255,60,"SPR SPREAD"), Graph, RandomSpread480, {}},
    {dial(0,0,38,23,"SIZ SIZE METERS"), Graph, RandomSize480, {}},
    {dial(16,0,63,40,"HFC HF CUTOFF HZ"), Graph, RandomCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {1,47599,1}, {95,45762,1}, {97,45762,1}, {158,46774,0}, {162,50433,0}, {164,46299,0}, {168,49466,0}, {194,45958,0}, {200,45761,0}, {249,48800,0}
    }},
    {dial(3,0,9,3,"BAS BASS MULTPLY"), Graph, RandomBass480, {}},
    {dial(17,0,92,32,"XOV CROSSOVER HZ"), Graph, RandomXover480, {}},
    {dial(15,0,63,29,"RTC RT HF CUT HZ"), Graph, RandomLoopCut480, {}},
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
    {dial(8,0,26,13,"PRE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,13,"-ECH ECHO LEVEL 2 R>R"), Graph, Normal, {
        {94, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,13,"O LE ECHO LEVEL 3 R>L"), Graph, Normal, {
        {50, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,13,"VELS ECHO LEVEL 4 L>R"), Graph, Normal, {
        {60, PreEchoLevel480, {}},
    }},
    {dial(20,0,48,48,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(21,0,255,91,"WND WANDER"), Graph, Depth, {}},
    {dial(7,0,205,7,"PRE ECHO DELAY 1 MS"), Graph, Normal, {
        {101, PreEchoDelay480, {}, 45760},
    }},
    {dial(9,0,205,9,"-ECH ECHO DELAY 2 MS"), Graph, Normal, {
        {91, PreEchoDelay480, {}, 45760},
    }},
    {dial(11,0,205,14,"O DE ECHO DELAY 3 MS"), Graph, Normal, {
        {47, PreEchoDelay480, {}, 45760},
    }},
    {dial(13,0,205,17,"LAYS ECHO DELAY 4 MS"), Graph, Normal, {
        {59, PreEchoDelay480, {}, 45760},
    }},
    {dial(24,0,255,0,"SHL OUTPUT SHELF"), Graph, RandomShelf480, {}},
    {dial(23,0,254,160,"LEV REVERB LEVEL NORM=160"), Graph, RandomLevel480, {}},
};

static constexpr PanelSpec panel={"480-120",24,fields,nullptr,0,0,0,656};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-120","12.0 WET & TACKY",480,48000,2,255,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_random_hall, factory::layout480L_random_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
