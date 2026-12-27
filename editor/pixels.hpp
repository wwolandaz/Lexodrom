#pragma once
#include "geometry.hpp"

namespace relex {
// Canonical sRGB BGRA surface. Platform views only copy these pixels.
class EditorPixels final {
  public:
    static constexpr int scale = 2;
    static constexpr int pixelWidth = 866 * scale, pixelHeight = 806 * scale;
    EditorPixels();
    static int advance(char c, int size);
    void wordmark();
    const uint32_t *data() const { return pixels.data(); }
    void fill(EditorRect rect, uint32_t color, int radius = 0);
    void line(int x, int y, int toX, int toY, uint32_t color, int width = 1);
    void arc(int x, int y, float radius, float start, float end, uint32_t color, float thickness);
    void text(EditorRect rect, const std::string &text, uint32_t color, int size, bool bold = false,
              int align = 0);

  private:
    void blend(int x, int y, uint32_t color, unsigned alpha);
    std::vector<uint32_t> pixels;
};
} // namespace relex
