#include "state_codec.hpp"
#include <algorithm>
#include <cstdio>
using namespace lx;
using namespace lx::codec;
#define CHECK(expr)                                                                                    \
    do {                                                                                               \
        if (!(expr)) {                                                                                 \
            std::fprintf(stderr, "failed at %d: %s\n", __LINE__, #expr);                               \
            return 1;                                                                                  \
        }                                                                                              \
    } while (false)

int main() {
    Bank b;
    State s = b.save(), out;
    s.program = 2;
    s.quality = 2;
    s.bypass = 1;
    for (int p = 0; p < Count; ++p)
        for (int i = 0; i < bank[p].n; ++i)
            s.values[p][i] = i % 2 ? bank[p].c[i].lo : bank[p].c[i].hi;
    auto data = encode(s);
    CHECK(decode(data, out) && out == s && encode(out) == data);
    auto reject = [&](auto bytes) { return !decode(bytes, out) && out == s; };
    CHECK(!decode({}, out));
    for (size_t n : {0u, 1u, 4u, 7u, 8u, 256u})
        CHECK(!decode({data.data(), n}, out));
    auto bad = data;
    bad.pop_back();
    CHECK(reject(bad));
    bad = data;
    bad[3] = '2';
    CHECK(reject(bad));
    bad = data;
    bad[7] = 127;
    CHECK(!sizeFor(bad) && reject(bad));
    bad = data;
    bad[12] = '?';
    CHECK(reject(bad));
    const size_t activeEnd = 12 + data[8];
    bad = data;
    bad[activeEnd] = 2;
    CHECK(reject(bad));
    bad = data;
    bad[activeEnd + 4] = 255;
    CHECK(reject(bad));
    const size_t first = activeEnd + 12 + 8 * Strip + 4;
    const size_t key = first + 8 + data[first];
    bad = data;
    bad[key + 8] = bad[key];
    CHECK(reject(bad));
    bad = data;
    bad[key + 7] = 127;
    CHECK(reject(bad));
    bad = data;
    std::swap_ranges(bad.begin() + key, bad.begin() + key + 8, bad.begin() + key + 8);
    CHECK(decode(bad, out) && out == s);
    size_t second = key + 8 * data[key - 4];
    size_t nextKey = second + 8 + data[second];
    std::rotate(bad.begin() + first, bad.begin() + second,
                bad.begin() + nextKey + 8 * data[nextKey - 4]);
    CHECK(decode(bad, out) && out == s);
    Bytes old;
    auto put = [&](uint32_t value) {
        for (int j = 0; j < 4; ++j)
            old.push_back(value >> (8 * j));
    };
    put(0x4c584435);
    put(s.program);
    put(s.bypass);
    for (int v : s.strip)
        put(v);
    for (auto &row : s.values)
        for (int v : row)
            put(v);
    put(s.quality);
    CHECK(old.size() == 58692 && decode(old, out) && out == s);
    old[4] = 255;
    old[5] = 255;
    CHECK(reject(old));
    std::printf(
        "state %zu bytes, 299 presets, legacy migration, reordered records, invalid inputs OK\n",
        data.size());
}
