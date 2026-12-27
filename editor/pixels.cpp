#include "pixels.hpp"
#include <algorithm>
#include <cmath>

namespace relex {
namespace {
struct Glyph {
    unsigned offset;
    int w, h, left, top, advance;
};
#include "relex_editor_font.inc"

unsigned glyphNumber(unsigned code) {
    if (code >= 32 && code <= 126)
        return code - 32;
    switch (code) {
    case 0x2212:
        return 95;
    case 0x2192:
        return 96;
    case 0xd7:
        return 97;
    case 0xb7:
        return 98;
    case 0x2026:
        return 99;
    default:
        return '?' - ' ';
    }
}

std::vector<unsigned> glyphNumbers(const std::string &value) {
    std::vector<unsigned> chars;
    chars.reserve(value.size());
    for (size_t off = 0; off < value.size();) {
        unsigned cp = static_cast<unsigned char>(value[off++]);
        int tail = 0;
        if (cp >= 0xf0 && cp < 0xf8) {
            cp &= 7;
            tail = 3;
        } else if (cp >= 0xe0 && cp < 0xf0) {
            cp &= 15;
            tail = 2;
        } else if (cp >= 0xc0 && cp < 0xe0) {
            cp &= 31;
            tail = 1;
        }
        while (tail && off < value.size()) {
            const auto cont = static_cast<unsigned char>(value[off]);
            if ((cont & 0xc0) != 0x80)
                break;
            cp = (cp << 6) | (cont & 63);
            ++off;
            --tail;
        }
        chars.push_back(glyphNumber(cp));
    }
    return chars;
}

const auto &glyphBitmap(unsigned index) {
    static const auto all = [] {
        std::array<std::vector<uint8_t>, 2 * glyphCount> masks;
        for (unsigned i = 0; i < masks.size(); ++i) {
            const auto &g = glyphs[i];
            auto &mask = masks[i];
            const auto count = size_t(g.w * g.h);
            mask.reserve(count);
            for (unsigned at = g.offset; mask.size() < count; ++at) {
                const unsigned run = glyphRuns[at];
                mask.insert(mask.end(), (run & 15) + 1, uint8_t((run >> 4) * 17));
            }
        }
        return masks;
    }();
    return all[index];
}
} // namespace

EditorPixels::EditorPixels() : pixels(pixelWidth * pixelHeight) {}

void EditorPixels::blend(int x, int y, uint32_t color, unsigned alpha) {
    if (!alpha || x < 0 || y < 0 || x >= pixelWidth || y >= pixelHeight)
        return;
    auto &pixel = pixels[y * pixelWidth + x];
    if (alpha >= 255) {
        pixel = 0xff000000 | color;
        return;
    }
    unsigned dest = 0xff000000;
    for (int shift = 0; shift < 24; shift += 8) {
        const auto fg = (color >> shift) & 255u, bg = (pixel >> shift) & 255u;
        dest |= ((fg * alpha + bg * (255 - alpha) + 127) / 255) << shift;
    }
    pixel = dest;
}

void EditorPixels::fill(EditorRect r, uint32_t color, int radius) {
    if (r.w <= 0 || r.h <= 0)
        return;
    r = {r.x * scale, r.y * scale, r.w * scale, r.h * scale};
    radius = std::clamp(radius * scale, 0, std::min(r.w, r.h) / 2);
    const int left = std::clamp(r.x, 0, pixelWidth), top = std::clamp(r.y, 0, pixelHeight);
    const int right = std::clamp(r.x + r.w, 0, pixelWidth),
              bottom = std::clamp(r.y + r.h, 0, pixelHeight);
    const int l = r.x + radius, t = r.y + radius, b = r.y + r.h - radius, d = r.x + r.w - radius;
    for (int y = top; y < bottom; ++y) {
        const bool corner = radius && (y < t || y >= b);
        const int start = corner ? std::clamp(l, left, right) : left;
        const int end = corner ? std::clamp(d, start, right) : right;
        std::fill(pixels.begin() + y * pixelWidth + start, pixels.begin() + y * pixelWidth + end,
                  0xff000000 | color);
        if (!corner)
            continue;
        const int dy = std::max(t - y - 1, y - b);
        for (int x = left; x < right; ++x) {
            if (x >= start && x < end) {
                x = end - 1;
                continue;
            }
            const int dx = std::max(l - x - 1, x - d);
            const int sq = (2 * dx + 1) * (2 * dx + 1) + (2 * dy + 1) * (2 * dy + 1);
            const int margin = radius * radius * 4 - sq;
            if (margin >= 4 * radius)
                blend(x, y, color, 255);
            else if (margin > -4 * radius)
                blend(x, y, color, unsigned((margin + 4 * radius) * 255 / (8 * radius)));
        }
    }
}

void EditorPixels::line(int x, int y, int toX, int toY, uint32_t color, int width) {
    x *= scale;
    y *= scale;
    toX *= scale;
    toY *= scale;
    const int radius = width * scale / 2;
    const int dx = toX - x, dy = toY - y, length = dx * dx + dy * dy;
    for (int row = std::min(y, toY) - radius; row <= std::max(y, toY) + radius; ++row) {
        for (int col = std::min(x, toX) - radius; col <= std::max(x, toX) + radius; ++col) {
            const int dot = (col - x) * dx + (row - y) * dy;
            const int along = std::clamp(dot, 0, length);
            const int divisor = std::max(1, length);
            const int64_t rx = int64_t(col - x) * divisor - int64_t(dx) * along;
            const int64_t ry = int64_t(row - y) * divisor - int64_t(dy) * along;
            const int64_t distance = rx * rx + ry * ry;
            const int64_t edge = int64_t(divisor) * divisor;
            const int64_t margin = radius * radius * edge - distance;
            if (margin >= radius * edge)
                blend(col, row, color, 255);
            else if (margin > -radius * edge)
                blend(col, row, color, unsigned((margin + radius * edge) * 255 / (2 * radius * edge)));
        }
    }
}

// Angles run clockwise from noon. Evaluate only the narrow circle band.
void EditorPixels::arc(int x, int y, float radius, float start, float end, uint32_t color,
                       float thickness) {
    if (end <= start)
        return;
    x *= scale;
    y *= scale;
    radius *= scale;
    const float half = thickness * scale * .5f;
    const int extent = int(std::ceil(radius + half + 1));
    const float inner = (radius - half - 1) * (radius - half - 1);
    for (int j = -extent; j < extent; ++j)
        for (int i = -extent; i < extent; ++i) {
            const float dx = i + .5f, dy = j + .5f, d2 = dx * dx + dy * dy;
            if (d2 < inner || d2 > extent * extent)
                continue;
            const float alpha = half + .5f - std::abs(std::sqrt(d2) - radius);
            if (alpha <= 0)
                continue;
            const float angle = std::atan2(dx, -dy);
            if (angle >= start && angle <= end)
                blend(x + i, y + j, color, unsigned(255 * std::min(1.f, alpha)));
        }
}

void EditorPixels::text(EditorRect r, const std::string &value, uint32_t color, int size, bool bold,
                        int align) {
    if (value.empty() || r.w <= 0)
        return;
    auto chars = glyphNumbers(value);
    const unsigned weight = bold ? glyphCount : 0;
    const unsigned ellipsis = glyphNumber(0x2026);
    size *= scale;
    const auto advance = [&](unsigned code) { return glyphs[weight + code].advance * size / 28; };
    const int available = r.w * scale * 256;
    int length = 0;
    for (const auto ch : chars)
        length += advance(ch);
    if (length > available) {
        while (!chars.empty() && length + advance(ellipsis) > available) {
            length -= advance(chars.back());
            chars.pop_back();
        }
        if (advance(ellipsis) > available)
            return;
        chars.push_back(ellipsis);
        length += advance(ellipsis);
    }
    const int baseline = (r.y * scale + r.h * scale / 2) + size * 5 / 14;
    int pen = r.x * scale * 256 + (align == 1   ? (available - length) / 2
                                   : align == 2 ? available - length
                                                : 0);
    for (const auto ch : chars) {
        const auto i = weight + ch;
        const auto &g = glyphs[i];
        const auto &mask = glyphBitmap(i);
        const int origin = pen / 256 + g.left * size / 28, top = baseline + g.top * size / 28;
        const int w = (g.w * size + 27) / 28, h = (g.h * size + 27) / 28;
        // Sample the same bitmap with integer bilinear interpolation on all hosts.
        const auto alpha = [&](int x, int y) {
            return x < 0 || y < 0 || x >= g.w || y >= g.h ? 0u : unsigned(mask[y * g.w + x]);
        };
        for (int y = 0; y < h; ++y) {
            const int sy = ((2 * y + 1) * 28 * 128) / size - 128;
            const int iy = sy >= 0 ? sy / 256 : -1;
            const unsigned fy = unsigned(sy - iy * 256);
            for (int x = 0; x < w; ++x) {
                if (origin + x < r.x * scale || origin + x >= (r.x + r.w) * scale)
                    continue;
                const int sx = ((2 * x + 1) * 28 * 128) / size - 128;
                const int ix = sx >= 0 ? sx / 256 : -1;
                const unsigned fx = unsigned(sx - ix * 256);
                const unsigned a = alpha(ix, iy) * (256 - fx) + alpha(ix + 1, iy) * fx;
                const unsigned b = alpha(ix, iy + 1) * (256 - fx) + alpha(ix + 1, iy + 1) * fx;
                blend(origin + x, top + y, color, (a * (256 - fy) + b * fy + 32768) / 65536);
            }
        }
        pen += advance(ch);
    }
}
} // namespace relex

void relex::EditorPixels::wordmark() {
    // Shear and embolden only the letters, keeping the faceplate stationary.
    text({90, 26, 175, 47}, "LEXODROM", 0x252420, 29, true);
    for (int y = 60; y < 137; y++) {
        auto row = pixels.begin() + y * pixelWidth;
        std::array<uint32_t, 360> source;
        std::copy_n(row + 173, 360, source.begin());
        int slant = int((100 - y) * .25);
        for (int x = 0; x < 360; x++) {
            int i = std::clamp(x - slant, 5, 359);
            row[173 + x] = *std::min_element(source.begin() + i - 5, source.begin() + i + 1);
        }
    }
}

int relex::EditorPixels::advance(char c, int size) {
    return glyphs[glyphCount + glyphNumber(static_cast<unsigned char>(c))].advance * size * scale / 28;
}
