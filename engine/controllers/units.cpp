#include "units.hpp"
#include "ducking.hpp"
#include "tempo_types.hpp"
#include "echo480.hpp"
#include "predelay.hpp"
#include "rt_scale.hpp"
#include "panel_scales.inc"
#include <algorithm>
#include <cmath>
#include <string_view>

namespace lx::units {
namespace {
using namespace std;
struct Reading {
    double value;
    string_view unit = {};
    string_view word = {};
};
Reading mode(string_view word) {
    return {0, {}, word};
}
Reading number(double value, string_view u = {}) {
    return {value, u};
}
Reading ms(double v) {
    return {v, "ms"};
}
Reading sec(double v) {
    return {v, "s"};
}
Reading hz(int v) {
    return {double(v), "Hz"};
}
Reading percent(int v) {
    return {double(v), "%"};
}
Reading level(double v, bool mute) {
    return mute ? Reading{-60, "dB", "OFF"} : number(v, "dB");
}

struct Context {
    const Snapshot &s;
    const Preset &p;
    const Control &c;
    const string_view name;
    Context(const Snapshot &state, int i)
        : s(state), p(bank[s.program]), c(p.c[i]), name(shortName(c.name)) {}
    static string_view shortName(string_view n) {
        n = n.substr(0, n.find(" · "));
        while (n.ends_with(' '))
            n.remove_suffix(1);
        return n;
    }
    int get(int key, int fallback = 0) const {
        for (int i = 0; i < p.n; i++)
            if (p.c[i].key == key)
                return s.ctl[i];
        return fallback;
    }
    const Control *control(int key) const {
        for (int i = 0; i < p.n; i++)
            if (p.c[i].key == key)
                return &p.c[i];
        return nullptr;
    }
    Reading read(int raw) const;
    Reading x224(int v) const;
    Reading pcm(int v) const;
    Reading large(int v) const;
    Reading model300(int v) const;
};
Reading Context::x224(int v) const {
    if (name == "INACTIVE")
        return mode("INACTIVE");
    if (name == "PREDELAY")
        if (auto route = pdl::forId(p.id))
            return ms(route->display(v));
    if (name == "LF DECAY" || name == "MID DECAY") {
        string_view id = p.id;
        auto curve = id == "224-04"   ? cal::room224
                     : id == "224-40" ? cal::small224
                     : id == "224-03" ? cal::plate224
                                      : cal::long224;
        return sec(curve[v / 8] * .1);
    }
    if (name == "CROSSOVER" || name == "TREBLE DECAY" || name == "HF BANDWIDTH")
        return hz(cal::hz224[v / 8]);
    return number(cal::amount224[name == "CHORUS" ? (v / 8) * 2 : v / 4]);
}

// The display rounds decay times to two significant digits, after
// applying a shared size multiplier to the 32 time detents.
Reading Context::pcm(int v) const {
    const int n = v - c.lo;
    if (name == "SIZE")
        return number((71 * (n + (c.lo == 488 ? 5 : 8)) / 10) * .1, "m");
    if (name == "DURATION")
        return ms(120 + 480 * n / 38);
    if (name == "GATE")
        return v == c.hi ? mode("OFF") : ms(n < 56 ? 18 * n : 18 * n / 10 * 10);
    if (name == "PDELAY")
        return ms(n * 2);
    if (name == "DECAY OPT")
        return mode(n ? "ON" : "OFF");
    if (name == "RT MID" || name == "RT LOW" || name == "RTM STOP" || name == "RTL STOP" ||
        name == "REV TIME") {
        if (n == 32)
            return mode("INF");
        auto size = control(3);
        int x = clamp(get(3), size->lo, size->hi) - size->lo;
        int factor = size->lo == 488   ? cal::hall70[x]
                     : size->lo == 491 ? cal::plate70[x]
                                       : cal::chamber70[x];
        int time = factor * cal::ms70[n];
        int precision = time < 1000 ? 10 : time < 10000 ? 100 : 1000;
        return sec(((time + precision / 2) / precision) * precision * .001);
    }
    if (name.ends_with("SLOPE"))
        return percent(4 * (v - 512));
    if (name == "MIX")
        return percent(n);
    if (name == "FX ADJ")
        return number(v - 551, "dB");
    if (name == "RATE")
        return number(n + 64, "BPM");
    if (name.ends_with("MST"))
        return number(v - 512);
    if (name == "CHORUS") {
        constexpr string_view voices[] = {"OFF",    "1 VC S", "2 VC S", "3 VC S", "4 VC S",
                                          "5 VC S", "6 VC S", "1 VC T", "2 VC T", "3 VC T",
                                          "4 VC T", "5 VC T", "6 VC T"};
        return mode(voices[n]);
    }
    if (name == "XOVER" || name.starts_with("HC") || name.ends_with(" HC") || name.ends_with(" LC"))
        return hz(cal::hz70[n + (name == "RT HC" || name.ends_with(" LC") ? 0 : 1)]);
    if (name.ends_with("LVL") || name.ends_with("LEVEL")) {
        constexpr int low[] = {0, -30, -27, -24, -22, -21, -19};
        return level(n <= 6 ? low[n] : n <= 15 ? n - 25 : (n - 35) * .5, !n);
    }
    if (name.ends_with("DLY") || name.ends_with("DELAY")) {
        if (c.lo == 500)
            return number(n, "/24");
        if (n < 98)
            return ms(cal::hundredths70[n] * .01);
        return ms(n < 148 ? n - 48 : n < 198 ? 2 * (n - 98) : n < 248 ? 4 * (n - 148) : 8 * (n - 198));
    }
    if (name.ends_with("PAN"))
        return number(v - 512, "pan");
    if (name.ends_with("FDBK") || name.ends_with("RESN"))
        return percent(c.lo == 462 ? n : v - 512);
    if (name.ends_with("PITCH"))
        return number(v - 462, "note");
    // Soft knob, attack, definition, diffusion and chorusing have
    // unitless front panel scales with different origins.
    return number(n);
}
constexpr int bassTenths[] = {2, 4, 6, 8, 10, 12, 15, 20, 30, 40};
int wanderSamples(int v) {
    return min(10, v) + 2 * clamp(v - 10, 0, 20) + 4 * clamp(v - 30, 0, 20) + 8 * max(0, v - 50);
}
Reading wander(int samples, bool fine) {
    int us = 21 * samples;
    if (us < 10000)
        return number(us, "us");
    return ms(fine ? (us / 100) * .1 : us / 1000);
}
Reading Context::large(int v) const {
    const int hi = c.hi;
    const auto size = control(0);
    const int x = get(0);
    const bool concert = control(2) && control(2)->hi == 61;
    const bool random = size && size->hi == 38;
    const bool amb = size && size->hi == 44;
    const int length = concert  ? 16 + 31 * x / 20
                       : random ? 4 * (x + 1)
                       : amb    ? 4 + 32 * x / 9
                                : 16 + 9 * x / 2;
    const bool independent = !amb && get(concert ? 20 : random ? 19 : 23) >= 10;
    if (name == "SIZE") {
        if (concert)
            return number(10 + 31 * v / 32, "m");
        if (random)
            return number(v + 1, "m");
        if (amb) {
            int scale = 4 + 32 * v / 9;
            return number(scale < 20 ? (scale / 2) * .5 : scale / 4, "m");
        }
        return number((16 + 9 * v / 2) / 4, "m");
    }
    if (name == "RT MID" || name == "RT") {
        if (v == 64)
            return mode("INF");
        int time = rg::rtTime(v);
        if (!independent)
            time = time * length / (concert ? 64 : 160);
        return sec(time / 10 * .01);
    }
    if (name == "SPREAD")
        return number(independent ? v : v * length / 160);
    if (name == "MODE" || name == "DECAY OPT")
        return number(v % 10, v < 10 ? "Reverb" : "Effects");
    if (name == "BASS MULT")
        return number(bassTenths[v] * .1, "x");
    if (name == "MIX")
        return percent(v >= 254 ? 100 : v * 100 / 256);
    if (name == "WANDER") {
        int samples = wanderSamples(v);
        if (amb || random)
            samples = min(samples, 125 * (x + 1) / 4);
        return wander(samples, false);
    }
    if (name == "NUMBER")
        return number(4 * (1 + v));
    if (name == "INP BLEND")
        return v == 0    ? mode("STEREO")
               : v == 32 ? mode("MONO")
               : v == 63 ? mode("REVERSE")
                         : percent(v * 100 / 64);
    if (hi == 1)
        return mode(name.starts_with("SIGNS") ? (v ? "POS" : "NEG") : (v ? "ON" : "OFF"));
    if (hi == 92)
        return v == 92 ? mode("FULL") : hz(v < 44 ? cal::low480[v] : cal::hz480[v - 29]);
    if (hi == 63 && name != "DEPTH") {
        if (name.starts_with("HIGH PASS"))
            return hz(v < 4 ? 0 : cal::hz480[v / 4 * 4]);
        if ((random || amb) && (name == "RT HF CUT" || name == "ROLLOFF"))
            return hz(cal::hz480[max(4, v / 4 * 4)]);
        return v == 63 ? mode("FULL") : hz(cal::hz480[v]);
    }
    if (hi == 23)
        return v == 23 ? mode("10k+") : hz(cal::band480[v]);
    if (hi == 26)
        return level(-.5 * rg::echo480ctl::levelLoss(v), !v);
    if (hi == 12) {
        constexpr int db[] = {0, -24, -18, -15, -12, -10, -8, -6, -4, -3, -2, -1, 0};
        return level(db[v], !v);
    }
    if (hi == 106)
        return level(!v ? 0 : v <= 25 ? cal::quarterDB480[v - 1] * .25 : (v - 106) * .25, !v);
    if (hi == 198)
        return percent(v - 99);
    if (hi == 112)
        return !v ? mode("LEFT") : v == 112 ? mode("RIGHT") : percent(v * 100 / 113);
    if (hi == 49 || hi == 999)
        return number(v, "smp");
    if (hi == 150)
        return number((50 + v) * .01, "x");
    if (hi == 16363)
        return ms(min(hi, v * (50 + get(20)) / 100) * 832 / 100 * .01);
    if (hi >= 1199)
        return ms(v * 832 / 100 * .01);
    if (c.role == ControlRole::TwoMs || name.ends_with("DELAY") || name == "FEEDBACK DLY" ||
        name == "LENGTH")
        return ms(v * 2);
    // SHAPE, SPIN, modulation controls and the two reverb level trims
    // use dimensionless LARC graduations (including the 160 nominal trim).
    return number(v);
}
Reading Context::model300(int v) const {
    const int hi = c.hi;
    const int base = c.key >= 24 && c.key < 48 && control(24) && control(24)->hi == 111 ? 24 : 0;
    const auto size = control(base);
    const int x = get(base);
    const bool pair = size && size->hi == 111;
    const int scale = pair ? 16 + x : 16 + 9 * x / 4;
    const bool linked = name == "RT" || !get(base + 9);
    if (name == "SIZE")
        return number((40 + 360 * v / 64) * .1, "m");
    if (name == "SIZE LINK")
        return mode(v ? "UNLINK" : "LINK");
    if (name == "RT" || name == "RT MID") {
        int t = rg::rtTime(v) + 5;
        return sec((linked ? t * scale / 160 : t) / 10 * .01);
    }
    if (name == "SPREAD")
        return number(linked ? v * scale / 160 : v);
    if (name == "BASS MULT" || name == "BASS RT")
        return number(bassTenths[v] * .1, "x");
    if (name == "HF CUTOFF" || hi == 62)
        return v == 63 ? mode("FLAT") : hz((cal::hz480[v] + 50) / 100 * 100);
    if (name == "TREBLE DECAY" || name == "HF ROLLOFF")
        return hz((cal::hz480[max(4, 4 * v)] + 50) / 100 * 100);
    if (name == "WANDER")
        return wander(wanderSamples(v), true);
    if (name == "RANDOMNESS")
        return percent(v);
    if (hi == 25)
        return level(v == 25 ? 0 : -.5 * rg::echo480ctl::levelLoss(v), !v);
    if (hi == 15) {
        constexpr int tenths[] = {0,   -240, -180, -145, -120, -101, -85, -72,
                                  -60, -50,  -40,  -33,  -25,  -18,  -10, 0};
        return level(tenths[v] * .1, !v);
    }
    if (hi == 30)
        return percent(name.starts_with("FEEDBACK") ? (v - 15) * 4 : (v - 15) * 100 / 16);
    if (hi == 198)
        return percent(v - 99);
    if (hi == 191)
        return number(v);
    if (hi == 127 || hi == 100) {
        if (name.ends_with("PAN") || name == "INPUT BALANCE") {
            if (!v || v == hi)
                return mode(v ? "RIGHT" : "LEFT");
        }
        return percent(v == hi ? 100 : v * 100 / (hi + 1));
    }
    if (name == "LFO RATE")
        return v ? number(v * .04, "Hz") : mode("OFF");
    if (hi == 500 || hi == 1400 || hi == 1000)
        return ms(v * 2);
    // Round once, carrying 0.9996 ms to 1 ms. Rounding only the
    // fractional digits would overflow a three-digit display field.
    if (hi == 1199 || hi == 29999)
        return ms((v * 833 + 5) / 10 * .001);
    if (hi == 479 || hi == 959)
        return ms((v * 208 + 5) / 10 * .001);
    return number(v); // SHAPE, DIFFUSION and SPIN
}
Reading Context::read(int raw) const {
    int v = clamp(raw, c.lo, c.hi);
    switch (p.model) {
    case 0:
        return x224(v);
    case 1:
        return pcm(v);
    case 2:
        return large(v);
    default:
        return model300(v);
    }
}

string decimal(double v) {
    auto n = llround(abs(v) * 1000);
    string str = (v < 0 && n ? "-" : "") + to_string(n / 1000);
    if (n % 1000) {
        str += "." + to_string(1000 + n % 1000).substr(1);
        while (str.back() == '0')
            str.pop_back();
    }
    return str;
}
string display(Reading r, bool editing) {
    if (!r.word.empty())
        return string(r.word);
    if (r.unit == "note") {
        static constexpr string_view names[] = {"C",  "Db", "D",  "Eb", "E",  "F",
                                                "Gb", "G",  "Ab", "A",  "Bb", "B"};
        int n = int(r.value);
        return string(names[n % 12]) + to_string(n / 12);
    }
    if (r.unit == "pan")
        return r.value == 0 ? "CENTER" : decimal(abs(r.value)) + (r.value < 0 ? " LT" : " RT");
    if (r.unit == "Reverb" || r.unit == "Effects")
        return string(r.unit) + " " + decimal(r.value);
    if (r.unit == "Hz" && r.value >= 1000 && !editing)
        return decimal(r.value * .001) + " kHz";
    if (editing || r.unit.empty())
        return decimal(r.value);
    return decimal(r.value) + (r.unit == "%" || r.unit == "/24" || r.unit == "x" ? "" : " ") +
           string(r.unit);
}
string clean(string_view text) {
    string s;
    for (char c : text) {
        if (c == ' ' || c == '\t')
            continue;
        if (c >= 'A' && c <= 'Z')
            c += 32;
        s += c == ',' ? '.' : c;
    }
    return s;
}
optional<double> numeric(string_view &s) {
    bool minus = s.starts_with('-');
    if (minus || s.starts_with('+'))
        s.remove_prefix(1);
    double x = 0, power = 1;
    bool digit = false, dot = false;
    while (!s.empty()) {
        char c = s.front();
        if (c >= '0' && c <= '9') {
            digit = true;
            if (dot) {
                power *= .1;
                x += (c - '0') * power;
            } else
                x = x * 10 + c - '0';
            if (x > 1e8)
                return {};
        } else if (c == '.' && !dot)
            dot = true;
        else
            break;
        s.remove_prefix(1);
    }
    if (!digit)
        return {};
    return minus ? -x : x;
}
optional<double> convert(double x, string_view suffix, string_view unit) {
    if (suffix.empty() || suffix == clean(unit))
        return x;
    if (unit == "ms" || unit == "us" || unit == "s") {
        if (suffix == "sec")
            suffix = "s";
        if (suffix == "msec")
            suffix = "ms";
        if (suffix == "usec")
            suffix = "us";
        if (suffix != "ms" && suffix != "s" && suffix != "us")
            return {};
        auto factor = [](string_view s) { return s == "s" ? 1000000. : s == "ms" ? 1000. : 1.; };
        return x * factor(suffix) / factor(unit);
    }
    if (unit == "Hz" && (suffix == "k" || suffix == "khz"))
        return x * 1000;
    if (unit == "m" && (suffix == "meters" || suffix == "meter"))
        return x;
    if (unit == "smp" && (suffix == "samples" || suffix == "sample"))
        return x;
    if (unit == "pan") {
        if (suffix == "l" || suffix == "lt" || suffix == "left")
            return -abs(x);
        if (suffix == "r" || suffix == "rt" || suffix == "right")
            return abs(x);
    }
    return {};
}
} // namespace

string format(const Snapshot &s, int i, int raw, bool editing) {
    if (unsigned(i) >= unsigned(bank[s.program].n))
        return "-";
    return display(Context(s, i).read(raw), editing);
}
string hostLabel(const Snapshot &s, int i, int raw) {
    if (unsigned(i) >= unsigned(bank[s.program].n))
        return "-";
    Context ctx(s, i);
    if (ctx.name == "INACTIVE")
        return "INACTIVE";
    return string(ctx.name) + " " + format(s, i, raw);
}
double tap(const Snapshot &s, int i, int raw) {
    return Context(s, i).read(raw).value;
}
optional<int> parseGlobal(int id, int current, string_view text) {
    if (unsigned(id) >= Start || text.size() > 192)
        return {};
    const string normalized = clean(text);
    string_view input = normalized;
    const auto &range = spec[id];
    if (id == Program) {
        for (int p = 0; p < Count; ++p)
            if (clean(bank[p].name) == input)
                return p;
        return {};
    }
    if (id == SyncNote) {
        for (int i = 0; i <= range.hi; ++i)
            if (clean(relex::tempo::Choice::names[i]) == input)
                return i;
        return {};
    }
    if (id == Reference) {
        if (input == "auto")
            return 0;
        if (input.starts_with("tap"))
            input.remove_prefix(3);
        if (input.size() == 1 && input[0] >= '0' && input[0] <= '0' + range.hi)
            return input[0] - '0';
        return {};
    }
    if (id >= External) {
        if (input == "on" || input == "1")
            return 1;
        if (input == "off" || input == "0")
            return 0;
        return {};
    }
    if (input == "off" && (id == LF || id == HF || id == Ring))
        return range.initial;
    if (id == Ring) {
        namespace dyn = relex::dynamics;
        const bool duck = input.starts_with("duck");
        const bool comp = input.starts_with("comp");
        if (duck || comp)
            input.remove_prefix(4);
        if (!duck && (input == "inf" || input == "inf:1"))
            return range.hi;
        const bool negative = input.starts_with('-');
        auto x = numeric(input);
        if (!x)
            return {};
        if (!comp && (duck || input == "db" || negative ||
                      (input.empty() && current < dyn::center))) {
            if (!input.empty() && input != "db")
                return {};
            return max(0, dyn::center - int(round(abs(*x))));
        }
        if (*x <= 0 || (!input.empty() && input != ":1"))
            return {};
        return dyn::ratioSlot(*x);
    }
    auto number = numeric(input);
    if (!number)
        return {};
    const auto unit = id == Wet ? "%" : (id == LF || id == HF) ? "Hz"
                      : (id == Attack || id == Release || id == CompAtk || id == CompRel) ? "ms"
                      : "dB";
    auto value = convert(*number, input, unit);
    if (!value)
        return {};
    const double factor = id == Input || id == Output || id == Wet ? 10. : 1.;
    return int(floor(clamp(*value * factor, double(range.lo), double(range.hi)) + .5));
}

optional<int> parse(const Snapshot &s, int i, string_view text) {
    if (unsigned(i) >= unsigned(bank[s.program].n) || text.size() > 192)
        return {};
    Context ctx(s, i);
    auto &c = ctx.c;
    int current = s.ctl[i];
    string str = clean(text);
    string_view input = str;
    const auto prefix = clean(ctx.name);
    if (input.starts_with(prefix) && input.size() > prefix.size())
        input.remove_prefix(prefix.size());
    if (input.empty())
        return {};
    if (input.starts_with('#')) {
        input.remove_prefix(1);
        auto v = numeric(input);
        if (!v || !input.empty() || round(*v) != *v || *v < c.lo || *v > c.hi)
            return {};
        return int(*v);
    }
    auto now = ctx.read(current);
    if (input == clean(display(now, false)) || input == clean(display(now, true)))
        return current;
    if (input == "-inf" || input == "-infdb")
        input = "off";
    if (input == "infinite")
        input = "inf";
    if (input == "centre")
        input = "center";
    if (input == "center" && now.unit == "pan")
        return 512;
    if (input == "l")
        input = "left";
    if (input == "r")
        input = "right";
    // Accept note names with either accidental.
    if (now.unit == "note") {
        static constexpr string_view sharp[] = {"c",  "c#", "d",  "d#", "e",  "f",
                                                "f#", "g",  "g#", "a",  "a#", "b"};
        for (int j = c.lo; j <= c.hi; j++) {
            int n = j - 462;
            if (input == clean(display(ctx.read(j), false)) ||
                input == string(sharp[n % 12]) + to_string(n / 12))
                return j;
        }
        return {};
    }
    if (now.unit == "Reverb" || now.unit == "Effects") {
        for (auto word : {"reverb"sv, "effects"sv}) {
            if (!input.starts_with(word))
                continue;
            input.remove_prefix(word.size());
            if (input.empty())
                return (word == "effects" ? 10 : 0) + current % 10;
            auto n = numeric(input);
            if (!n || !input.empty() || *n < 0 || *n > 9 || int(*n) != *n)
                return {};
            return int(*n) + (word == "effects" ? 10 : 0);
        }
        return {};
    }
    if (input == "full" || input == "fullup") {
        if (ctx.read(c.hi).unit == "dB")
            return c.hi;
    }
    if (input.starts_with('x') && now.unit == "x")
        input.remove_prefix(1);
    string_view suffix = input;
    auto target = numeric(suffix);
    if (suffix.empty() && ctx.name == "WANDER")
        suffix = now.unit;
    if (!target || (ctx.name == "CHORUS" && ctx.p.model == 1) || input == "10k+") {
        for (int j = c.lo; j <= c.hi && j - c.lo <= 512; j++) {
            auto r = ctx.read(j);
            if (!r.word.empty() && clean(r.word) == input)
                return j;
        }
        return {};
    }
    if (ctx.name == "LFO RATE" && *target == 0 && convert(0, suffix, "Hz"))
        return 0;
    if ((ctx.name.ends_with("PAN") || ctx.name == "INPUT BALANCE") && ctx.p.model >= 2 &&
        *target == 100 && (suffix.empty() || suffix == "%"))
        return c.hi;
    if (ctx.name == "MIX" && *target == 100 && (suffix.empty() || suffix == "%"))
        return c.hi;
    // Long delay lines have a monotone scale. Search only the two
    // bracketing detents. Short scales can have nonnumeric end stops.
    int lo = c.lo, hi = c.hi;
    if (hi - lo > 512) {
        auto x = convert(*target, suffix, now.unit);
        if (!x)
            return {};
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (ctx.read(mid).value < *x)
                lo = mid;
            else
                hi = mid;
        }
    }
    optional<int> best;
    double dist = 1e20;
    for (int j = lo; j <= hi; j++) {
        auto r = ctx.read(j);
        if (!r.word.empty())
            continue;
        auto x = convert(*target, suffix, r.unit);
        if (!x)
            continue;
        double delta = abs(*x - r.value);
        if (r.unit == "us")
            delta *= .001;
        if (delta < dist - 1e-9 || (abs(delta - dist) < 1e-9 && j == current)) {
            dist = delta;
            best = j;
        }
    }
    return best;
}
} // namespace lx::units
