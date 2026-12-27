#pragma once
#include <optional>
#include "tone224.hpp"
#include "hold480.hpp"
#include "laws.hpp"
#include "pair300.hpp"
#include <initializer_list>
#include "voice.hpp"
#include "slew.hpp"
#include "diffusion480.hpp"
#include "delay70.hpp"
namespace rg {
enum Role {
    Normal,
    Bass,
    HallDepth,
    Optimizer,
    DecayTime,
    Rate,
    Depth,
    Wet,
    Trim,
    EnvelopeSwitch,
    Flange,
    Balance,
    InputLevel,
    VoiceLevel,
    RoomSize,
    BandDelay,
    GateTime,
    DelayGain,
    RoomRT,
    RoomFilter,
    FourDelay,
    BandControl,
    FlangeDelay,
    SplitPan,
    Diffusion,
    StudioRT,
    MidFader,
    MixerFader,
    Network480,
    Geometry300,
    HallSize70,
    ChamberSize70,
    PlateSize70,
    HallShape480,
    RoomShape480,
    RandomShape480,
    PlateAttack480,
    Predelay480,
    AmbienceSize480,
    AmbienceRolloff480,
    RandomSize480,
    RandomSpread480,
    ReverbSpread480,
    ReverbMix480,
    ReverbCutoff480,
    ReverbCrossover480,
    ReverbBass480,
    RandomMode480,
    RandomRT480,
    RandomBass480,
    RandomLoopCut480,
    RandomXover480,
    RandomCutoff480,
    RandomMix480,
    RandomShelf480,
    RandomLevel480,
    ConcertMix480,
    ConcertPlateBass480,
    ConcertPlateRT480,
    ConcertPlateCut480,
    ConcertPlateCross480,
    ConcertPlateLoop480,
    ConcertDefinition480,
    ConcertDepth480,
    PlateMix480,
    PlateMode480,
    ConcertChorus480,
    PairSize,
    PairRoomControl,
    PairBass,
    DualInput,
    CascadeInput,
    VoiceFeedback,
    VoiceDiffusion,
    VoiceBeat,
    VoiceTime,
    DelayBeat,
    DelayTime,
    ModBeat,
    ModTime,
    CascadeBeat,
    HighCut70,
    SoftKnob70,
    ModPan70,
    RtHfCut480,
    MultiFilter480,
    GlideControl480,
    Pickup224,
    HallSize480,
    RoomSize480,
    ConcertSize480,
    PlateSize480,
    SixPan70,
    DelayPan70,
    CascadePan70,
    ReflectLevel70,
    ReflectTime70,
    PlateRandomness300,
    EchoControl480,
    EchoChorus480,
    AmbienceLevel480,
    AmbienceMix480,
    AmbiencePredelay480,
    AmbienceDryDelay480,
    AmbienceDiffusion480,
    CascadePitch70,
    CascadeResonance70,
    CascadeFeedback70,
    PairRandomness300,
    PlateDecay300,
    DelayCut70
};
enum Law {
    Linear,
    Discrete,
    ReverbTime,
    Feedback,
    Tap,
    BandTap,
    HalfGain,
    FullGain,
    Duration,
    DiffuseHalf,
    DiffuseFull,
    StudioMid,
    StudioBass,
    DiffuserGain,
    Predelay70,
    CutByte300,
    CutUnity300,
    CutReturn300,
    WetByte300,
    WetUnity300,
    DryGain300,
    DryByte300,
    DryUnity300,
    WetGain300,
    ShapeMiddle300,
    ShapeDirect300,
    ShapeFront300,
    ShapeRear300,
    ShapeLate300,
    ShapeRise300,
    ShapeStep300,
    ShapeFall300,
    Shelf300,
    PairFeedback300,
    PairXoverAdd300,
    PairXoverGain300,
    PairXoverReturn300,
    AmbienceRT,
    HallXoverGain300,
    HallXoverReturn300,
    PreEchoDelay480,
    PreEchoLevel480,
    TrebleHistory300,
    TrebleInput300,
    AmbienceDry300,
    HallShort300,
    HallLong300,
    HallLevel300,
    HallReturn300,
    PairAllpass300,
    PanRise300,
    PanFall300,
    PlateLevel300,
    PairDelay300,
    PairShort300
};
struct Knot {
    int x, y;
};
struct Segment {
    int start, slope;
    int64_t intercept;
};
struct Curve {
    int edge;
    Law kind;
    std::initializer_list<Knot> knots;
    int factor = 1;
    const uint8_t *scale = nullptr;
    std::initializer_list<Segment> segments = {};
};
// Routing is part of a preset. Both routes are supported by the public panel.
enum Route { Controller, Graph };
constexpr rd_control dial(int key, int lo, int hi, int start, const char *label) {
    return {key, lo, hi, start, label, 1};
}
struct PreTap480 {
    int edge, origin, overflow;
};
struct Field {
    rd_control info;
    Route route;
    Role role;
    std::initializer_list<Curve> curves;
    std::initializer_list<PreTap480> preTaps = {};
    const PairRoom300 *room = nullptr;
    int mixerEdge = 0;
    const tone224::Route *tone = nullptr;
};
constexpr Field slider224(int key, int initial, const char *name, const tone224::Route &route) {
    Field f{dial(key, 0, 255, initial, name), Graph, Pickup224, {}};
    f.tone = &route;
    return f;
}
struct PanelSpec {
    const char *id;
    int count;
    const Field *fields;
    const VoiceRoute *voices = nullptr;
    int voiceCount = 0, onset = 0, period = 0;
    int diffusionLatency = 0;
};

class Panel {
    const Preset &preset;
    tone224::Slider tone[3]{};
    int panOrigin = 512, delayOrigin = 512, feedbackOrigin = 512;
    int positions[64]{}, order[64]{};
    int softBase[64]{};
    int spreadSize[2]{-1, -1}; // split reverb spacing latched at the last spread edit
    // An edit can be consumed immediately or fall through to graph recomposition.
    struct Change {
        int i, key, x, previous;
        Dsp &d;
        Modulators &m;
    };
    std::optional<int> edit224(const Change &);
    std::optional<int> edit70(const Change &);
    std::optional<int> edit300(const Change &);
    std::optional<int> edit480(const Change &);
    struct Plan {
        int desired[paramCount];
        bool slow[paramCount]{}, timed[paramCount]{};
    };
    std::optional<int> hold480(const Change &change);
    std::optional<int> spread300(const Change &change);
    std::optional<int> masters70(const Change &change);
    std::optional<int> randomness300(const Change &change);
    std::optional<int> pickup224(const Change &change);
    std::optional<int> echoAndChorus480(const Change &change);
    std::optional<int> reflections70(const Change &change);
    std::optional<int> delays480(const Change &change);
    std::optional<int> motion70(const Change &change);
    std::optional<int> predelay224(const Change &change);
    std::optional<int> spin300(const Change &change);
    std::optional<int> rotation480(const Change &change);
    std::optional<int> editDiffusion(const Change &change);
    std::optional<int> group(const Change &change);
    std::optional<int> routing300(const Change &change);
    std::optional<int> voices480(const Change &change);
    std::optional<int> voices70(const Change &change);
    std::optional<int> levels224(const Change &change);
    std::optional<int> depth70(const Change &change);
    std::optional<int> prepareGraph(const Change &change);
    bool compose70(const Change &change, Plan &plan, int k);
    bool compose480(Plan &plan, int k);
    int recallCode(int key) const;
    void factory224(int *p) const;
    void factory300(int *p) const;
    void factory480(Plan &plan);
    void factory70(int *p) const;
    bool composeFilters(const Change &change, Plan &plan, int k);
    bool composeCurves(const Change &change, Plan &plan, int k);
    void finish300(const Change &change, Plan &plan);
    void finish480(const Change &change, Plan &plan);
    void finishGeometry(const Change &change, Plan &plan);
    void commit(const Change &change, Plan &plan);
    int applyPosition(int key, int value, Dsp &d, Modulators &m);
    int targets[paramCount]{}, active[paramCount]{}, ramps = 0;
    struct DeferredTap {
        int edge, value, wait;
    };
    DeferredTap band[6]{};
    int waiting = 0;
    bool resized300 = false;
    bool randomHold = false;
    random480::HoldRamp holdRamp;
    bool plateTimeIndependent = false, plateEarlyIndependent = false;
    Diffuser480 diffuser;
    Encoder70 encoder;
    VoiceRamp voices[8]{};
    Slew slew[paramCount]{};
    bool gliding[paramCount]{};
    double wet = 1, trim = 1, balance[2]{0, 1}, level[2]{1, 1};
    int evaluate(const Curve &c, int x) const;
    void plate300(int *p) const;
    void geometry300(int *p, bool hall) const;
    void pair300(int *p, int base) const;
    void tune(Modulators &m);

  public:
    Field local[64]{};
    PanelSpec spec;
    explicit Panel(const Preset &preset);
    void factoryValues(int *values);
    int index(int key) const;
    int get(int i) const { return preset.options.softCount ? softBase[i] : positions[i]; }
    int decayMid() const;
    void stopped(Modulators &m, int *p) const;
    bool recallMaster(int key, int value);
    void init(Modulators &m);
    Decay300 studioDecay(int key) const;
    bool recallDelay70(int key, int value, Dsp &d);
    bool recallSize300(int key, int value, Dsp &d, Modulators &m);
    int set(int key, int x, Dsp &d, Modulators &m);
    void advance(int *p);
    void input(int &left, int &right) const;
    int mix(int dry, int effect) const;
};
} // namespace rg
