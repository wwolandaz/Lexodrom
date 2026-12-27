#include "taps300.hpp"
#include "concert_plate480.hpp"
#include "shape300.hpp"
#include "gains300.hpp"
#include "modulation.hpp"
#include "input300.hpp"
#include "ambience480.hpp"
#include "random_size480.hpp"
#include "random_decay480.hpp"
#include "mix480.hpp"
#include "controls480.hpp"
#include "span480.hpp"
#include "optimizer480.hpp"
#include "rt_hf_cut480.hpp"
#include "multitap_filter480.hpp"
#include "glide_control480.hpp"
#include "shape480.hpp"
#include "controls70.hpp"
#include "pan70.hpp"
#include "cascade70.hpp"
#include "size70.hpp"
#include "duration70.hpp"
#include "delay_filter70.hpp"
#include "echo480.hpp"
#include "diffusion300.hpp"
#include "delay480.hpp"
#include "filter70.hpp"
#include "panel.hpp"
#include "time70.hpp"
#include "room300.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace rg {
Panel::Panel(const Preset &p) : preset(p), spec(*p.panel) {
    if (spec.count > 64)
        throw std::length_error("panel");
    std::copy_n(spec.fields, spec.count, local);
    spec.fields = local;
    for (int i = 0; i < spec.count; ++i) {
        order[i] = i;
        const auto &field = spec.fields[i];
        softBase[i] = positions[i] = field.info.initial;
        if (field.role == Pickup224)
            tone[field.info.key - 2].latch = field.info.initial - 2;
        if (pan70::handles(field.role) && field.info.key % 10 == 0)
            panOrigin = field.info.initial;
        if (field.info.key == 20 && time70::handles(field.role))
            delayOrigin = field.info.initial;
        if (field.info.key == 30 && field.role == VoiceFeedback)
            feedbackOrigin = field.info.initial;
        if (field.role == DelayGain) {
            auto &edit = encoder.edits[field.info.key - 3];
            edit.current = edit.goal = field.info.initial - field.info.minimum;
            encoder.v3 = p.info.id[3] == '3';
        }
    }
    for (int i = 0; i < spec.voiceCount; ++i) {
        int start = positions[index(11 + spec.voices[i].voice)];
        voices[i].current = voices[i].goal = start;
    }
    std::copy_n(p.initial, p.info.edge_count, targets);
}
int Panel::index(int key) const {
    for (int i = 0; i < spec.count; ++i)
        if (spec.fields[i].info.key == key)
            return i;
    return -1;
}
int Panel::decayMid() const {
    const int mid = index(11);
    if (mid >= 0) {
        const char *name = spec.fields[mid].info.name;
        // On inverse envelopes DEFINITION limits the low-slope feedback.
        // The mid slope independently sets the six decay multipliers.
        if (std::strstr(name, "MD SLOPE ")) {
            const int low = index(10);
            if (low >= 0)
                return positions[low] - spec.fields[low].info.minimum;
        }
        if (std::strstr(name, "RT MID "))
            return positions[mid] - spec.fields[mid].info.minimum;
    }
    const int rev = index(4);
    if (rev >= 0 && std::strstr(spec.fields[rev].info.name, "REV TIME "))
        return std::clamp(positions[rev] - 496, 0, 32);
    return 0;
}
int Panel::evaluate(const Curve &c, int x) const {
    switch (c.kind) {
    case TrebleHistory300:
        return gains300::treble(x).history;
    case TrebleInput300:
        return gains300::treble(x).input;
    case PreEchoDelay480:
        return echo480ctl::preDelay(c.factor, x);
    case PreEchoLevel480:
        return echo480ctl::preLevel(x);
    case ShapeMiddle300:
        return shape300::middle(x);
    case ShapeDirect300:
        return shape300::direct(x);
    case ShapeFront300:
        return shape300::front(x);
    case ShapeRear300:
        return shape300::rear(x);
    case ShapeLate300:
        return shape300::late(x);
    case ShapeRise300:
        return shape300::pairRise(x);
    case ShapeStep300:
        return shape300::pairStep(x);
    case ShapeFall300:
        return shape300::pairFall(x);
    case Shelf300:
        return shape300::shelf(x);
    case AmbienceDry300:
        return taps300::dry(x);
    case HallShort300:
        return taps300::shortTap(x, c.factor);
    case HallLong300:
        return taps300::longTap(x, c.factor);
    case HallLevel300:
        return taps300::level(x);
    case HallReturn300:
        return taps300::feedback(x);
    case AmbienceRT:
        return c.factor * gains300::ambienceRT(x);
    case HallXoverGain300:
        return gains300::hallCrossover(x).gain;
    case HallXoverReturn300:
        return gains300::hallCrossover(x).feedback;
    case PanRise300:
        return std::min(255, Osc300::gain(x, true) / 128);
    case PanFall300:
        return std::min(255, Osc300::gain(x, false) / 128);
    case PlateLevel300:
        return std::min(127, Osc300::amplitude(x) / 2);
    case PairDelay300:
        return taps300::pairDelay(x, c.factor);
    case PairShort300:
        return taps300::pairShort(x, c.factor);
    case PairAllpass300:
        return gains300::pairAllpass(x, c.factor);
    case PairFeedback300:
        return gains300::pairFeedback(x);
    case PairXoverAdd300:
        return gains300::pairCrossover(x).add;
    case PairXoverGain300:
        return gains300::pairCrossover(x).gain;
    case PairXoverReturn300:
        return gains300::pairCrossover(x).feedback;
    default:
        break;
    }
    if (c.kind >= CutByte300 && c.kind <= WetGain300) {
        using namespace gains300;
        if (c.kind == CutByte300)
            return highCut(x).byte;
        if (c.kind == CutUnity300)
            return highCut(x).unity;
        if (c.kind == CutReturn300)
            return highCutReturn(x);
        const auto g = gains300::mix(x);
        switch (c.kind) {
        case WetByte300:
            return Split(g.wet).byte;
        case WetUnity300:
            return Split(g.wet).unity;
        case DryGain300:
            return g.dry;
        case DryByte300:
            return Split(g.dry).byte;
        case DryUnity300:
            return Split(g.dry).unity;
        case WetGain300:
            return g.wet;
        default:
            break;
        }
    }
    // PCM70 predelay uses two ring reads, each shifted by 68 samples
    // per detent over the whole panel range, including codes above 511.
    if (c.kind == Predelay70) {
        const auto base = *c.knots.begin();
        return base.y - 68 * (x - base.x);
    }
    static constexpr int rt[] = {1,   3,   5,   8,   11,  14,  17,  20,  23,  26,  30,  33,  35,
                                 40,  43,  47,  50,  53,  57,  61,  64,  68,  72,  76,  80,  84,
                                 88,  92,  96,  100, 104, 109, 112, 117, 121, 125, 129, 133, 138,
                                 142, 147, 151, 155, 159, 164, 168, 173, 177, 182, 186, 191, 195,
                                 200, 204, 209, 213, 218, 223, 227, 232, 237, 241, 246, 251};
    // The division truncates towards zero, including below the center detent.
    if (c.kind == DiffuseHalf)
        return -Diffusion300::gain(x) / 256;
    if (c.kind == DiffuseFull)
        return Diffusion300::gain(x) / 128;
    if (c.kind == ReverbTime)
        return (preset.initial[c.edge] < 0 ? -1 : 1) * rt[std::clamp(x, 0, 63)];
    if (c.kind == DiffuserGain)
        return Diffuser480::gain(c.factor, x);
    if (c.kind == FullGain || c.kind == HalfGain)
        return c.factor * std::min(16, x) * (c.kind == FullGain ? 8 : 4);
    if (c.kind == Duration)
        return duration70::address(c.factor, x);
    auto b = c.knots.begin(), e = c.knots.end();
    if (c.kind != Tap) {
        if (x <= b->x)
            return b->y;
        if (x >= (e - 1)->x)
            return (e - 1)->y;
    }
    auto high = std::lower_bound(b + 1, e - 1, x, [](Knot k, int t) { return k.x < t; });
    auto low = high - 1;
    if (c.kind == Discrete)
        return (x - low->x <= high->x - x ? low : high)->y;
    double f = double(x - low->x) / (high->x - low->x);
    int v = int(std::round(low->y + f * (high->y - low->y)));
    return c.kind == Tap ? std::clamp(v, 0, 65535) : v;
}
void Panel::init(Modulators &m) {
    tune(m);
    if (!m.spec.spin || !m.spec.spin->multitap)
        return;
    // The factory graph already contains the launch phase and addresses.
    // Advance only a scratch controller to reconstruct its source cursors.
    auto preroll = m.spin;
    int scratch[171]{};
    multitap480::start(preroll, m.rotation, scratch);
    for (int l = 0; l < 2; ++l) {
        auto &c = m.spin.channel[l];
        const auto &launch = preroll.channel[l];
        c.turn = launch.turn;
        c.clusterSeed = launch.clusterSeed;
    }
}
void Panel::tune(Modulators &m) {
    if (m.pcm.spec && m.pcm.spec->gate && !m.stop.enabled) {
        m.stop = {true, this};
    }
    if (m.spec.spin && m.spec.spin->multitap) {
        for (auto &lane : m.spin.channel) {
            lane.predelay = positions[index(0)];
            lane.length = positions[index(3)];
        }
    }
    double rate = 1, depth = 1;
    if (preset.info.model == 70 && m.spec.chorusCount) {
        int k = index(4);
        if (k >= 0 && positions[k] == spec.fields[k].info.initial) {
            m.chorusVoices = m.spec.chorusCount;
            m.triangle = positions[k] > 512;
        }
    }
    int mid = 41, dco = 0, size = 30;
    for (int i = 0; i < spec.count; ++i) {
        auto &f = spec.fields[i];
        int x = positions[i];
        double ratio =
            double(1 + x - f.info.minimum) / std::max(1, 1 + f.info.initial - f.info.minimum);
        switch (f.role) {
        case Balance:
            balance[f.info.key - 52] = x / 127.;
            break;
        case InputLevel:
            level[f.info.key - 58] = x / 25.;
            break;
        case EnvelopeSwitch:
            m.pcm.optimize = x != f.info.minimum;
            break;
        case Flange:
            m.flange(f.info.key == 24, f.info.initial, x,
                     index(0) >= 0 && spec.fields[index(0)].role == Flange);
            break;
        case Rate:
            if (!m.spec.osc300 || f.info.key != 60)
                rate *= ratio;
            break;
        case Depth:
            if (preset.info.model == 70 && m.spec.chorusCount && f.info.key == 3)
                m.chorusCode = motion70::delayOverride(x, f.info.initial);
            else
                depth *= ratio;
            break;
        case GateTime:
            m.pcm.gate.position = x;
            break;
        case HallSize480:
        case RoomSize480:
        case RoomSize:
            size = x;
            break;
        case Optimizer:
            dco = x;
            break;
        case DecayTime:
            mid = x;
            break;
        case Wet:
            wet = std::clamp(double(x - f.info.minimum) / std::max(1, f.info.initial - f.info.minimum),
                             0., 1.);
            break;
        case Trim:
            trim = std::pow(10., (x - f.info.initial) / 20.);
            break;
        default:
            break;
        }
    }
    if (m.spec.detectorCount && (m.decay.rt != mid || m.decay.depth != dco || m.decay.size != size)) {
        if (m.decay.rt < 0 && preset.clock && preset.clock->secondPoll)
            m.secondDecay.startSecond(*preset.clock);
        m.decay.configure(mid, dco, size);
        if (m.secondDecay.secondary)
            m.secondDecay.configure(mid, dco, size);
    }
    m.tune(rate, depth);
}
Decay300 Panel::studioDecay(int key) const {
    const int offset = key >= 24 ? 24 : 0;
    const bool plate = key == 2;
    return {plate, !plate && positions[index(offset + 9)] && positions[index(offset)] == 6,
            positions[index(plate ? 4 : offset + 2)]};
}
void Panel::pair300(int *p, int base) const {
    const int k = index(base);
    const auto &room = *spec.fields[k].room;
    auto dial = [&](int key) { return positions[index(base + key)]; };
    const bool linked = dial(9);
    room.geometry(p, dial(0), dial(7), dial(4), linked, spreadSize[base / 24]);
    room.decay(p, dial(0), dial(5), dial(2), linked);
}
void Panel::plate300(int *p) const {
    auto dial = [&](int key) { return positions[index(key)]; };
    Room300::plate(p, dial(0), dial(10), dial(8), dial(9));
    Room300::plateDecay(p, dial(0), dial(2), dial(4), dial(9));
}
void Panel::geometry300(int *p, bool hall) const {
    auto dial = [&](int id) { return positions[index(id)]; };
    if (hall) {
        Room300::hall(p, dial(0), dial(10), dial(8), dial(9));
        Room300::decay(p, dial(0), dial(2), dial(4), dial(9));
    } else
        Room300::ambience(p, dial(0), dial(8), resized300);
}

// Called only on a freshly constructed engine. Retain startup phases and the
// factory tap state. No live controller requests, ramps or hidden preroll.
bool Panel::recallSize300(int key, int value, Dsp &d, Modulators &m) {
    if (preset.info.model != 300 || (key != 0 && key != 24))
        return false;
    const int i = index(key);
    if (i < 0)
        return false;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (std::strcmp(f.name, "SIZ SIZE") || !f.mapped || value < f.minimum || value > f.maximum)
        return false;
    if (positions[i] == value)
        return true;
    softBase[i] = positions[i] = value;
    if (field.role == PairSize) {
        pair300(targets, key);
    } else if (field.role == Geometry300) {
        if (m.spec.spin300) {
            const bool hall = m.spec.spin300->hall;
            geometry300(targets, hall);
            m.spin300.resize(hall, value);
        } else
            plate300(targets);
    } else if (field.role == Normal && field.curves.size()) {
        for (const auto &curve : field.curves)
            targets[curve.edge] = evaluate(curve, value);
    } else
        return false;
    std::copy_n(targets, preset.info.edge_count, d.p);
    return true;
}

int Panel::set(int key, int x, Dsp &d, Modulators &m) {
    const auto &options = preset.options;
    if (!options.softCount)
        return applyPosition(key, x, d, m);
    const int i = index(key);
    if (i < 0)
        return RD_INVALID;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (x != f.initial && (x < f.minimum || x > f.maximum))
        return RD_INVALID;
    if (!f.mapped)
        return RD_UNMAPPED;
    if (softBase[i] == x)
        return RD_OK;
    softBase[i] = x;
    // SOFT offsets are applied to the base position. A clipped offset
    // must not overwrite the stored control or accumulate on repeated edits.
    const int knob = index(2);
    const auto &control = spec.fields[knob].info;
    const int position = softBase[knob] - control.minimum;
    const int factory = control.initial - control.minimum;
    for (size_t n = 0; n < options.softCount; ++n) {
        const auto route = options.soft[n];
        if (i != knob && route.key != key)
            continue;
        const int j = index(route.key);
        const auto &child = spec.fields[j].info;
        // The child range already includes the factory offset. Round each
        // absolute offset before subtracting, preserving half-step ties.
        auto offset = [&](int x) {
            const int q = x * route.slope + 128;
            return q >= 0 ? q / 256 : -((-q + 255) / 256);
        };
        const int target = softBase[j] + offset(position) - offset(factory);
        const int goal = std::clamp(target, child.minimum, child.maximum);
        const int rc = applyPosition(route.key, goal, d, m);
        if (rc != RD_OK || i != knob)
            return rc;
    }
    if (i == knob) {
        positions[i] = x;
        return RD_OK;
    }
    return applyPosition(key, x, d, m);
}

int Panel::applyPosition(int key, int x, Dsp &d, Modulators &m) {
    const int i = index(key);
    if (i < 0)
        return RD_INVALID;
    const auto &field = spec.fields[i];
    auto &f = field.info;
    if (x != f.initial && (x < f.minimum || x > f.maximum))
        return RD_INVALID;
    if (x == positions[i])
        return RD_OK;
    if (!f.mapped)
        return RD_UNMAPPED;
    const int previous = positions[i];
    positions[i] = x;
    const Change change{i, key, x, previous, d, m};
    switch (preset.info.model) {
    case 224:
        if (auto result = edit224(change))
            return *result;
        break;
    case 70:
        if (auto result = edit70(change))
            return *result;
        break;
    case 300:
        if (auto result = edit300(change))
            return *result;
        break;
    case 480:
        if (auto result = edit480(change))
            return *result;
        break;
    }
    if (auto result = prepareGraph(change))
        return *result;
    Plan plan;
    // Recompose overlapping controls in edit order. Restoring a control
    // exposes the previous edit on the same edge, without clearing history.
    std::rotate(std::find(order, order + spec.count, i), order + spec.count - 1, order + spec.count);
    std::copy_n(preset.initial, preset.info.edge_count, plan.desired);
    for (int j = 0; j < spec.count; ++j) {
        const int k = order[j];
        if (compose70(change, plan, k) || compose480(plan, k) || composeFilters(change, plan, k))
            continue;
        composeCurves(change, plan, k);
    }
    if (preset.info.model == 300)
        finish300(change, plan);
    if (preset.info.model == 480)
        finish480(change, plan);
    finishGeometry(change, plan);
    commit(change, plan);
    return RD_OK;
}
void Panel::advance(int *p) {
    if (holdRamp.elapsed)
        holdRamp.advance(p);
    if (diffuser.count)
        diffuser.tick(p);
    if (encoder.active)
        encoder.tick(p);
    if (waiting)
        for (auto &tap : band)
            if (tap.wait && !--tap.wait) {
                p[tap.edge] = tap.value;
                --waiting;
            }
    for (int i = 0; i < spec.voiceCount; ++i)
        voices[i].advance(spec.voices[i], p, spec.period);
    for (int j = ramps - 1; j >= 0; --j) {
        int i = active[j];
        if (slew[i].advance(p[i])) {
            gliding[i] = false;
            active[j] = active[--ramps];
        }
    }
}
void Panel::input(int &l, int &r) const {
    if (!balance[0] && balance[1] == 1 && level[0] == 1 && level[1] == 1)
        return;
    auto channel = [&](int i) {
        return int(std::round(level[i] * ((1 - balance[i]) * l + balance[i] * r)));
    };
    int a = channel(0), b = channel(1);
    l = a;
    r = b;
}
int Panel::mix(int dry, int effect) const {
    if (wet == 1 && trim == 1)
        return effect;
    return int(std::clamp(std::round(dry * (1 - wet) + effect * wet * trim), -32768., 32767.));
}
} // namespace rg

namespace rg {
// Cold load only. The live encoder still advances through intermediate detents.
bool Panel::recallDelay70(int key, int value, Dsp &d) {
    int i = index(key);
    if (i < 0 || spec.fields[i].role != DelayGain || key < 3 || key > 5)
        return false;
    const auto &f = spec.fields[i].info;
    if (!f.mapped || value < f.minimum || value > f.maximum)
        return false;
    if (value == f.initial)
        return true;
    auto &travel = encoder.edits[key - 3];
    travel = {};
    travel.current = travel.goal = value - f.minimum;
    softBase[i] = positions[i] = value;
    Delay70::set(targets, key, travel.current);
    std::copy_n(targets, preset.info.edge_count, d.p);
    return true;
}
} // namespace rg

namespace rg {
bool Panel::recallMaster(int key, int value) {
    int i = index(key);
    if (i < 0)
        return false;
    auto &f = spec.fields[i].info;
    if (newer70::action(preset, f) != newer70::Master)
        return false;
    if (value != f.initial && (value < f.minimum || value > f.maximum))
        return false;
    // This applies to graph and controller routes alike. A live master
    // changes the voices through set(), while recall keeps their saved gains.
    // The saved master is a cursor. The saved child positions already
    // include the move and must not be offset a second time.
    if (pan70::handles(spec.fields[i].role))
        panOrigin = value;
    if (key == 20 && time70::handles(spec.fields[i].role))
        delayOrigin = value;
    if (key == 30 && spec.fields[i].role == VoiceFeedback)
        feedbackOrigin = value;
    softBase[i] = positions[i] = value;
    return true;
}
} // namespace rg
