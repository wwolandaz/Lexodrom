#include "concert_plate480.hpp"
#include "modulation.hpp"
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
#include "echo480.hpp"
#include "delay480.hpp"
#include "panel.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace rg {
std::optional<int> Panel::edit480(const Change &change) {
    if (auto result = hold480(change))
        return *result;
    if (auto result = echoAndChorus480(change))
        return *result;
    if (auto result = delays480(change))
        return *result;
    if (auto result = rotation480(change))
        return *result;
    if (auto result = editDiffusion(change))
        return *result;
    if (auto result = group(change))
        return *result;
    if (auto result = voices480(change))
        return *result;
    return std::nullopt;
}

std::optional<int> Panel::hold480(const Change &change) {
    const int i = change.i;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (field.role == RandomRT480) {
        randomHold = x == 64 && m.frameIndex() != 0;
        if (randomHold)
            holdRamp.start(d.p);
        else
            holdRamp.elapsed = 0;
    }
    return std::nullopt;
}

std::optional<int> Panel::echoAndChorus480(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (field.role == EchoChorus480) {
        if (!m.frameIndex() || !x || !m.echo.code)
            m.echo.start(*m.spec.echo, x, m.frameIndex(), d.p);
        else
            m.echo.code = x; // retain phase, pending writes and delay memory
        return RD_OK;
    }
    if (field.role == EchoControl480) {
        const auto value = [&](int k) { return positions[index(k)]; };
        echo480ctl::apply(targets, key, value);
        echo480ctl::apply(d.p, key, value);
        return RD_OK;
    }
    if (field.role == ConcertChorus480) {
        m.chorusCode = x;
        // A zero rate at recall selects the fixed taps. A live zero
        // holds the current interpolation, without clearing either delay.
        for (int lane = 0; lane < 2; ++lane) {
            auto &head = m.concert[lane];
            if (!m.frameIndex() || (x && !head.direction))
                head.start(*m.spec.concert, lane, x, m.frameIndex(), d.p);
        }
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::delays480(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    const int previous = change.previous;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (preset.info.model == 480 && (key == 6 || key == 5) && preset.options.inactiveSpin) {
        newer480::ambience(*preset.options.inactiveSpin, *this, m, d.p, preset.initial);
        return RD_OK;
    }
    if (m.frameIndex() && field.role == MultiFilter480 && (key == 6 || key == 9)) {
        const auto now = 80 * m.frameIndex();
        // Coalesce a burst of panel changes rather than accumulating
        // unbounded latency under continuous automation.
        for (auto &c : m.spin.channel) {
            if (c.time < now + 80 * 4096)
                c.time += 80 * multitap480::service(key, previous, x, c.time > now + 80 * 128);
        }
    }
    if (m.spec.glide && m.frameIndex() && field.role == GlideControl480 && key > 3)
        newer480::glideService(*this, m, key);
    if (m.spec.glide && !m.frameIndex() && field.role == GlideControl480)
        newer480::recallGlide(*this, m, d.p, preset.initial);
    if (preset.info.model == 480 && preset.panel->fields[i].route == Controller) {
        if (m.spec.glide) {
            if (!m.frameIndex())
                newer480::recallGlide(*this, m, d.p, preset.initial);
            else
                newer480::glide(preset.options.windowPlateau, *this, m, key, previous);
        } else if (m.spec.spin && m.spec.spin->multitap)
            newer480::multi(*this, m, d.p, key);
        else
            return RD_UNMAPPED;
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::rotation480(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (m.spec.spin && m.spec.spin->multitap && (key == 0 || key == 3)) {
        // The calibrated launch is for a single span change on the
        // factory oscillator. Respect custom sources and other edits.
        if (key == 3 && !m.frameIndex() && m.spec.spin->span && m.spin.channel[0].useCluster &&
            m.spin.channel[1].useCluster) {
            bool original = true;
            for (int k : {0, 1, 2, 4, 5, 14}) {
                int pos = index(k);
                if (pos < 0 || positions[pos] != spec.fields[pos].info.initial)
                    original = false;
            }
            if (original) {
                multitap480::recallSpan(m.spin, m.rotation, f.initial, x, preset.initial, d.p);
                return RD_OK;
            }
        }
        for (int l = 0; l < 2; ++l) {
            auto &c = m.spin.channel[l];
            const auto &lane = m.rotation.lanes[l];
            if (key == 0 && !m.frameIndex()) {
                // PREDELAY translates the whole launch pattern, preserving
                // displacements and the unvisited readers at the write head.
                for (int j = 0; j < lane.count; ++j)
                    for (auto &tap : lane.pairs[j].tap) {
                        int &v = d.p[tap.delay];
                        if (v != (tap.delay < 100 ? 101 : 100))
                            v = std::max(0, v + 96 * (x - c.predelay));
                    }
            }
            if (key == 3 && !m.frameIndex()) {
                // At recall some heads have already reached the old span.
                // Keep their displacement. Parked and approaching heads
                // still have to travel, as do all heads during live edits.
                const int radius = m.spin.radius();
                const int last = 2 * lane.count - 1;
                for (int j = 0; j <= last; ++j) {
                    const auto &tap = lane.pairs[j / 2].tap[j % 2];
                    int &v = d.p[tap.delay];
                    const int parked = tap.delay < 100 ? 101 : 100;
                    const int base = 100 + 96 * c.predelay + tap.center;
                    const int before = base + 96 * c.length * j / last;
                    const int after = base + 96 * x * j / last;
                    if (v != parked && v >= std::max(0, before - radius) && v <= before + radius)
                        v = std::max(0, v + after - before);
                }
            }
            (key == 0 ? c.predelay : c.length) = x;
        }
        return RD_OK;
    }
    if (m.spec.spin && !m.spec.spin->multitap && key == 0)
        m.spin.size = x;
    if (m.spec.spin && (field.role == Rate || field.role == Depth)) {
        if (!m.frameIndex() && m.spec.spin->multitap && field.role == Depth) {
            // Load the new radius before advancing the silent controller.
            newer480::multi(*this, m, d.p, key);
        } else if (!m.frameIndex() && !m.spec.spin->multitap && m.rotation.lanes[0].count == 7) {
            // A stored depth limits even the turns completed before audio.
            (field.role == Rate ? m.spin.rate : m.spin.depth) = x;
            const bool lowRolloff = positions[index(4)] < 4;
            if (m.spin.rate == m.spec.spin->rate && m.spin.depth == m.spec.spin->wander &&
                m.rotation.size == m.spec.spin->size)
                ambience480::restoreRate(m, d.p, preset.initial, lowRolloff, positions[index(1)]);
            else
                ambience480::recallRate(m, m.spin.rate, d.p, positions[index(1)]);
        } else if (m.spec.spin->clock && !m.frameIndex()) {
            (field.role == Rate ? m.spin.rate : m.spin.depth) = x;
            m.spin.recall(m.rotation, d.p);
        } else
            m.spin.request(*m.spec.spin, field.role == Rate, x);
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::voices480(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    const auto &field = spec.fields[i];
    if (field.role == FourDelay) {
        int taps[4];
        for (int j = 0; j < 4; ++j)
            taps[j] = positions[index(6 + j)];
        Delay480::four(d.p, key, x, taps, positions[index(20)]);
        return RD_OK;
    }
    if (field.role == BandControl) {
        Delay480::six(d.p, key, x);
        return RD_OK;
    }
    if (field.role == BandDelay) {
        // Four ring positions per detent. Bands 2 and 5 read one slot
        // earlier. Use the measured median command delay. A newer edit
        // to the same tap supersedes the pending value.
        constexpr int latency[] = {460, 453, 456, 456, 454, 457};
        if (!band[key].wait)
            ++waiting;
        band[key] = {field.curves.begin()->edge, 402 + 4 * x - (key % 3 == 1), latency[key] + 1};
        return RD_OK;
    }
    return std::nullopt;
}

bool Panel::compose480(Plan &plan, int k) {
    auto &desired = plan.desired;
    const auto &u = spec.fields[k];
    if (u.role == GlideControl480) {
        glide480::apply(desired, u.info.key, positions[k]);
        return true;
    }
    if (u.role == MultiFilter480) {
        multitap480::apply(desired, u.info.key, positions[k]);
        return true;
    }
    if (u.role == RtHfCut480) {
        if (positions[k] != u.info.initial)
            rtHfCut480::apply(desired, positions[k]);
        return true;
    }
    if (u.role == AmbiencePredelay480) {
        ambience480::predelay(desired, positions[k]);
        return true;
    }
    if (u.role == AmbienceDryDelay480) {
        ambience480::dryDelay(desired, positions[k]);
        return true;
    }
    if (u.role == AmbienceLevel480) {
        ambience480::reverbLevel(desired, positions[k]);
        return true;
    }
    if (u.role == AmbienceMix480) {
        mix480::ambience(desired, positions[k]);
        return true;
    }
    if (u.role == AmbienceRolloff480) {
        ambience480::rolloff(desired, positions[k]);
        return true;
    }
    if (u.role == ReverbMix480) {
        mix480::reverb(desired, spec.fields[index(0)].role == RoomSize480, positions[k]);
        return true;
    }
    if (u.role == ConcertMix480) {
        mix480::concert(desired, positions[k]);
        return true;
    }
    if (u.role == RandomShelf480) {
        mix480::randomShelf(desired, positions[k]);
        return true;
    }
    if (u.role == RandomLevel480) {
        mix480::randomLevel(desired, positions[k]);
        return true;
    }
    if (u.role == RandomMix480) {
        mix480::randomHall(desired, positions[k]);
        return true;
    }
    if (u.role == Network480 || u.role == AmbienceDiffusion480)
        return true;
    if (shape480::controls(u.role)) {
        if (positions[k] != u.info.initial)
            shape480::apply(desired, u.role, positions[k]);
        return true;
    }
    if (u.role == Predelay480) {
        if (positions[k] != u.info.initial)
            shape480::predelay(desired, u, positions[k]);
        return true;
    }
    return false;
}

void Panel::finish480(const Change &change, Plan &plan) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    auto &desired = plan.desired;
    auto &slow = plan.slow;
    auto &timed = plan.timed;
    const auto &field = spec.fields[i];
    const bool scanner = field.role == DecayTime && m.secondDecay.secondary;
    const int k = index(0);
    if (k >= 0 && size480::handles(spec.fields[k].role) &&
        positions[k] != spec.fields[k].info.initial) {
        const Role network = spec.fields[k].role;
        const auto dial = [&](int key) { return positions[index(key)]; };
        size480::geometry(desired, network, dial(0), dial(4));
    }
    if (k >= 0 && (spec.fields[k].role == HallSize480 || spec.fields[k].role == RoomSize480)) {
        const bool room = spec.fields[k].role == RoomSize480;
        const auto dial = [&](int key) { return positions[index(key)]; };
        optimizer480::early(desired, room, dial(23), dial(0), dial(5), dial(4));
        optimizer480::filters(desired, room, dial(19), dial(20));
        const auto gains = optimizer480::feedback(dial(23), dial(0), dial(2), dial(3));
        gains.write(desired, room);
        if (field.role == DecayTime && !scanner) {
            // The single-detector programs smooth the feedback over
            // 64 samples. Preserve this ramp on a running tail.
            slow[185] = slow[186] = true;
            if (room)
                slow[34] = slow[37] = slow[40] = slow[42] = slow[213] = slow[217] = true;
            else
                slow[6] = slow[10] = slow[221] = slow[224] = slow[227] = slow[229] = true;
        }
        // RT writes are staggered between two scanners. A subsequent
        // SIZE, mode or bass edit replaces the complete gain pair.
        // Let outstanding service finish without publishing stale gains.
        if (m.secondDecay.secondary && (scanner || key == 0 || key == 23 || key == 3)) {
            for (auto lane : {&m.decay, &m.secondDecay}) {
                auto &edit = lane->edit;
                if (scanner) {
                    const int mid = lane->secondary ? 185 : 186;
                    const int low = (room ? 40 : 227) + (lane->secondary ? 0 : 2);
                    edit.start(lane->frame, room, lane->secondary, x, lane->depth, lane->gain, d.p[mid],
                               gains.midQ8, d.p[low], std::abs(gains.lowQ8), gains.lowQ8 < 0 ? -1 : 1);
                    for (int j = 0; j < 4; j++)
                        timed[edit.plan.edge(j)] = true;
                } else if (edit.queued || edit.running) {
                    edit.superseded = true;
                    for (int j = 0; j < 4; j++) {
                        const int edge = edit.plan.edge(j);
                        d.p[edge] = desired[edge];
                    }
                }
            }
        }
        // Queue both lanes before reconfiguring the detector. Their
        // recovery starts at the previous RT gain, even at RT zero.
        if (scanner)
            tune(m);
    }
    if (k >= 0 && spec.fields[k].role == ConcertSize480) {
        const auto dial = [&](int key) { return positions[index(key)]; };
        concertPlate480::concertFilters(desired, dial(15), dial(16), dial(17));
        concertPlate480::concertDecay(desired, dial(2), dial(3));
        concertPlate480::definition(desired, dial(18));
        concertPlate480::depth(desired, dial(21));
        if (field.role == ConcertPlateRT480)
            for (int edge : {23, 26, 32, 34})
                slow[edge] = true;
    }
    if (k >= 0 && spec.fields[k].role == PlateSize480) {
        const auto dial = [&](int key) { return positions[index(key)]; };
        // Recall loads the DCO bank immediately. During playback the
        // time and reflection calculators sample it on separate edits.
        const bool recall = !m.frameIndex();
        if (recall || key == 0 || key == 2)
            plateTimeIndependent = dial(23) >= 10;
        if (recall || key == 0 || key == 4)
            plateEarlyIndependent = dial(23) >= 10;
        size480::plateEarly(desired, dial(0), dial(4), plateEarlyIndependent);
        concertPlate480::plateFilters(desired, dial(19), dial(20), dial(21));
        concertPlate480::plateDecay(desired, dial(0), plateTimeIndependent, dial(2), dial(3));
        concertPlate480::plateMix(desired, dial(1));
        if (field.role == ConcertPlateRT480)
            for (int edge : {1, 12, 172, 176, 216, 220, 224})
                slow[edge] = true;
    }
    if (k >= 0 && spec.fields[k].role == RandomSize480) {
        const int size = positions[k];
        const bool factory = size == spec.fields[k].info.initial;
        const auto changed = [&](int key) {
            int j = index(key);
            return positions[j] != spec.fields[j].info.initial;
        };
        const bool independent = positions[index(19)] >= 10;
        if (k == i || !factory)
            random480::geometry(desired, size, positions[index(5)], positions[index(4)], independent);
        // SPREAD and MODE jointly set the width. PREDELAY shifts all
        // seven reflections after integer quantization. At the
        // factory SIZE the initial vector contains in-flight positions.
        else if (changed(19) || changed(5) || changed(4) || field.role == RandomSpread480)
            random480::early(desired, size, positions[index(5)], positions[index(4)], independent);
        if (changed(2) || changed(3) || changed(19) || (independent && !factory))
            random480::decay(desired, size, independent, positions[index(2)], positions[index(3)]);
        if (changed(16))
            random480::cutoff(desired, positions[index(16)]);
        random480::loopCut(desired, positions[index(15)]);
        random480::crossover(desired, positions[index(17)]);
        if (randomHold)
            random480::hold(desired);
        if (k == i) {
            random480::recenter(m, d.p, desired, targets, size);
            // On return to factory the next unrelated edit will start
            // with the preset vector, which includes the original phase.
            if (factory)
                for (auto &lane : m.rotation.lanes)
                    for (int j = 0; j < lane.count; ++j)
                        for (auto &tap : lane.pairs[j].tap)
                            for (int edge : {tap.delay, tap.extraDelay})
                                if (edge >= 0)
                                    targets[edge] = desired[edge] = preset.initial[edge];
        }
    }
    if (k >= 0 && spec.fields[k].role == AmbienceSize480) {
        const int size = positions[k];
        const bool factory = size == spec.fields[k].info.initial;
        if (k == i || !factory)
            ambience480::geometry(desired, size);
        if (k == i) {
            ambience480::recenter(m, d.p, desired, targets, size);
            // The factory vector contains instantaneous offsets. Keep
            // its bookkeeping without committing those offsets to RAM.
            if (factory && (m.spec.spin || m.ambience))
                for (auto t : ambience480::taps)
                    if (ambience480::rotating(t.edge))
                        targets[t.edge] = desired[t.edge] = preset.initial[t.edge];
        }
    }
}
} // namespace rg
