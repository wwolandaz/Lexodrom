#include "editor.hpp"
#include "units.hpp"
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
    if (synced(k))
        return resolved.ctl[k - Start];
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
double Editor::tapUnit(int i, int raw) const {
    return units::tap(s, i, raw);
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
    if (synced(k))
        return decimal(timing.ms) + (editing ? "" : " ms");
    int v = value(k);
    auto unit = [&](string text, const char *u) { return editing ? text : text + u; };
    if (k >= Start)
        return units::format(s, k - Start, v, editing);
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
    if (k >= Start)
        return units::parse(s, k - Start, text);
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
    int id = baseId(k);
    if (a == "off" && (id == LF || id == HF || id == Ring))
        return spec[k].initial;
    if (id == Ring && (a == "inf" || a == "inf:1"))
        return 72;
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
    if (id == Ring) {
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
    if (!u.empty() && u != expected)
        return {};
    auto r = range(k);
    return int(floor(clamp(x, double(r.lo), double(r.hi)) + .5));
}
} // namespace lx
