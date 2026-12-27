#include "core.hpp"
#include <string_view>

namespace lx {
constexpr Preset bank[Count] = {
#include "programs.inc"
};

static_assert(
    [] {
        for (auto &preset : bank) {
            if (!preset.id || !preset.name || !preset.title || !preset.number || preset.n < 1 ||
                preset.n > Slots || preset.count < 0 || preset.count > 6)
                return false;
            for (int i = 0; i < preset.n; ++i)
                if (!preset.c[i].name || preset.c[i].lo > preset.c[i].hi)
                    return false;
            bool keys[256]{};
            for (int i = 0; i < preset.n; ++i) {
                unsigned k = preset.c[i].key;
                if (k >= 256 || keys[k])
                    return false;
                keys[k] = true;
            }
            if ((preset.primary == SyncRoute::Bpm && !keys[20]) ||
                (preset.primary == SyncRoute::Split && !keys[17]) ||
                (preset.secondary != SyncRoute::Send &&
                 (preset.secondary != SyncRoute::Split || !keys[41])))
                return false;
            for (int i = 0; i < preset.count; ++i) {
                const auto &tap = preset.taps[i];
                if (unsigned(tap.level) >= unsigned(preset.n) ||
                    unsigned(tap.delay) >= unsigned(preset.n) || tap.level == tap.delay)
                    return false;
            }
        }
        return std::string_view(bank[Default].id) == "480-2";
    }(),
    "Invalid preset bank, default program or tap assignments");
} // namespace lx
