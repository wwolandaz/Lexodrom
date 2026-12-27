#include "modulation.hpp"
#include "panel.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
namespace rg {
std::optional<int> Panel::edit224(const Change &change) {
    if (auto result = pickup224(change))
        return *result;
    if (auto result = predelay224(change))
        return *result;
    if (auto result = editDiffusion(change))
        return *result;
    if (auto result = group(change))
        return *result;
    if (auto result = levels224(change))
        return *result;
    return std::nullopt;
}

std::optional<int> Panel::pickup224(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &d = change.d;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (field.role == Pickup224) {
        auto &slider = tone[key - 2];
        const int old = slider.latch;
        slider.edit(*field.tone, x, d.p);
        auto &clock = m.spec.group ? m.group.toneClock : m.vintage.toneClock;
        clock.move(key - 2, x, old, slider.picked, *field.tone, preset.options.fader);
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::predelay224(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &m = change.m;
    if (preset.info.model == 224 && key == 5 && preset.panel->fields[i].route == Controller) {
        auto &timer = m.spec.group ? m.group.f6 : m.vintage.f6;
        timer.service = preset.options.fader;
        timer.raw = x;
        return RD_OK;
    }
    return std::nullopt;
}

std::optional<int> Panel::levels224(const Change &change) {
    const int i = change.i;
    const int key = change.key;
    const int x = change.x;
    auto &m = change.m;
    const auto &field = spec.fields[i];
    if (field.role == MixerFader) {
        m.vintage.editLevel(key, x);
        return RD_OK;
    }
    if (field.role == MidFader) {
        m.vintage.editMid(x);
        return RD_OK;
    }
    if (field.role == Bass)
        m.vintage.edit(x);
    return std::nullopt;
}
} // namespace rg
