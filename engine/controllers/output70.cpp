#include "output70.h"
#include "transport.hpp"
#include "motion70_api.hpp"
#include "attenuation.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <new>
#include <cstring>
struct rd70_unit {
    std::unique_ptr<rd_engine, decltype(&rd_destroy)> dsp{nullptr, rd_destroy};
    int mix = 0, fx = 0;
    rd70_levels level{};
};
static float amplitude(int code) {
    return code == 255 ? 0.f : std::pow(10.f, (30 - code) * .02f);
}
int rd70_output_levels(int mix, int fx, rd70_levels *out) {
    if (!out || mix < 462 || mix > 562 || fx < 461 || fx > 563)
        return RD_INVALID;
    const int amount = mix - 462, db = fx - 551;
    int wet = attenuation(amount, db), dry = attenuation(100 - amount, 0);
    *out = {wet, dry, amplitude(wet), amplitude(dry)};
    return RD_OK;
}
int rd70_mix_block(const rd70_levels *level, const int32_t *mono, const int32_t *raw, float *out,
                   size_t n) {
    if (!level || (n && (!mono || !raw || !out)))
        return RD_INVALID;
    for (size_t j = 0; j < n; ++j) {
        float dry = mono[j] * (1.f / 32768) * level->dry;
        for (int ch = 0; ch < 2; ++ch)
            out[2 * j + ch] = std::fma(raw[2 * j + ch] * (1.f / 131072), level->wet, dry);
    }
    return RD_OK;
}
static bool factoryLevels(rd70_unit &u) {
    return !rd_position(u.dsp.get(), 0, &u.mix) && !rd_position(u.dsp.get(), 1, &u.fx) &&
           !rd70_output_levels(u.mix, u.fx, &u.level);
}
void lx::resetProgram(rd70_unit *u) {
    resetProgram(u->dsp.get());
    factoryLevels(*u);
    rg::selectFactory70(u->dsp.get());
}
rd70_unit *rd70_create(const char *id) {
    if (!id || std::strncmp(id, "70-", 3))
        return nullptr;
    std::unique_ptr<rd70_unit> u(new (std::nothrow) rd70_unit);
    if (!u)
        return nullptr;
    u->dsp.reset(rd_create(id));
    if (!u->dsp || !factoryLevels(*u))
        return nullptr;
    return u.release();
}
rd70_unit *rd70_create_factory(const char *id) {
    auto *u = rd70_create(id);
    if (u)
        rg::selectFactory70(u->dsp.get());
    return u;
}
int rd70_gesture(rd70_unit *u, int key, int value) {
    int result = rd70_set(u, key, value);
    if (result == RD_OK)
        rg::chargeGesture70(u->dsp.get(), key);
    return result;
}
void rd70_destroy(rd70_unit *u) {
    delete u;
}
int rd70_position(const rd70_unit *u, int k, int *value) {
    if (!u || !value)
        return RD_INVALID;
    if (k != 0 && k != 1)
        return rd_position(u->dsp.get(), k, value);
    *value = k ? u->fx : u->mix;
    return RD_OK;
}
int rd70_set(rd70_unit *u, int k, int v) {
    if (!u)
        return RD_INVALID;
    if (k != 0 && k != 1)
        return rd_set(u->dsp.get(), k, v);
    if (rd70_output_levels(k ? u->mix : v, k ? v : u->fx, &u->level))
        return RD_INVALID;
    (k ? u->fx : u->mix) = v;
    return RD_OK;
}
int rd70_render(rd70_unit *u, const int32_t *in, float *out, size_t n) {
    if (!u || (n && (!in || !out)))
        return RD_INVALID;
    int32_t raw[512];
    while (n) {
        size_t count = std::min<size_t>(n, 256);
        int rc = rd_render_full(u->dsp.get(), in, raw, count);
        if (rc)
            return rc;
        rd70_mix_block(&u->level, in, raw, out, count);
        in += count;
        out += 2 * count;
        n -= count;
    }
    return RD_OK;
}

bool lx_overload(const rd_engine *) noexcept;
bool lx_overload70(const rd70_unit *unit) noexcept {
    return lx_overload(unit->dsp.get());
}
