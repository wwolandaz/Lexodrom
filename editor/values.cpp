#include "editor.hpp"
#include "predelay.hpp"
#include <cmath>
#include <string_view>
namespace lx {
using namespace std;

string decimal(double v, int digits, bool trim) {
    int scale = digits == 2 ? 100 : digits == 1 ? 10 : 1;
    auto value = llround(abs(v) * scale);
    string out = v < 0 && value ? "-" : "";
    out += to_string(value / scale);
    if (digits) {
        out += '.';
        out += to_string(scale + value % scale).substr(1);
        if (trim) {
            while (out.back() == '0')
                out.pop_back();
            if (out.back() == '.')
                out.pop_back();
        }
    }
    return out;
}
int Editor::value(int k) const {
    if (k == Program)
        return s.program;
    if (k == Bypass)
        return s.bypass;
    return k < Start ? s.mix[k - 1] : s.ctl[k - Start];
}
Spec Editor::range(int k) const {
    if (k < Start)
        return spec[k];
    auto &c = preset().c[k - Start];
    return {c.name, c.lo, c.hi, c.initial};
}
double Editor::fraction(int k, int v) const {
    auto [name, a, b, d] = range(k);
    v = clamp(v, a, b);
    if (a == b)
        return 0;
    int id = baseId(k);
    if (id == LF || id == HF || id == Attack || id == Release)
        return log(double(v) / a) / log(double(b) / a);
    if (id == Wet)
        return log1p(15. * v / b) / log(16.);
    return double(v - a) / (b - a);
}
int Editor::inverse(int k, double f) const {
    auto [name, a, b, d] = range(k);
    f = clamp(f, 0., 1.);
    int id = baseId(k);
    if (id == LF || id == HF || id == Attack || id == Release)
        return lround(a * pow(double(b) / a, f));
    if (id == Wet)
        return lround(b * (pow(16., f) - 1) / 15.);
    return lround(a + (b - a) * f);
}
int Editor::tapFor(int i) const {
    for (int t = 0; t < preset().count; t++) {
        auto a = preset().taps[t];
        if (a.level == i || a.delay == i)
            return t;
    }
    return -1;
}
static double reflection(int t) {
    if (t < 98) {
        int code = (65 * t * (t + 4) + 243) / 384;
        switch (t) {
        case 15:
        case 16:
        case 45:
        case 46:
        case 54:
        case 55:
        case 72:
        case 97:
            ++code;
            break;
        case 85:
        case 88:
            --code;
            break;
        }
        return code * 48. / 1625;
    }
    if (t == 159)
        return 4096 * 48. / 1625;
    int ms = t < 148 ? t - 48 : t < 198 ? 2 * t - 196 : t < 248 ? 4 * t - 592 : 8 * t - 1584;
    int code = (ms * 1625 + (t < 114 ? 0 : t < 248 ? 18 : 16)) / 48;
    switch (t) {
    case 102:
    case 109:
    case 185:
    case 267:
    case 271:
    case 272:
    case 278:
        --code;
        break;
    }
    return code * 48. / 1625;
}
double Editor::tapUnit(int i, int raw) const {
    auto tap = preset().taps[tapFor(i)];
    if (i == tap.delay)
        return preset().model == 1 ? reflection(raw - 400) : 2. * raw;
    if (preset().model == 1) {
        int n = clamp(530 - raw, 0, 35);
        int g = n < 7    ? 31 - (7 * n + 2) / 5
                : n < 16 ? 28 - n
                : n < 21 ? (70 - 2 * n) / 3
                : n < 25 ? 30 - n
                         : (36 - n) / 2;
        return g ? 20 * log10(g / 31.) : -60;
    }
    if (!raw)
        return -60;
    if (preset().model == 3)
        return 20 * log10(raw / 15.);
    return -.5 * (raw <= 2    ? 96 - 12 * (raw - 1)
                  : raw <= 8  ? 84 - 6 * (raw - 2)
                  : raw <= 15 ? 48 - 4 * (raw - 8)
                  : raw <= 24 ? 20 - 2 * (raw - 15)
                              : 26 - raw);
}
int Editor::nearest(int i, double v) const {
    auto c = preset().c[i];
    int best = c.lo;
    double delta = abs(tapUnit(i, best) - v);
    for (int x = c.lo + 1; x <= c.hi; ++x) {
        double diff = abs(tapUnit(i, x) - v);
        if (diff < delta) {
            delta = diff;
            best = x;
        }
    }
    return best;
}
static constexpr int ratios[] = {10, 11, 12, 13, 14, 15, 16,  17,  18,  19,  20,  21,
                                 22, 23, 24, 25, 26, 28, 30,  32,  34,  37,  40,  45,
                                 50, 55, 60, 70, 80, 90, 100, 120, 150, 200, 300, 500};
string Editor::label(int k, bool editing) const {
    int v = value(k);
    auto unit = [&](string text, const char *u) { return editing ? text : text + u; };
    if (k >= Start) {
        int i = k - Start;
        auto c = preset().c[i];
        int x = clamp(v, c.lo, c.hi);
        if (i == 5)
            if (auto p = pdl::forId(preset().id))
                return unit(decimal(p->display(x)), " ms");
        int t = tapFor(i);
        if (t >= 0) {
            double f = tapUnit(i, x);
            if (preset().taps[t].delay == i)
                return unit(decimal(f), " ms");
            return f <= -60 ? "OFF" : unit(decimal(f), " dB");
        }
        if (c.role == ControlRole::Mix) {
            if (preset().model == 1)
                return unit(to_string(x - 462), "%");
            if (preset().model == 2)
                return unit(to_string(lround(100. * x / 255)), "%");
        }
        return to_string(v);
    }
    switch (baseId(k)) {
    case Ring:
        if (v < 36)
            return unit(to_string(v - 36), " dB");
        if (v == 36)
            return "OFF";
        return unit(v == 72 ? "INF" : decimal(ratios[v - 36] / 10.), ":1");
    case LF:
    case HF:
        if (v == spec[k].initial)
            return "OFF";
        if (v >= 1000 && !editing)
            return decimal(v / 1000., 2) + " kHz";
        return unit(to_string(v), " Hz");
    case Attack:
    case Release:
        if (v >= 1000 && !editing)
            return decimal(v / 1000., 2) + " s";
        return unit(to_string(v), " ms");
    case Threshold:
        return unit(to_string(v), " dB");
    default:
        return unit(decimal(v / 10.), k == Wet ? "%" : " dB");
    }
}
optional<int> Editor::parse(int k, string text) const {
    for (auto &c : text) {
        if (c == ',')
            c = '.';
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    }
    string_view a = text;
    while (a.starts_with(' '))
        a.remove_prefix(1);
    while (a.ends_with(' '))
        a.remove_suffix(1);
    bool raw = k >= Start && a.starts_with('#');
    if (raw)
        a.remove_prefix(1);
    int id = baseId(k);
    if (!raw) {
        if (a == "off" && (id == LF || id == HF || id == Ring))
            return spec[k].initial;
        if (id == Ring && (a == "inf" || a == "inf:1"))
            return 72;
        if (k >= Start) {
            int t = tapFor(k - Start);
            if (t >= 0 && preset().taps[t].level == k - Start && (a == "off" || a == "-inf"))
                return range(k).lo;
        }
    }
    bool negative = a.starts_with('-');
    if (negative || a.starts_with('+'))
        a.remove_prefix(1);
    double x = 0, factor = 1;
    bool digits = false, dot = false;
    while (!a.empty()) {
        char ch = a.front();
        if (ch == '.' && !dot)
            dot = true;
        else if (ch >= '0' && ch <= '9') {
            digits = true;
            if (dot) {
                factor *= .1;
                x += (ch - '0') * factor;
            } else
                x = x * 10 + (ch - '0');
        } else
            break;
        a.remove_prefix(1);
    }
    if (!digits || x > 1e8)
        return {};
    if (negative)
        x = -x;
    string_view u = a;
    while (u.starts_with(' '))
        u.remove_prefix(1);
    string_view expected;
    if (!raw) {
        if (k >= Start) {
            int i = k - Start, t = tapFor(i);
            auto route = i == 5 ? pdl::forId(preset().id) : nullptr;
            if (route || t >= 0) {
                bool time = route || preset().taps[t].delay == i;
                expected = time ? "ms" : "db";
                if (time && u == "s") {
                    x *= 1000;
                    u = "ms";
                }
                if (route)
                    x = clamp((x - route->baseMs) * 34 / route->stride, 0., double(route->stop));
                else
                    x = nearest(i, x);
            } else if (preset().c[i].role == ControlRole::Mix &&
                       (preset().model == 1 || preset().model == 2)) {
                expected = "%";
                x = preset().model == 1 ? 462 + x : 255 * x / 100;
            }
        } else if (id == Ring) {
            if (u != ":1" && (value(k) < 36 || u == "db" || negative)) {
                expected = "db";
                x = 36 - round(abs(x));
            } else {
                if (x <= 0 || (!u.empty() && u != ":1"))
                    return {};
                for (int j = 0; j < 35; j++)
                    if (x * 20 < ratios[j] + ratios[j + 1])
                        return 36 + j;
                return 71;
            }
        } else if (id == LF || id == HF) {
            expected = "hz";
            if (u == "k" || u == "khz") {
                u = "hz";
                x *= 1000;
            }
        } else if (id == Attack || id == Release) {
            expected = "ms";
            if (u == "s") {
                u = "ms";
                x *= 1000;
            }
        } else {
            expected = id == Wet ? "%" : "db";
            if (id != Threshold)
                x *= 10;
        }
    }
    if (!u.empty() && u != expected)
        return {};
    auto r = range(k);
    return int(floor(clamp(x, double(r.lo), double(r.hi)) + .5));
}
} // namespace lx
