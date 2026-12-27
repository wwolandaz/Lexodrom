#include "taps300.hpp"
#include "shape300.hpp"
#include "gains300.hpp"
#include "modulation.hpp"
#include "input300.hpp"
#include "diffusion300.hpp"
#include "panel.hpp"
#include "room300.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace rg {
std::optional<int> Panel::edit300(const Change &change) {
    if (auto result = spread300(change))
        return *result;
    if (auto result = randomness300(change))
        return *result;
    if (auto result = spin300(change))
        return *result;
    if (auto result = editDiffusion(change))
        return *result;
    if (auto result = group(change))
        return *result;
    if (auto result = routing300(change))
        return *result;
    return std::nullopt;
}

std::optional<int> Panel::spread300(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int previous = change.previous;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (field.role == PairSize) {
        auto &held = spreadSize[key / 24];
        if (!m.frameIndex())
            held = -1;
        else if (held < 0)
            held = previous;
    } else if (field.role == PairRoomControl)
        spreadSize[key / 24] = -1;
    return std::nullopt;
}

std::optional<int> Panel::randomness300(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (field.role == PairRandomness300) {
        // A combined preset can hold either one room on either side
        // or one room per side. Leave the other clock and RAM intact.
        const int lane = key / 24;
        const int slot = m.spec.sweepCount == 1 ? 0 : lane;
        if (slot >= m.spec.sweepCount)
            return RD_INVALID;
        m.sweepRate(slot, lane, x);
        return RD_OK;
    }
    if (field.role == PlateRandomness300) {
        m.plateRandomness(x);
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::spin300(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (m.spec.spin300) {
        if (key == 0) {
            if (m.frameIndex() == 0) {
                // Before frame zero this is a stored position. Keep the
                // original phases and avoid starting a live changeover.
                m.spin300.resize(m.spec.spin300->hall, x);
            } else {
                resized300 = true;
                m.size300(x, m.spec.spin300->hall ? positions[index(2)] : 0);
            }
        }
        if (key == (m.spec.spin300->hall ? 24 : 3)) {
            m.level300(x, d.p);
            return RD_OK;
        }
        if (field.role == Rate || field.role == Depth) {
            m.editSpin300(field.role == Rate, x);
            return RD_OK;
        }
    }
    return std::nullopt;
}

std::optional<int> Panel::routing300(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (m.spec.osc300 && (key == 1 || key == 2 || key == 25 || key == 26))
        m.osc300.head[key >= 24].followKey = key;
    if (field.role == DualInput) {
        const int lane = key & 1;
        Osc300::pan(52 + lane, positions[index(52 + lane)], d.p, positions[index(58 + lane)],
                    field.mixerEdge);
        return RD_OK;
    }
    if (field.role == CascadeInput) {
        cascadeInput300(d.p, field.mixerEdge, positions[index(52)], positions[index(58)]);
        return RD_OK;
    }
    if (field.role == SplitPan) {
        const bool input = key >= 52;
        const int lane = key == 53 || key == 59;
        if (m.spec.osc300)
            m.osc300.head[input ? lane : int(key >= 43)].followKey = key;
        if (m.spec.osc300 && input && m.spec.osc300->mixKey == 52) {
            if (key >= 58)
                m.osc300.level[lane] = x;
            else
                m.osc300.mix[lane] = x;
            m.osc300.changed = true;
        } else if (m.spec.osc300 && !input && m.spec.osc300->mixKey == 19 && key <= 20) {
            m.osc300.edit(*m.spec.osc300, key, x);
        } else if (input) {
            Osc300::pan(52 + lane, positions[index(52 + lane)], d.p, positions[index(58 + lane)]);
        } else
            Osc300::pan(key, x, d.p);
        return RD_OK;
    }
    if (m.spec.osc300 &&
        (field.role == Flange || field.role == FlangeDelay || (field.role == Rate && key == 60))) {
        m.osc300.edit(*m.spec.osc300, key, x);
        return RD_OK;
    }
    if (field.role == FlangeDelay) {
        auto &head = m.flangeDelay[key == 24];
        if (field.curves.size() != 6)
            return RD_INVALID;
        for (int j = 0; j < 6; ++j)
            head.edges[j] = field.curves.begin()[j].edge;
        m.setDelay(key == 24, x);
        return RD_OK;
    }
    return std::nullopt;
}

void Panel::finish300(const Change &change, Plan &plan) {
    const int key = change.key;
    auto &m = change.m;
    auto &desired = plan.desired;
    auto &slow = plan.slow;
    const int size = index(0);
    if (!m.spec.spin300 && size >= 0 && spec.fields[size].role == Geometry300) {
        plate300(desired);
        if (key == 2) {
            for (int edge : {129, 132, 163, 198, 246, 279})
                slow[edge] = true;
            if (m.frameIndex())
                slow[226] = slow[305] = true;
        }
    }
    for (int base : {0, 24}) {
        const int slot = index(base);
        if (slot < 0 || spec.fields[slot].role != PairSize)
            continue;
        bool changed = false;
        for (int offset : {0, 2, 4, 5, 7, 9}) {
            const int j = index(base + offset);
            changed |= positions[j] != spec.fields[j].info.initial;
        }
        if (changed || spreadSize[base / 24] >= 0)
            pair300(desired, base);
    }
}
} // namespace rg
