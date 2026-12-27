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

std::optional<int> Panel::editDiffusion(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    const int previous = change.previous;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (field.role == DelayGain) {
        encoder.edits[key - 3].request(x - f.minimum);
        encoder.active = true;
        return RD_OK;
    }
    if (field.role == Network480 || field.role == AmbienceDiffusion480) {
        if (field.curves.size() > std::size(diffuser.slots))
            return RD_INVALID;
        diffuser.count = 0;
        // At recall the first audio frame already sees the stored weights.
        // Subsequent edits retain the controller's ramp from the current gain.
        if (field.role == AmbienceDiffusion480 && !m.frameIndex()) {
            for (const auto &c : field.curves)
                d.p[c.edge] = Diffuser480::gain(c.factor, x);
            return RD_OK;
        }
        for (const auto &c : field.curves) {
            auto &slot = diffuser.slots[diffuser.count++];
            slot.start(c.edge, d.p[c.edge], c.factor, x, spec.diffusionLatency);
        }
        if (m.spec.detectorCount)
            m.decay.diffusion(diffuser);
        if (m.secondDecay.secondary) {
            m.secondDecay.diffusion(diffuser);
            if (m.decay.waitingPairs && m.secondDecay.waitingPairs) {
                const auto &scan = m.decay;
                m.secondDecay.dif.alignDisplay((scan.job + 24 + scan.maintenance) % 25, scan.nextSkew);
                diffuser.count = 0;
            }
        }
        return RD_OK;
    }
    // Stored MID RT is in place before the first sweep. Only a
    // subsequent edit consumes running controller time.
    if (field.role == StudioRT && m.frameIndex() != 0)
        m.reverbTime(key, previous, x, studioDecay(key));
    // A stored diffuser gain is already present when the first sweep starts.
    // Only edits during playback compete with the sweep for service.
    if (field.role == Diffusion && m.frameIndex() != 0)
        m.diffuse(key, previous, x);
    return std::nullopt;
}

std::optional<int> Panel::group(const Change &change) {
    const int key = change.key;
    const int x = change.x;
    auto &m = change.m;
    if (m.spec.group && m.group.edit(key, x))
        return RD_OK;
    return std::nullopt;
}

std::optional<int> Panel::prepareGraph(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    const int previous = change.previous;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    const bool scanner = field.role == DecayTime && m.secondDecay.secondary;
    const bool spatial =
        cascade70::handles(field.role) || pan70::handles(field.role) || field.role == ConcertSize480 ||
        field.role == PlateSize480 || field.role == VoiceFeedback || field.role == VoiceDiffusion ||
        time70::handles(field.role) || field.role == PairSize || field.role == PairRoomControl ||
        field.role == PairBass || field.role == AmbienceSize480 || field.role == AmbienceRolloff480 ||
        field.role == RandomSize480 || field.role == ReverbSpread480 || field.role == RandomSpread480 ||
        field.role == RandomMode480 || field.role == RandomRT480 || field.role == RandomCutoff480 ||
        field.role == RandomBass480 || field.role == RandomLoopCut480 || field.role == RandomXover480 ||
        field.role == RandomMix480 || field.role == RandomShelf480 || field.role == RandomLevel480 ||
        field.role == ReverbCutoff480 || field.role == ReverbCrossover480 ||
        field.role == ReverbBass480 || field.role == ConcertPlateRT480 ||
        field.role == ConcertPlateBass480 || field.role == ConcertPlateCut480 ||
        field.role == ConcertPlateCross480 || field.role == ConcertPlateLoop480 ||
        field.role == ConcertDefinition480 || field.role == ConcertDepth480 ||
        field.role == PlateMode480 || field.role == PlateMix480 || field.role == ReverbMix480 ||
        field.role == ConcertMix480 || field.role == AmbienceLevel480 || field.role == AmbienceMix480 ||
        field.role == AmbiencePredelay480 || field.role == AmbienceDryDelay480 ||
        shape480::controls(field.role) || field.role == Predelay480 || field.role == RtHfCut480 ||
        field.role == MultiFilter480 || field.role == GlideControl480;
    if (!scanner && !spatial && field.role != Normal && field.role != Geometry300 &&
        field.role != DelayCut70)
        tune(m);
    if (field.role == RoomSize && m.pcm.spec && m.pcm.spec->clock.start) {
        // PCM70 Infinite Reverb. Integer size scale and one rounding at
        // the end of the product. The detector keeps its current count.
        const int step = x - f.minimum;
        const int size = 14 + 7 * step / 4;
        const int duration = (175 * size + 16) / 32;
        auto &env = m.pcm.envelope;
        env.decay = 65536 / duration;
        env.rate = duration >= 120 ? 20 : step == 4 ? 2 : 1;
        if (!env.falling)
            env.period = env.rate;
    }
    if (field.role == EnvelopeSwitch && m.pcm.spec && m.pcm.spec->clock.start) {
        // The switch supersedes all pending writes. Keep the detector and
        // the feedback memories running while bypassing attenuation.
        auto &pcm = m.pcm;
        pcm.clock.first = pcm.clock.end = 0;
        pcm.gainStep = pcm.optimize ? pcm.envelope.level : 0;
        for (int lane = 0; lane < pcm.spec->gainCount; ++lane)
            pcm.apply(d, 6 + lane, std::max(0, pcm.gains[lane] - pcm.gainStep));
    }
    if (field.role == RoomFilter && m.pcm.spec->clock.start)
        m.pcm.clock.rotate(key, previous - f.minimum, x - f.minimum);
    if (!spatial && !size480::handles(field.role) && field.role != Optimizer &&
        field.role != PlateDecay300 && field.role != StudioRT && !field.curves.size() &&
        !size70::handles(field.role) && field.role != Geometry300 && field.role != DelayGain &&
        field.role != RoomRT && field.role != RoomFilter && field.role != HighCut70 &&
        field.role != DelayCut70)
        return RD_OK;
    return std::nullopt;
}

bool Panel::composeFilters(const Change &change, Plan &plan, int k) {
    const int i = change.i;
    const int previous = change.previous;
    auto &m = change.m;
    auto &desired = plan.desired;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    const bool cascade = preset.graph.process == kernel_PCM70_cascade;
    const auto &u = spec.fields[k];
    if ((m.spec.spin || m.spec.spin300) && (u.role == Rate || u.role == Depth))
        return true;
    if (u.role == BandDelay || u.role == FlangeDelay)
        return true;
    if (u.role == RoomRT) {
        const int lo = index(10), mid = index(11);
        if (k == mid && (field.role == RoomRT || positions[lo] != spec.fields[lo].info.initial ||
                         positions[mid] != spec.fields[mid].info.initial)) {
            const int di = index(22);
            const int def = di >= 0 ? positions[di] - spec.fields[di].info.minimum : -1;
            m.pcm.roomRT(desired, positions[lo] - spec.fields[lo].info.minimum,
                         positions[mid] - spec.fields[mid].info.minimum,
                         i == mid ? previous - f.minimum : -1, def);
        }
        return true;
    }
    if (pan70::handles(u.role)) {
        // Manual positions remain independent of the bank offset.
        const int voice = u.info.key % 10;
        if (voice) {
            const int offset = cascade ? 0 : positions[index(u.info.key - voice)] - panOrigin;
            if (offset || positions[k] != u.info.initial)
                pan70::write(desired, u.role, voice, positions[k] + offset);
        }
        return true;
    }
    if (u.role == DelayCut70) {
        if (positions[k] != u.info.initial)
            DelayFilter70::write(desired, preset.graph.process == kernel_PCM70_mod_delay, u.info.key,
                                 positions[k]);
        return true;
    }
    if (u.role == HighCut70) {
        if (k == i || positions[k] != u.info.initial)
            newer70::highCut(desired, preset.graph.process, u.info.key, positions[k] - 496);
        return true;
    }
    if (u.role == RoomFilter) {
        if (k == i || positions[k] != u.info.initial)
            Filter70::set(desired, m.pcm.spec->gainCount == 10, u.info.key,
                          positions[k] - u.info.minimum);
        return true;
    }
    if (u.role == DelayGain)
        return true;
    return false;
}

bool Panel::composeCurves(const Change &change, Plan &plan, int k) {
    const int i = change.i;
    auto &m = change.m;
    auto &desired = plan.desired;
    auto &slow = plan.slow;
    auto &timed = plan.timed;
    const auto &field = spec.fields[i];
    const bool scanner = field.role == DecayTime && m.secondDecay.secondary;
    const auto &u = spec.fields[k];
    bool reset = positions[k] == u.info.initial;
    if (reset && k != i)
        return true;
    if (u.role == Optimizer)
        return true;
    if (u.role == StudioRT) {
        if (u.info.key == 2)
            return true; // Single Plate is rebuilt with its geometry below.
        const auto profile = studioDecay(u.info.key);
        const auto g = profile.gains(positions[k]);
        for (const auto &c : u.curves) {
            if (!reset) {
                if (c.kind == StudioBass)
                    desired[c.edge] = (profile.bass < 4 ? -1 : 1) * (g.low / 2048);
                else
                    desired[c.edge] =
                        (preset.initial[c.edge] < 0 ? -1 : 1) * (g.mid / (profile.plate ? 128 : 2048));
            }
            slow[c.edge] = true;
        }
        return true;
    }
    for (const auto &c : u.curves) {
        if (!reset)
            desired[c.edge] = evaluate(c, positions[k]);
        // Keep the low byte even when two positions display the same
        // magnitude. The most recent overlapping control wins.
        timed[c.edge] = scanner && k == i && (c.kind == HalfGain || c.kind == FullGain);
        slow[c.edge] =
            c.kind == Feedback || c.kind == ReverbTime || c.kind == HalfGain || c.kind == FullGain;
    }
    if (!reset && u.curves.size() && u.curves.begin()->kind == Duration)
        duration70::limit(desired, positions[k]);
    return false;
}

void Panel::finishGeometry(const Change &change, Plan &plan) {
    const int key = change.key;
    auto &m = change.m;
    auto &desired = plan.desired;
    auto &slow = plan.slow;
    // Resolve SIZE after composing the other controls. Work from the
    // original geometry every time, without resetting the live delay RAM.
    if (preset.info.model == 70) {
        const int k = index(3);
        if (k >= 0 && size70::handles(spec.fields[k].role))
            size70::apply(desired, spec.fields[k], positions[k]);
    }
    if (m.spec.echo)
        for (int k = 0; k < spec.count; k++) {
            const auto &u = spec.fields[k];
            if (u.role == EchoControl480)
                echo480ctl::apply(desired, u.info.key, [&](int key) { return positions[index(key)]; });
        }
    // Rebuild the shared coordinates from all current detents. An unrelated
    // edit must not revert the last SIZE or SPREAD by applying a recall curve.
    if (m.spec.spin300) {
        geometry300(desired, m.spec.spin300->hall);
        if (m.spec.spin300->hall && (key != 0 || m.frameIndex() != 0))
            for (int edge : {105, 108, 165, 168, 179, 181, 311, 314})
                slow[edge] = true;
    }
}

void Panel::commit(const Change &change, Plan &plan) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    const int previous = change.previous;
    auto &d = change.d;
    auto &m = change.m;
    auto &desired = plan.desired;
    auto &slow = plan.slow;
    auto &timed = plan.timed;
    const auto &field = spec.fields[i];
    for (size_t j = 0; j < preset.info.edge_count; ++j)
        if (targets[j] != desired[j]) {
            if (m.spec.glide && m.frameIndex() && (j == 52 || j == 53))
                m.glide[j - 52].feedback(targets[j], desired[j]);
            targets[j] = desired[j];
            if (timed[j]) {
                if (gliding[j]) {
                    slew[j] = {};
                    slew[j].step = 64;
                }
                continue;
            }
            if (slow[j] || gliding[j])
                slew[j].start(preset.info.id, int(j), d.p[j], targets[j],
                              targets[j] == preset.initial[j]);
            if (!slow[j]) {
                d.p[j] = targets[j];
                if (gliding[j])
                    slew[j].step = 64;
            } else if (!gliding[j]) {
                active[ramps++] = int(j);
                gliding[j] = true;
            }
        }
    // Codes 0..3 and 4..7 share filter coefficients but the first
    // group consumes a different amount of time before frame zero.
    const bool phaseChange =
        (field.role == AmbienceRolloff480 && (x < 4) != (previous < 4)) ||
        (field.role == AmbienceMix480 && mix480::clockBand(x) != mix480::clockBand(previous));
    if (phaseChange && !m.frameIndex()) {
        if (m.spec.spin && m.spin.rate == m.spec.spin->rate && m.spin.depth == m.spec.spin->wander &&
            m.spin.size == m.spec.spin->size)
            ambience480::restoreRate(m, d.p, preset.initial, positions[index(4)] < 4,
                                     positions[index(1)]);
        else if (field.role == AmbienceMix480 && (m.spec.spin || m.ambience))
            ambience480::recallRate(m, m.spin.rate, d.p, x);
    }
    if (field.role == RoomRT && key == 11) {
        // Reapply the live attenuation even where a base gain did not change.
        auto &pcm = m.pcm;
        for (int pos = pcm.clock.first; pos < pcm.clock.end; ++pos) {
            auto &edit = pcm.clock.queue[pos];
            edit.gain = std::max(0, pcm.gains[edit.lane] - edit.attenuation);
        }
        for (int lane = 0; lane < pcm.spec->gainCount; ++lane) {
            const int level =
                lane < pcm.spec->gainCount - pcm.gainIndex && pcm.gainIndex ? pcm.target : pcm.gainStep;
            pcm.apply(d, 6 + lane, std::max(0, pcm.gains[lane] - level));
        }
    }
}
} // namespace rg
