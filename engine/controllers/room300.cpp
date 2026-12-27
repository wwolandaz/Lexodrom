#include "room300.hpp"
#include <initializer_list>
#include <algorithm>
#include <cmath>
#include "decay300.hpp"

namespace rg {
namespace {
struct Tap {
    int edge, length;
};
struct Network {
    int *p;
    int factor;
    int length(int nominal) const { return factor * nominal / 16; }
    void bank(int origin, std::initializer_list<Tap> taps) const {
        for (auto t : taps)
            p[t.edge] = origin + length(t.length);
    }
};
} // namespace
void Room300::plateDecay(int *p, int size, int rt, int bass, bool linked) {
    const auto g = Decay300::loop(Decay300::Network::Plate, scale(size), rt, bass, linked);
    p[129] = -g.mid;
    p[132] = p[163] = p[198] = p[246] = p[279] = g.mid;
    p[226] = p[305] = g.low;
}
void Room300::decay(int *p, int size, int rt, int bass, bool linked) {
    const auto g = Decay300::loop(Decay300::Network::Hall, scale(size), rt, bass, linked);
    p[108] = p[165] = p[168] = p[311] = p[314] = g.mid;
    p[105] = -p[108];
    p[179] = p[181] = g.low;
}

void Room300::hall(int *p, int size, int spread, int predelay, bool linked) {
    const Network n{p, scale(size)};
    n.bank(100, {{26, 45}, {27, 39}});
    n.bank(700, {{44, 74}, {45, 61}});
    // Each diffuser is truncated separately before the two paths join.
    p[58] = 58000 + n.length(45) + n.length(74);
    p[60] = 58000 + n.length(39) + n.length(61);
    n.bank(2000, {{84, 129},
                  {85, 117},
                  {110, 129},
                  {112, 117},
                  {162, 850},
                  {163, 972},
                  {164, 850},
                  {167, 972},
                  {272, 944},
                  {277, 744}});
    n.bank(12000, {{102, 850},
                   {103, 850},
                   {104, 850},
                   {107, 850},
                   {192, 228},
                   {193, 226},
                   {216, 228},
                   {218, 226},
                   {241, 77},
                   {245, 477},
                   {248, 784},
                   {254, 833},
                   {281, 218},
                   {284, 616}});
    n.bank(22000, {{252, 243},
                   {256, 605},
                   {258, 271},
                   {261, 639},
                   {288, 11},
                   {290, 77},
                   {292, 460},
                   {294, 428},
                   {296, 728},
                   {298, 752},
                   {308, 728},
                   {309, 850},
                   {310, 728},
                   {313, 850}});

    // The link switches SPREAD to an absolute coordinate. Dividing the
    // coordinate first preserves the common plateaus across all seven taps.
    const int width = 28 + (linked ? spread : spread * n.factor / 160);
    const int start = 60001 + 96 * predelay;
    p[118] = p[304] = p[306] = start;
    constexpr Tap early[] = {{64, 2390}, {65, 4497},  {74, 16444}, {76, 20736},
                             {120, 878}, {182, 8154}, {184, 13488}};
    for (auto t : early)
        p[t.edge] = start + width * t.length / 284;
}

void Room300::ambience(int *p, int size, int predelay, bool resized) {
    const Network n{p, scale(size)};
    p[12] = p[13] = 75001 + 4 * predelay;
    n.bank(73000, {{22, 39}, {23, 45}});
    n.bank(74000, {{40, 61}, {41, 74}});
    p[54] = 70000 + n.length(39) + n.length(61);
    p[56] = 70000 + n.length(45) + n.length(74);
    // A completed size change opens the two input gains beyond recall.
    if (resized)
        p[58] = p[59] = 15;
    n.bank(1560, {{88, 828},   {90, 753},   {92, 848},   {94, 783},   {96, 903},   {98, 803},
                  {100, 990},  {102, 861},  {104, 1042}, {106, 972},  {108, 1417}, {110, 1025},
                  {136, 1061}, {138, 1017}, {140, 1178}, {142, 1084}, {144, 1193}, {146, 1199},
                  {148, 1238}, {150, 1260}, {152, 1278}, {154, 1298}, {157, 1318}});
    n.bank(23140,
           {{165, 227},  {168, 642},  {170, 255},  {172, 904},  {174, 596},  {176, 1318}, {178, 968},
            {180, 1651}, {182, 1343}, {184, 2014}, {186, 1671}, {188, 2180}, {190, 2047}, {195, 2373},
            {207, 75},   {210, 451},  {212, 77},   {214, 829},  {216, 426},  {218, 1172}, {220, 718},
            {222, 1477}, {224, 1087}, {226, 1775}, {228, 1455}, {230, 2161}, {232, 1882}, {234, 2593},
            {236, 2169}, {239, 2480}, {247, 2619}, {251, 2619}, {254, 2619}, {257, 2619}});
    n.bank(60000, {{276, 696}, {279, 696}, {282, 696}, {283, 696}});
}
} // namespace rg

namespace rg {
void Room300::plate(int *p, int size, int spread, int predelay, bool linked) {
    const Network n{p, scale(size)};
    n.bank(100, {{38, 13}, {39, 8}});
    n.bank(700, {{52, 23}, {53, 27}});
    n.bank(1500, {{66, 35}, {67, 46}});
    p[80] = 58000 + n.length(13) + n.length(23) + n.length(35);
    p[82] = 58000 + n.length(8) + n.length(27) + n.length(46);
    n.bank(2000, {{110, 111}, {111, 122}, {127, 973}, {131, 973}, {134, 111}, {136, 122}, {160, 850},
                  {162, 850}, {173, 100}, {177, 429}, {180, 706}, {184, 963}, {206, 287}, {208, 532},
                  {212, 808}, {228, 304}, {232, 544}, {234, 832}, {263, 158}, {266, 430}, {269, 703}});
    n.bank(12000, {{126, 850}, {128, 850}, {147, 441}, {168, 441}, {179, 232}, {186, 276}, {192, 546},
                   {195, 834}, {201, 232}, {215, 164}, {219, 422}, {222, 699}, {240, 262}, {243, 567},
                   {248, 840}, {273, 117}, {275, 849}, {276, 408}, {278, 849}, {281, 717}});
    n.bank(22000, {{146, 389},
                   {166, 389},
                   {194, 850},
                   {197, 850},
                   {227, 122},
                   {242, 850},
                   {245, 850},
                   {250, 122},
                   {253, 295},
                   {256, 580},
                   {283, 118},
                   {287, 426},
                   {289, 714}});
    const int width = 28 + (linked ? spread : spread * n.factor / 160);
    const int start = 60001 + 96 * predelay;
    p[142] = p[271] = p[298] = start;
    constexpr Tap early[] = {{96, 2390},   {97, 4497}, {106, 16444},
                             {108, 20736}, {144, 878}, {175, 8154}};
    for (auto t : early)
        p[t.edge] = start + width * t.length / 284;
}
} // namespace rg
