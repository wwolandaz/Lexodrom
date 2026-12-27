#include "modulation.hpp"
#include "controls70.hpp"
#include "pan70.hpp"
#include "cascade70.hpp"
#include "size70.hpp"
#include "duration70.hpp"
#include "delay_filter70.hpp"
#include "filter70.hpp"
#include "panel.hpp"
#include "time70.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace rg {
std::optional<int> Panel::edit70(const Change &change) {
    if (auto result = masters70(change))
        return *result;
    if (auto result = reflections70(change))
        return *result;
    if (auto result = motion70(change))
        return *result;
    if (auto result = editDiffusion(change))
        return *result;
    if (auto result = group(change))
        return *result;
    if (auto result = voices70(change))
        return *result;
    if (auto result = depth70(change))
        return *result;
    return std::nullopt;
}

std::optional<int> Panel::masters70(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    const int previous = change.previous;
    const auto &field = spec.fields[i];
    const bool cascade = preset.graph.process == kernel_PCM70_cascade;
    // Delay LC/HC bank edits are relative. A subsequent voice edit
    // replaces that one absolute position. Saved masters use recallMaster().
    if (field.role == DelayCut70 && key % 10 == 0) {
        for (int voice = 1; voice <= 6; ++voice) {
            const int child = index(key + voice);
            positions[child] += x - previous;
            // On panels with SOFT, get() reads the unmodulated positions.
            softBase[child] = positions[child];
        }
    }
    // A Cascade master shifts the six stored values, even past their
    // visible rails. Editing one voice then gives it an absolute value.
    if (cascade && (key == 10 || key == 20 || key == 30 || key == 50))
        for (int voice = 1; voice <= 6; ++voice)
            positions[index(key + voice)] += x - previous;
    return std::nullopt;
}

std::optional<int> Panel::reflections70(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (field.role == ReflectLevel70 || field.role == ReflectTime70) {
        const bool hall = preset.graph.process == kernel_PCM70_hall,
                   plate = preset.graph.process == kernel_PCM70_plate;
        newer70::applyTap(targets, preset, f, x, hall, plate);
        newer70::applyTap(d.p, preset, f, x, hall, plate);
        return RD_OK;
    }
    if (preset.info.model == 70 &&
        ((key == 4 && f.minimum == 384 && f.maximum == 639 && std::strstr(f.name, "GATE ")) ||
         newer70::action(preset, f) == newer70::Stop)) {
        auto &g = m.pcm.gate;
        if (!m.stop.enabled) {
            m.stop = {true, this};
        }
        g.position = positions[index(4)];
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::motion70(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (preset.info.model == 70 &&
        (preset.panel->fields[i].route == Controller || reflectionBank(*this, key) ||
         newer70::action(preset, f) == newer70::Chorus)) {
        using namespace newer70;
        auto action70 = action(preset, f);
        if (action70 == Soft)
            return RD_OK; // 0.2 has no patch destination here
        if (action70 == Master) {
            // A live master moves the corresponding bank of six voices.
            for (int k = key + 1; k <= key + 6; ++k) {
                int j = index(k);
                if (j < 0)
                    continue;
                auto &child = spec.fields[j].info;
                if (!child.mapped)
                    continue;
                if (!std::strstr(child.name, " RFL"))
                    continue;
                int goal = std::clamp(child.initial + x - f.initial, child.minimum, child.maximum);
                if (x == f.initial)
                    goal = child.initial;
                int rc = set(k, goal, d, m);
                if (rc != RD_OK)
                    return rc;
            }
            return RD_OK;
        }
        if (action70 != Unused) {
            int desired[paramCount];
            std::copy_n(targets, preset.info.edge_count, desired);
            if (action70 == Chorus)
                newer70::chorus(m, x, f.initial);
            if (action70 == Crossover || action70 == High)
                frequency(desired, preset.graph.process, action70 == High,
                          x - f.minimum + (action70 == Crossover));
            if (action70 == Diffuser)
                diffusion(desired, preset.graph.process, x - f.minimum);
            if (action70 == Definition) {
                definition(desired, preset.graph.process, x - f.minimum, decayMid(), m.pcm);
            }
            if (action70 == Attack)
                attack(desired, preset.graph.process, x - f.minimum);
            if (action70 == RevTime) {
                const int def =
                    index(12) >= 0 ? positions[index(12)] - spec.fields[index(12)].info.minimum : 0;
                revTime(desired, x, def, m.pcm);
            }
            if (action70 == Slope) {
                const int lo = positions[index(10)] - spec.fields[index(10)].info.minimum;
                const int mid = positions[index(11)] - spec.fields[index(11)].info.minimum;
                const int def =
                    index(22) >= 0 ? positions[index(22)] - spec.fields[index(22)].info.minimum : 0;
                slope(desired, lo, mid, def, m.pcm);
            }
            if (action70 == HallRT) {
                const int lo = positions[index(10)] - spec.fields[index(10)].info.minimum;
                const int mid = positions[index(11)] - spec.fields[index(11)].info.minimum;
                const int def =
                    index(22) >= 0 ? positions[index(22)] - spec.fields[index(22)].info.minimum : 0;
                hallRT(desired, lo, mid, def, m.pcm);
            }
            for (size_t n = 0; n < preset.info.edge_count; ++n)
                if (desired[n] != targets[n]) {
                    d.p[n] = targets[n] = desired[n];
                }
            if ((action70 == HallRT && key == 11) || (action70 == RevTime) ||
                (action70 == Slope && key == 11)) {
                auto &pcm = m.pcm;
                if (pcm.spec)
                    for (int lane = 0; lane < pcm.spec->gainCount; ++lane) {
                        const int level = lane < pcm.spec->gainCount - pcm.gainIndex && pcm.gainIndex
                                              ? pcm.target
                                              : pcm.gainStep;
                        pcm.apply(d, 6 + lane, std::max(0, pcm.gains[lane] - level));
                    }
            }
            return RD_OK;
        }
    }
    return std::nullopt;
}

std::optional<int> Panel::voices70(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const auto &field = spec.fields[i];
    const bool cascade = preset.graph.process == kernel_PCM70_cascade;
    if (field.role == VoiceLevel) {
        const int master = cascade ? 0 : positions[index(10)] - 512;
        for (int j = 0; j < spec.voiceCount; ++j) {
            auto &route = spec.voices[j];
            int level = positions[index(11 + route.voice)] + master;
            int latency = spec.onset + route.offset + (key == 10 ? 262 * route.voice : 0);
            voices[j].target(level, latency);
        }
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::depth70(const Change &change) {
    const int i = change.i;
    const int x = change.x;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    const auto &f = field.info;
    if (field.role == HallDepth && m.pcm.spec) {
        auto &w = m.pcm.wave;
        const auto &orig = m.pcm.spec->wave;
        motion70::hall(w, orig, x, x == f.initial);
    }
    return std::nullopt;
}

bool Panel::compose70(const Change &change, Plan &plan, int k) {
    const int i = change.i;
    const int key = change.key;
    auto &m = change.m;
    auto &desired = plan.desired;
    const auto &u = spec.fields[k];
    if (preset.info.model == 70) {
        if (cascade70::handles(u.role)) {
            cascade70::write(desired, u.role, u.info.key, positions[k]);
            return true;
        }
        const auto action = newer70::action(preset, u.info);
        if (u.role == ReflectLevel70 || u.role == ReflectTime70) {
            if (positions[k] != u.info.initial)
                newer70::applyTap(desired, preset, u.info, positions[k],
                                  preset.graph.process == kernel_PCM70_hall,
                                  preset.graph.process == kernel_PCM70_plate);
            return true;
        }
        if (std::strstr(u.info.name, "GATE ") || action == newer70::Stop ||
            reflectionBank(*this, u.info.key) || action == newer70::Chorus)
            return true;
        // Keep directly edited Chamber filters when another control
        // rebuilds the graph from factory settings.
        const bool chamberFilter =
            preset.graph.process == kernel_PCM70_chamber && u.route == Controller;
        if ((preset.options.softCount || chamberFilter) &&
            (action == newer70::Crossover || action == newer70::High)) {
            if (positions[k] != u.info.initial)
                newer70::frequency(desired, preset.graph.process, action == newer70::High,
                                   positions[k] - u.info.minimum + (action == newer70::Crossover));
            return true;
        }
        if ((preset.options.softCount || chamberFilter) && action == newer70::Diffuser &&
            u.route == Controller) {
            if (positions[k] != u.info.initial)
                newer70::diffusion(desired, preset.graph.process, positions[k] - u.info.minimum);
            return true;
        }
        if (action == newer70::Attack) {
            if (k == i || positions[k] != u.info.initial)
                newer70::attack(desired, preset.graph.process, positions[k] - u.info.minimum);
            return true;
        }
        if (action == newer70::Definition) {
            if (k == i || positions[k] != u.info.initial)
                newer70::definition(desired, preset.graph.process, positions[k] - u.info.minimum,
                                    decayMid(), m.pcm);
            return true;
        }
        if (action == newer70::RevTime) {
            if (k == i || positions[k] != u.info.initial) {
                const int di = index(12);
                const int def = di >= 0 ? positions[di] - spec.fields[di].info.minimum : 0;
                newer70::revTime(desired, positions[k], def, m.pcm);
            }
            return true;
        }
        if (action == newer70::Slope) {
            const int lo = index(10), mid = index(11);
            if (u.info.key == 11 &&
                (key == 10 || key == 11 || positions[lo] != spec.fields[lo].info.initial ||
                 positions[mid] != spec.fields[mid].info.initial)) {
                const int di = index(22);
                const int def = di >= 0 ? positions[di] - spec.fields[di].info.minimum : 0;
                newer70::slope(desired, positions[lo] - spec.fields[lo].info.minimum,
                               positions[mid] - spec.fields[mid].info.minimum, def, m.pcm);
            }
            return true;
        }
        if (action == newer70::HallRT) {
            const int lo = index(10), mid = index(11);
            if (u.info.key == 11 &&
                (positions[lo] != spec.fields[lo].info.initial ||
                 positions[mid] != spec.fields[mid].info.initial || key == 10 || key == 11)) {
                const int di = index(22);
                const int def = di >= 0 ? positions[di] - spec.fields[di].info.minimum : 0;
                newer70::hallRT(desired, positions[lo] - spec.fields[lo].info.minimum,
                                positions[mid] - spec.fields[mid].info.minimum, def, m.pcm);
            }
            return true;
        }
    }
    if (u.role == VoiceDiffusion) {
        six70::diffusion(desired, positions[k] - u.info.minimum);
        return true;
    }
    if (u.role == VoiceFeedback) {
        if (u.info.key == 30) {
            const int master = positions[k] - feedbackOrigin;
            for (int voice = 0; voice < 6; ++voice)
                six70::feedback(desired, voice, positions[index(31 + voice)] - 512 + master);
        }
        return true;
    }
    if (time70::handles(u.role)) {
        if (u.info.key % 10 == 0) {
            const int keyBase = u.info.key;
            const bool fixed = u.role == VoiceTime || u.role == DelayTime || u.role == ModTime;
            const int master = positions[k] - (fixed ? delayOrigin : 384);
            for (int voice = 0; voice < 6; ++voice)
                time70::set(desired, u.role, voice, positions[index(keyBase + 1 + voice)], master);
        }
        return true;
    }
    return false;
}
} // namespace rg
