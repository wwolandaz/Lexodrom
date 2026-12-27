#include "state_codec.hpp"
#include <algorithm>
#include <bitset>
#include <string_view>
#include <unordered_set>

namespace lx::codec {
namespace {
// Little-endian LX01. Never use a C++ object representation on the wire.
constexpr uint32_t magic = 0x3130584c, legacy = 0x4c584435;
constexpr size_t maxBytes = 1 << 20;
constexpr int stripIds[] = {Input,     Wet,     LF,       HF,       Output,    Ring,
                            Threshold, Attack,  Release,  CompTh,   CompAtk,   CompRel,
                            External,  MidOnly, AutoGain, SyncNote, Reference, Mute};
static_assert(std::size(stripIds) == Strip);
struct LegacyPreset {
    const char *id;
    int keys[49];
};
constexpr LegacyPreset old[299] = {
#include "legacy.inc"
};
constexpr size_t legacyBytes = 4 * (3 + 18 + 299 * 49 + 1);

struct Reader {
    std::span<const uint8_t> data;
    bool valid = true;
    uint32_t word() {
        if (data.size() < 4) {
            valid = false;
            return 0;
        }
        uint32_t v = 0;
        for (unsigned i = 0; i < 4; ++i)
            v |= uint32_t(data[i]) << (8 * i);
        data = data.subspan(4);
        return v;
    }
    std::string_view id() {
        size_t n = word();
        if (!n || n > 63 || n > data.size()) {
            valid = false;
            return {};
        }
        std::string_view s(reinterpret_cast<const char *>(data.data()), n);
        data = data.subspan(n);
        return s;
    }
};
int findPreset(std::string_view id) {
    for (int p = 0; p < Count; ++p)
        if (id == bank[p].id)
            return p;
    return -1;
}
void assign(State &s, int p, unsigned key, int value) {
    if (p < 0)
        return;
    for (int i = 0; i < bank[p].n; ++i)
        if (unsigned(bank[p].c[i].key) == key) {
            s.values[p][i] = value;
            return;
        }
}
bool readLegacy(Reader &r, State &s) {
    unsigned selected = r.word();
    if (selected >= std::size(old))
        return false;
    s.program = findPreset(old[selected].id);
    s.bypass = int32_t(r.word());
    for (int i = 0; i < 18; ++i)
        s.strip[stripIds[i] - 1] = int32_t(r.word());
    for (auto &entry : old) {
        int p = findPreset(entry.id);
        for (int key : entry.keys) {
            int v = int32_t(r.word());
            if (key < 0)
                p = -1;
            else
                assign(s, p, key, v);
        }
    }
    s.quality = int32_t(r.word());
    return true;
}
bool readCurrent(Reader &r, State &s) {
    r.word(); // Total length already checked.
    s.program = findPreset(r.id());
    s.bypass = int32_t(r.word());
    s.quality = int32_t(r.word());
    auto fields = [&](auto set) {
        std::bitset<256> seen;
        unsigned n = r.word();
        if (n > seen.size())
            return false;
        for (unsigned i = 0; i < n; ++i) {
            auto key = r.word();
            if (key >= seen.size() || seen[key])
                return false;
            seen.set(key);
            set(key, int32_t(r.word()));
        }
        return r.valid;
    };
    if (!fields([&](unsigned k, int v) {
            if (k >= 1 && k <= Strip)
                s.strip[k - 1] = v;
        }))
        return false;
    unsigned count = r.word();
    if (count > 4096)
        return false;
    std::unordered_set<std::string_view> seen;
    for (unsigned i = 0; i < count; ++i) {
        auto id = r.id();
        if (!r.valid || !seen.insert(id).second)
            return false;
        int p = findPreset(id);
        if (!fields([&](unsigned key, int v) { assign(s, p, key, v); }))
            return false;
    }
    return s.program >= 0 && seen.contains(bank[s.program].id);
}
} // namespace
size_t sizeFor(std::span<const uint8_t> header) {
    if (header.size() < HeaderSize)
        return 0;
    Reader r{header};
    auto tag = r.word();
    if (tag == legacy)
        return legacyBytes;
    auto n = r.word();
    return tag == magic && n >= HeaderSize && n <= maxBytes ? n : 0;
}
Bytes encode(const State &s) {
    Bytes out;
    out.reserve(65536);
    auto put = [&](uint32_t x) {
        for (unsigned i = 0; i < 4; ++i)
            out.push_back(uint8_t(x >> (8 * i)));
    };
    auto id = [&](std::string_view key) {
        put(key.size());
        out.insert(out.end(), key.begin(), key.end());
    };
    put(magic);
    put(0);
    id(bank[s.program].id);
    put(s.bypass);
    put(s.quality);
    put(Strip);
    for (int key : stripIds) {
        put(key);
        put(s.strip[key - 1]);
    }
    put(Count);
    for (int p = 0; p < Count; ++p) {
        const auto &preset = bank[p];
        id(preset.id);
        put(preset.n);
        for (int i = 0; i < preset.n; ++i) {
            put(preset.c[i].key);
            put(s.values[p][i]);
        }
    }
    for (unsigned i = 0; i < 4; ++i)
        out[4 + i] = uint8_t(out.size() >> (8 * i));
    return out;
}
bool decode(std::span<const uint8_t> bytes, State &out) {
    if (bytes.empty() || sizeFor(bytes) != bytes.size())
        return false;
    Reader r{bytes};
    State s = Bank{}.save();
    bool ok = r.word() == legacy ? readLegacy(r, s) : readCurrent(r, s);
    if (!ok || !r.valid || !r.data.empty() || !s.valid())
        return false;
    out = s;
    return true;
}
} // namespace lx::codec
