#pragma once
#include "motion.hpp"
namespace rg {
struct Filter70 {
    static constexpr Binding chamberCut[] = {
        {923, 922, 929, 935, 941, 930, 936, 942, -1, -1},
        {961, 960, 963, 967, 973, 964, 968, 974, -1, -1},
        {1838, 1837, 1842, 1846, 1852, 1843, 1847, 1853, -1, -1},
        {1870, 1869, 1873, 1877, 1883, 1874, 1878, 1884, -1, -1},
    };
    static constexpr Binding chamberDiffusion[] = {
        {59, 58, 61, 63, 67, 62, 64, 68, 70, 70},
        {75, 74, 78, 83, 89, 79, 84, 90, 96, 107},
        {111, 110, 115, 122, 128, 116, 123, 129, 135, 143},
        {147, 146, 151, 156, 162, 152, 157, 163, 169, 181},
        {1063, 1062, 1067, 1073, 1079, 1068, 1074, 1080, 1086, 1095},
        {1099, 1098, 1103, 1108, 1114, 1104, 1109, 1115, 1121, 1133},
        {1137, 1136, 1141, 1148, 1154, 1142, 1149, 1155, 1161, 1169},
        {1173, 1172, 1177, 1182, 1188, 1178, 1183, 1189, 1195, 1207},
    };
    static constexpr Binding plateCut[] = {
        {881, 880, 885, 893, 899, 886, 894, 900, -1, -1},
        {918, 917, 923, 929, 935, 924, 930, 936, -1, -1},
        {1851, 1850, 1855, 1859, 1865, 1856, 1860, 1866, -1, -1},
        {1883, 1882, 1886, 1894, 1900, 1887, 1895, 1901, -1, -1},
    };
    static constexpr Binding plateDiffusion[] = {
        {59, 58, 61, 65, 69, 62, 66, 70, 72, 72},
        {77, 76, 80, 85, 91, 81, 86, 92, 98, 109},
        {113, 112, 117, 123, 129, 118, 124, 130, 136, 144},
        {148, 147, 152, 157, 163, 153, 158, 164, 170, 182},
        {186, 185, 190, 196, 202, 191, 197, 203, 209, 217},
        {221, 220, 225, 230, 236, 226, 231, 237, 243, 255},
        {1026, 1025, 1030, 1036, 1042, 1031, 1037, 1043, 1049, 1058},
        {1062, 1061, 1066, 1071, 1077, 1067, 1072, 1078, 1084, 1096},
        {1100, 1099, 1104, 1110, 1116, 1105, 1111, 1117, 1123, 1131},
        {1135, 1134, 1139, 1144, 1150, 1140, 1145, 1151, 1157, 1169},
        {1173, 1172, 1177, 1183, 1189, 1178, 1184, 1190, 1196, 1204},
        {1208, 1207, 1212, 1217, 1223, 1213, 1218, 1224, 1230, 1242},
    };
    // Both channels use the same sequence of opposite-sign pairs.
    static constexpr int diffusionRatio(bool plate, int lane) {
        return 6 - (lane / 2) % (plate ? 3 : 2);
    }
    static constexpr int diffusionRaw(bool plate, int percent, int lane) {
        // Quantize the encoder before scaling each pair. The clock
        // needs the unclipped value even when the gain saturates.
        return (59 * percent / 92) * diffusionRatio(plate, lane) / 8;
    }
    static void lane(int *p, bool plate, int key, int x, int i) {
        if (key == 6) {
            const auto *cut = plate ? plateCut : chamberCut;
            cut[i].write(p, i % 2 ? 1 + x : 31 - x, 1);
        } else {
            const auto *diff = plate ? plateDiffusion : chamberDiffusion;
            diff[i].write(p, std::min(26, diffusionRaw(plate, x, i)), i % 2 ? 1 : -1);
        }
    }
    static void set(int *p, bool plate, int key, int x) {
        const int count = key == 6 ? 4 : plate ? 12 : 8;
        for (int i = 0; i < count; ++i)
            lane(p, plate, key, x, i);
    }
};
} // namespace rg
