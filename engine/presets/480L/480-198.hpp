#pragma once
// 480L · 480-198 · 20.8 HARD ECHOES
// Один пресет. Общая арифметика в algorithms/480L/echo.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_echo(Dsp &,uint32_t,int,int);
namespace p480_198 {

static constexpr Patch dsp{kernel_480L_echo, "480L/echo", R"DSP(480L · 20.8 HARD ECHOES
48000 Гц · входов 2 · выходов 2 · 208 коэффициентов и адресов
Стерео → буфер 16 отсчётов → обработка → L/R

Модуляция и контроллеры
└─ CHORUS · два контроллера по три голоса, по два отвода и одному весу на голос.
   MASTER DLY складывается со временем каждого голоса до ограничения 15700.

Ключ   Диапазон      Старт    Обозначение на панели    Обработчик
  26       0 … 99         0   DIF DIFFUSION            Graph · Network480
  28       0 … 1          0   DOF DIFFUSOR OFF 0=OFF   Graph
  27       0 … 63        51   ROL ROLLOFF HZ           Graph · EchoControl480
  29       0 … 13        13   CHO CHORUS               Graph · EchoChorus480
   0       0 … 15700      0   DLY MASTER DLY MS        Graph · EchoControl480
   7       0 … 255      255   MIX WET/DRY MIX          Graph · EchoControl480
   8       0 … 26        23   [ ECHO LEVEL 1 L>L       Graph · EchoControl480
   9       0 … 26        19   VOIC ECHO LEVEL 2 R>R    Graph · EchoControl480
  10       0 … 26        20   E ECHO LEVEL 3 L>L       Graph · EchoControl480
  11       0 … 26        20   LEV ECHO LEVEL 4 R>R     Graph · EchoControl480
  12       0 … 26        19   ELS ECHO LEVEL 5 L>L     Graph · EchoControl480
  13       0 … 26        23   ] ECHO LEVEL 6 R>R       Graph · EchoControl480
   1       0 … 15700      0   [ ECHO DELAY 1 MS        Graph · EchoControl480
   2       0 … 15700   4574   VOIC ECHO DELAY 2 MS     Graph · EchoControl480
   3       0 … 15700    618   E ECHO DELAY 3 MS        Graph · EchoControl480
   4       0 … 15700    494   DEL ECHO DELAY 4 MS      Graph · EchoControl480
   5       0 … 15700   3894   AYS ECHO DELAY 5 MS      Graph · EchoControl480
   6       0 … 15700      0   ] ECHO DELAY 6 MS        Graph · EchoControl480
  20       0 … 198      107   [ FEEDBACK 1 L>L         Graph · EchoControl480
  21       0 … 198       77   FEED FEEDBACK 2 R>R      Graph · EchoControl480
  22       0 … 198      126   BACK FEEDBACK 3 R>L      Graph · EchoControl480
  23       0 … 198      126   FEEDBACK 4 L>R           Graph · EchoControl480
  24       0 … 198      121   FEEDBACK 5 L>L           Graph · EchoControl480
  25       0 … 198      107   ] FEEDBACK 6 R>R         Graph · EchoControl480
  14       0 … 112       57   [ V VOICE1 L PAN         Graph · EchoControl480
  15       0 … 112        0   OICE VOICE2 L PAN        Graph · EchoControl480
  16       0 … 112        0   PAN VOICE3 L PAN         Graph · EchoControl480
  17       0 … 112      112   S VOICE4 R PAN           Graph · EchoControl480
  18       0 … 112      112   VOICE5 R PAN             Graph · EchoControl480
  19       0 … 112       57   ] VOICE6 R PAN           Graph · EchoControl480

Дерево сигнала при заводских настройках · от выхода к источникам
Эхо. Два независимых банка кольцевых задержек с регулируемыми весами.
Память · записей A = 17, B = 19. Задержки указаны в отсчётах.
Выход L
└─ кадр −1 ← Z5 · сумма
   ├─ отвод p[75] · 0 ← B8 · p[66]
   │  └─ отвод p[57] · 1 ← B1 · p[0]
   │     └─ кадр −1 ← Z4 · сумма
   │        ├─ отвод p[187] · 117 ← B5 · p[44]
   │        │  └─ отвод p[33] · 1 ← см. B2
   │        └─ отвод p[188] · 118 ← см. B5
   ├─ отвод p[65] · 0 ← B6 · p[52]
   │  └─ отвод p[41] · 2 ← B18 · p[177] · сумма
   │     ├─ отвод p[159] · 117 ← B3 · p[28]
   │     │  └─ отвод p[17] · 18297 ← B2 · p[20] · сумма
   │     │     ├─ отвод p[5] · 1 ← см. B1
   │     │     ├─ кадр −1 ← см. Z3
   │     │     ├─ кадр −1 ← см. Z2
   │     │     └─ отвод p[8] · 1 ← ↩ B2
   │     └─ отвод p[160] · 118 ← см. B3
   ├─ отвод p[77] · 0 ← A6 · p[50]
   │  └─ отвод p[39] · 2 ← A16 · p[184] · сумма
   │     ├─ отвод p[166] · 117 ← A3 · p[26]
   │     │  └─ отвод p[15] · 2473 ← A1 · p[12] · сумма
   │     │     ├─ кадр −1 ← см. Z1
   │     │     ├─ кадр −1 ← см. Z0
   │     │     └─ отвод p[3] · 1 ← ↩ A1
   │     └─ отвод p[168] · 118 ← см. A3
   └─ отвод p[73] · 0 ← A5 · p[42]
      └─ отвод p[31] · 2 ← A15 · p[170] · сумма
         ├─ отвод p[148] · 117 ← A2 · p[18]
         │  └─ отвод p[10] · 1 ← см. A1
         └─ отвод p[151] · 118 ← см. A2
Выход R
└─ кадр −1 ← Z6 · сумма
   ├─ отвод p[69] · 0 ← A7 · p[58]
   │  └─ отвод p[47] · 2 ← A17 · p[201] · сумма
   │     ├─ отвод p[180] · 117 ← A4 · p[34]
   │     │  └─ отвод p[23] · 15577 ← см. A1
   │     └─ отвод p[182] · 118 ← см. A4
   ├─ отвод p[55] · 0 ← см. A5
   ├─ отвод p[86] · 0 ← см. B8
   └─ отвод p[83] · 0 ← B7 · p[60]
      └─ отвод p[49] · 2 ← B19 · p[191] · сумма
         ├─ отвод p[173] · 117 ← B4 · p[36]
         │  └─ отвод p[25] · 1977 ← см. B2
         └─ отвод p[174] · 118 ← см. B4
Ветвь Z3
└─ отвод p[207] · 1 ← см. B19
Ветвь Z2
├─ отвод p[200] · 1 ← см. B18
└─ отвод p[203] · 0 ← B17 · p[163]
   └─ отвод p[150] · 0 ← B10 · p[114]
      └─ вход R
Ветвь Z1
└─ отвод p[205] · 0 ← см. A17
Ветвь Z0
├─ отвод p[198] · 0 ← см. A16
├─ отвод p[194] · 0 ← см. A15
└─ отвод p[196] · 0 ← A14 · p[156]
   └─ отвод p[138] · 0 ← A9 · p[103]
      └─ вход L
)DSP"};

// CHORUS · код и время от первого обновления до начала звука, в тактах.
static constexpr EchoSpec chorus{13,3036287,3033083,3033037};
static constexpr Model movement=[]{
    Model m{};
    m.id="480-198";
    m.echo=&chorus;
    return m;
}();

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(26,0,99,0,"DIF DIFFUSION"), Graph, Network480, {
        {102, DiffuserGain, {}, 112},
        {111, DiffuserGain, {}, -224},
        {113, DiffuserGain, {}, 112},
        {118, DiffuserGain, {}, 96},
        {119, DiffuserGain, {}, -224},
        {124, DiffuserGain, {}, -192},
        {126, DiffuserGain, {}, 96},
        {131, DiffuserGain, {}, 80},
        {132, DiffuserGain, {}, -192},
        {137, DiffuserGain, {}, -160},
        {139, DiffuserGain, {}, 80},
        {149, DiffuserGain, {}, -160},
    }},
    {dial(28,0,1,0,"DOF DIFFUSOR OFF 0=OFF"), Graph, Normal, {
        {138, Discrete, {{0,19},{1,20}}},
        {150, Discrete, {{0,19},{1,20}}},
    }},
    {dial(27,0,63,51,"ROL ROLLOFF HZ"), Graph, EchoControl480, {}},
    {dial(29,0,13,13,"CHO CHORUS"), Graph, EchoChorus480, {}},
    {dial(0,0,15700,0,"DLY MASTER DLY MS"), Graph, EchoControl480, {}},
    {dial(7,0,255,255,"MIX WET/DRY MIX"), Graph, EchoControl480, {}},
    {dial(8,0,26,23,"[ ECHO LEVEL 1 L>L"), Graph, EchoControl480, {}},
    {dial(9,0,26,19,"VOIC ECHO LEVEL 2 R>R"), Graph, EchoControl480, {}},
    {dial(10,0,26,20,"E ECHO LEVEL 3 L>L"), Graph, EchoControl480, {}},
    {dial(11,0,26,20,"LEV ECHO LEVEL 4 R>R"), Graph, EchoControl480, {}},
    {dial(12,0,26,19,"ELS ECHO LEVEL 5 L>L"), Graph, EchoControl480, {}},
    {dial(13,0,26,23,"] ECHO LEVEL 6 R>R"), Graph, EchoControl480, {}},
    {dial(1,0,15700,0,"[ ECHO DELAY 1 MS"), Graph, EchoControl480, {}},
    {dial(2,0,15700,4574,"VOIC ECHO DELAY 2 MS"), Graph, EchoControl480, {}},
    {dial(3,0,15700,618,"E ECHO DELAY 3 MS"), Graph, EchoControl480, {}},
    {dial(4,0,15700,494,"DEL ECHO DELAY 4 MS"), Graph, EchoControl480, {}},
    {dial(5,0,15700,3894,"AYS ECHO DELAY 5 MS"), Graph, EchoControl480, {}},
    {dial(6,0,15700,0,"] ECHO DELAY 6 MS"), Graph, EchoControl480, {}},
    {dial(20,0,198,107,"[ FEEDBACK 1 L>L"), Graph, EchoControl480, {}},
    {dial(21,0,198,77,"FEED FEEDBACK 2 R>R"), Graph, EchoControl480, {}},
    {dial(22,0,198,126,"BACK FEEDBACK 3 R>L"), Graph, EchoControl480, {}},
    {dial(23,0,198,126,"FEEDBACK 4 L>R"), Graph, EchoControl480, {}},
    {dial(24,0,198,121,"FEEDBACK 5 L>L"), Graph, EchoControl480, {}},
    {dial(25,0,198,107,"] FEEDBACK 6 R>R"), Graph, EchoControl480, {}},
    {dial(14,0,112,57,"[ V VOICE1 L PAN"), Graph, EchoControl480, {}},
    {dial(15,0,112,0,"OICE VOICE2 L PAN"), Graph, EchoControl480, {}},
    {dial(16,0,112,0,"PAN VOICE3 L PAN"), Graph, EchoControl480, {}},
    {dial(17,0,112,112,"S VOICE4 R PAN"), Graph, EchoControl480, {}},
    {dial(18,0,112,112,"VOICE5 R PAN"), Graph, EchoControl480, {}},
    {dial(19,0,112,57,"] VOICE6 R PAN"), Graph, EchoControl480, {}},
};

static constexpr PanelSpec panel={"480-198",30,fields,nullptr,0,0,0,784};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-198","20.8 HARD ECHOES",480,48000,2,208,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_echo, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
