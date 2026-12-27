#include "modulation.hpp"
#include "panel.hpp"
#include "controls70.hpp"
#include "delay_filter70.hpp"
#include "pan70.hpp"
#include "cascade70.hpp"
#include "time70.hpp"
#include "optimizer480.hpp"
#include "shape480.hpp"
#include "rt_hf_cut480.hpp"
#include "concert_plate480.hpp"
#include "random_size480.hpp"
#include "random_decay480.hpp"
#include "ambience480.hpp"
#include "delay480.hpp"
#include "echo480.hpp"
#include "size70.hpp"
#include "input300.hpp"
#include "decay224.hpp"
#include "multitap480.hpp"
#include <cassert>

namespace rg {
// Recall installs final gains directly, before the first sample. Live fader moves
// have their own scanner, slew and delay timing and must not be queued here.
void Panel::factoryValues(int *values) {
    Plan plan{};
    auto *p = plan.desired;
    const auto count = preset.info.edge_count;
    std::copy_n(values, count, p);
    for (int j = 0; j < spec.count; ++j) {
        auto &f = spec.fields[j];
        const auto x = positions[j];
        if (f.role == Pickup224)
            for (auto t : f.tone->terms)
                p[t.edge] = t.sign * tone224::gain(t.shape, f.tone->recall);
        for (auto &c : f.curves) {
            if (c.kind == StudioMid || c.kind == StudioBass || c.kind == ReverbTime ||
                c.kind == BandTap || (c.kind <= Tap && c.knots.size() < 2))
                continue;
            p[c.edge] = evaluate(c, x);
        }
    }
    switch (preset.info.model) {
    case 224:
        factory224(p);
        break;
    case 300:
        factory300(p);
        break;
    case 480:
        factory480(plan);
        break;
    case 70:
        factory70(p);
        break;
    }
    std::copy_n(p, count, values);
}
int Panel::recallCode(int key) const {
    const int i = index(key);
    assert(i >= 0);
    return positions[i];
}

void Panel::factory224(int *p) const {
    const auto count = preset.info.edge_count;

    if (const auto *v = preset.vintage) {
        // The published read pair starts entirely on the first tap. The
        // oscillator's private phase only affects the first scanner update.
        for (int i = 0; i < v->heads; ++i) {
            const auto *tap = v->motion + 4 * i;
            p[tap[1].parameter] = 32;
            p[tap[3].parameter] = 0;
        }
        if (v->route.law == MidRoute::Level)
            std::fill_n(p, count, 32);
        else if (v->count >= 13) {
            const int channels = v->count - 12;
            for (int i = 0; i < channels; ++i)
                p[v->gain[i].parameter] = decay224::difference(v->bass, v->mid);
            const bool direct = v->route.law == MidRoute::Direct;
            for (int i = 0; i < channels * (direct ? 1 : 3); ++i) {
                const auto &out = v->route.output[i];
                const int step = decay224::step(v->mid);
                p[out.parameter] = out.sign * (direct ? step : decay224::level(i, step));
            }
            for (int i = 0; i < 4; ++i) {
                const int limit = v->diffusionLimit[i];
                const int gain =
                    channels == 1 && i >= 2 ? limit : decay224::diffusion(v->bass, v->mid, limit);
                const auto *e = v->gain + channels + 3 * i;
                p[e[0].parameter] = gain;
                p[e[1].parameter] = 32 - gain * gain / 32;
                p[e[2].parameter] = -gain;
            }
        }
    }
    if (const auto *group = preset.movement->group)
        for (int j = 0; j < preset.movement->pairCount; ++j) {
            auto &head = group->heads[j];
            p[head.edge + 1] = head.sum;
            // The address of each head comes from the delay layout.
            p[head.edge + 3] = 0;
        }
}

void Panel::factory300(int *p) const {
    const auto dial = [&](int key) { return recallCode(key); };

    for (int j = 0; j < spec.count; ++j) {
        const auto &f = spec.fields[j];
        const int k = f.info.key;
        if (f.role == DualInput) {
            const int lane = k & 1;
            Osc300::pan(52 + lane, dial(52 + lane), p, dial(58 + lane), f.mixerEdge);
        } else if (f.role == CascadeInput)
            cascadeInput300(p, f.mixerEdge, dial(52), dial(58));
        else if (f.role == SplitPan && k < 52)
            Osc300::pan(k, dial(k), p);
        else if (f.role == SplitPan && (k == 52 || k == 53))
            Osc300::pan(k, dial(k), p, dial(k + 6));
    }
    const auto spin = preset.movement->spin300;
    if (spin) {
        geometry300(p, spin->hall);
        const int level = std::min(255, Osc300::amplitude(dial(spin->hall ? 24 : 3)));
        if (spin->hall)
            p[328] = p[330] = level / 2;
        else
            p[245] = p[249] = level;
    } else if (index(0) >= 0 && spec.fields[index(0)].role == Geometry300)
        plate300(p);
    for (int base : {0, 24})
        if (index(base) >= 0 && spec.fields[index(base)].role == PairSize)
            pair300(p, base);
}

void Panel::factory480(Plan &plan) {
    auto *p = plan.desired;
    const auto dial = [&](int key) { return recallCode(key); };

    for (int j = 0; j < spec.count; ++j) {
        auto &f = spec.fields[j];
        const int x = positions[j], key = f.info.key;
        compose480(plan, j);
        if (shape480::controls(f.role))
            shape480::apply(p, f.role, x);
        if (f.role == Predelay480)
            shape480::predelay(p, f, x);
        if (f.role == RtHfCut480)
            rtHfCut480::apply(p, x);
        if (f.role == BandControl)
            Delay480::six(p, key, x);
        if (f.role == BandDelay)
            p[f.curves.begin()->edge] = 402 + 4 * x - (key % 3 == 1);
        if (f.role == EchoControl480)
            echo480ctl::apply(p, key, dial);
        if (f.role == FourDelay) {
            int taps[] = {dial(6), dial(7), dial(8), dial(9)};
            Delay480::four(p, key, x, taps, dial(20));
        }
    }
    const int size = index(0);
    if (size >= 0) {
        const Role role = spec.fields[size].role;
        if (size480::handles(role))
            size480::geometry(p, role, dial(0), dial(4));
        if (role == HallSize480 || role == RoomSize480) {
            const bool room = role == RoomSize480;
            if (room)
                p[124] = 16; // unity input, except for attenuated recall modes
            optimizer480::early(p, room, dial(23), dial(0), dial(5), dial(4));
            optimizer480::filters(p, room, dial(19), dial(20));
            optimizer480::feedback(dial(23), dial(0), dial(2), dial(3)).write(p, room);
            const int g = 8 * std::min(16, dial(2));
            for (int j = 0; j < preset.movement->detectorCount; ++j)
                p[preset.movement->detector[j]] = j % 2 ? -g : g / 2;
        } else if (role == ConcertSize480) {
            concertPlate480::concertFilters(p, dial(15), dial(16), dial(17));
            concertPlate480::concertDecay(p, dial(2), dial(3));
            concertPlate480::definition(p, dial(18));
            concertPlate480::depth(p, dial(21));
        } else if (role == PlateSize480) {
            const bool independent = dial(23) >= 10;
            size480::plateEarly(p, dial(0), dial(4), independent);
            concertPlate480::plateFilters(p, dial(19), dial(20), dial(21));
            concertPlate480::plateDecay(p, dial(0), independent, dial(2), dial(3));
            concertPlate480::plateMix(p, dial(1));
        } else if (role == RandomSize480) {
            const bool independent = dial(19) >= 10;
            random480::geometry(p, dial(0), dial(5), dial(4), independent);
            random480::decay(p, dial(0), independent, dial(2), dial(3));
            random480::cutoff(p, dial(16));
            random480::loopCut(p, dial(15));
            random480::crossover(p, dial(17));
        } else if (role == AmbienceSize480)
            ambience480::geometry(p, dial(0));
    }
    const auto &model = *preset.movement;
    if (model.concert)
        for (int l = 0; l < 2; ++l)
            ConcertHead{}.start(*model.concert, l, model.concert->chorus, 0, p);
    if (model.echo)
        EchoChorus{}.start(*model.echo, model.echo->code, 0, p);
    if (model.glide) {
        for (int l = 0; l < 2; ++l) {
            const int k = 7 + 4 * l;
            GlideHead{}.recall(dial(l), dial(k + 2), dial(k + 1), dial(k), l ? 42064 : 42104, l, p);
        }
    }
    if (model.spin || preset.options.inactiveSpin) {
        auto rotation = *(model.spin ? model.spin : preset.options.inactiveSpin);
        Spin480 spin{};
        spin.start(rotation);
        if (rotation.multitap) {
            for (auto &lane : spin.channel) {
                lane.predelay = dial(0);
                lane.length = dial(3);
            }
            multitap480::start(spin, rotation, p);
        } else if (rotation.clock)
            spin.recall(rotation, p);
        else if (rotation.ambienceClock)
            ambience480::preroll(spin, rotation, rotation.rate, p, rotation.size);
    }
}

void Panel::factory70(int *p) const {
    const auto dial = [&](int key) { return recallCode(key); };
    const auto step = [&](int key) {
        const int i = index(key);
        assert(i >= 0);
        return positions[i] - spec.fields[i].info.minimum;
    };
    const auto kernel = preset.graph.process;

    Motion m(preset.info.id, preset.envelope);
    const bool hall = kernel == kernel_PCM70_hall;
    const bool plate = kernel == kernel_PCM70_plate;
    if (index(3) >= 0 && size70::handles(spec.fields[index(3)].role)) {
        // The live SIZE law works in relative lengths. Recall also needs
        // the fixed ring origins for the tank, input and staggered reads.
        if (hall) {
            const int scale = 16 + 16 * step(3) / 5;
            for (auto [edge, length] : size70::hall) {
                const int start = edge == 50 || edge == 74 || edge == 183 ? 64127
                                  : length == 1633                        ? 64126
                                                                          : 64129;
                p[edge] = start - length * scale / 16;
            }
            const int early = 8 + std::min(35, scale / 2);
            for (auto [edge, length] : size70::early)
                p[edge] = 65535 - length * early / 16;
        } else {
            const auto room = [&](const auto &taps, int tank, int front) {
                for (auto [edge, length] : taps) {
                    const bool input = (edge >= 48 && edge <= (plate ? 228 : 154)) ||
                                       (edge >= (plate ? 1014 : 1051) && edge <= (plate ? 1215 : 1180));
                    const int start = input                             ? front
                                      : edge == 26                      ? tank - (plate ? 17 : 2)
                                      : edge == 247 && plate            ? tank - 16
                                      : edge == 1794 && plate           ? tank
                                      : length == (plate ? 4235 : 5101) ? tank - (plate ? 18 : 3)
                                                                        : tank;
                    p[edge] = start - length * (8 + step(3)) / 8;
                }
            };
            if (plate)
                room(size70::plate, 63659, 65519);
            else
                room(size70::chamber, 62918, 65396);
        }
        for (int j = 0; j < spec.count; ++j) {
            const auto &f = spec.fields[j];
            for (auto &c : f.curves)
                if (c.kind == Predelay70)
                    p[c.edge] = evaluate(c, positions[j]);
            if (f.role == ReflectTime70)
                p[newer70::delayEdge(hall, plate, f.info.key)] -=
                    newer70::reflectionLength(positions[j] - 400);
        }
    }
    if (hall) {
        // Two adjacent ring reads, with a five-bit crossfade. A pending
        // partial update may leave the published phase one tick behind.
        for (int lane = 0; lane < 2; ++lane) {
            const auto &h = m.wave.heads[lane];
            int offset = h.base + (h.rising ? 0 : 2);
            p[lane ? 1204 : 439] = 65536 - offset;
            p[lane ? 1223 : 458] = 65535 - h.base;
            hallMix[lane].write(p, h.phase, 1);
            for (int edge : hallTapEnabled[lane])
                p[edge] = h.phase < 32;
        }
    }
    for (int j = preset.movement->chorusCount; j < preset.movement->capacity(); ++j) {
        const auto &h = preset.movement->chorus[j];
        p[h.a] = h.startA;
        p[h.b] = h.startB;
        h.write(p, 0);
    }
    if (const auto *start = preset.movement->factoryChorus)
        for (int n = 0; n < preset.movement->chorusCount; ++n) {
            const auto &h = preset.movement->chorus[n];
            const int x = std::abs(start->position[n]);
            const int even = std::min(254, 2 * ((x + 32) / 64));
            const int fraction = x - 32 * even;
            p[h.a] = (h.startA & ~255) + even;
            p[h.b] = p[h.a] + (fraction < 0 ? -1 : 1);
            h.write(p, std::abs(fraction));
        }
    for (int j = 0; j < spec.voiceCount; ++j) {
        const auto &v = spec.voices[j];
        v.write(p, dial(11 + v.voice));
    }
    for (int j = 0; j < spec.count; ++j) {
        const auto &f = spec.fields[j];
        const auto role = f.role;
        const int key = f.info.key, x = positions[j], v = x - f.info.minimum;
        if (role == ReflectLevel70)
            newer70::applyTap(p, preset, f.info, x, hall, plate);
        if (role == HighCut70)
            newer70::highCut(p, kernel, key, x - 496);
        if (role == RoomFilter)
            Filter70::set(p, plate, key, v);
        if (role == RoomRT && key == 11)
            m.roomRT(p, step(10), step(11), -1, index(22) < 0 ? -1 : step(22));
        if (role == DelayCut70)
            DelayFilter70::write(p, kernel == kernel_PCM70_mod_delay, key, x);
        if (role == DelayGain)
            Delay70::set(p, key, v);
        if (cascade70::handles(role))
            cascade70::write(p, role, key, x);
        if (pan70::handles(role) && key % 10)
            pan70::write(p, role, key % 10, x);
        if (role == VoiceDiffusion)
            six70::diffusion(p, v);
        if (role == VoiceFeedback && key == 30)
            for (int n = 0; n < 6; ++n)
                six70::feedback(p, n, dial(31 + n) - 512);
        if (time70::handles(role) && key % 10 == 0) {
            const bool fixed = role == VoiceTime || role == DelayTime || role == ModTime;
            for (int n = 0; n < 6; ++n)
                time70::set(p, role, n, dial(key + 1 + n), fixed ? 0 : x - 384);
        }
        if (!hall && !plate && kernel != kernel_PCM70_chamber)
            continue;
        switch (newer70::action(preset, f.info)) {
        case newer70::Attack:
            newer70::attack(p, kernel, v);
            break;
        case newer70::Diffuser:
            newer70::diffusion(p, kernel, v);
            break;
        case newer70::Definition:
            // Inverse recall sets the two feedback limits from MD SLOPE.
            // A later DEFINITION gesture uses LO SLOPE instead.
            if (index(11) < 0 || newer70::action(preset, spec.fields[index(11)].info) != newer70::Slope)
                newer70::definition(p, kernel, v, decayMid(), m);
            break;
        case newer70::RevTime:
            newer70::revTime(p, x, index(12) < 0 ? 0 : step(12), m);
            break;
        case newer70::Slope:
            if (key == 11)
                newer70::slope(p, step(10), step(11), step(22), m);
            break;
        case newer70::HallRT:
            if (key == 11)
                newer70::hallRT(p, step(10), step(11), step(22), m);
            break;
        case newer70::High:
        case newer70::Crossover:
            if (role != RoomFilter) {
                const bool high = newer70::action(preset, f.info) == newer70::High;
                newer70::frequency(p, kernel, high, v + !high);
            }
            break;
        default:
            break;
        }
    }
}
} // namespace rg
