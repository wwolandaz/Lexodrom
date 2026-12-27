#pragma once
#include "panel.hpp"
#include <array>
#include <span>
#include <cstdlib>

namespace rg::factory {
inline constexpr int unset = -999999;
struct Entry {
    size_t edge;
    int value;
};

// 224X embeds its fixed coefficients in the arithmetic itself.
template <size_t Size>
inline constexpr auto editable = [] {
    std::array<int, Size> values;
    values.fill(unset);
    return values;
}();

// One evaluation per program when the library loads. There is no per-frame
// allocation, command queue, silent audio render or external bank to read.
template <size_t Size>
std::array<int, Size> recall(Preset source, const std::array<int, Size> &layout,
                             std::span<const Entry> shared,
                             std::initializer_list<Entry> calibration = {}) {
    static_assert(Size <= paramCount);
    if (source.info.edge_count != Size)
        std::abort();
    auto result = editable<Size>;
    source.initial = result.data();
    Panel(source).factoryValues(result.data());
    for (auto group : {shared, std::span<const Entry>(calibration.begin(), calibration.size())})
        for (auto [edge, value] : group) {
            if (edge >= Size || layout[edge] != unset)
                std::abort();
            result[edge] = value;
        }
    for (size_t i = 0; i < Size; ++i) {
        if (layout[i] != unset)
            result[i] = layout[i];
        if (result[i] == unset)
            std::abort();
    }
    return result;
}

template <size_t Size> constexpr Preset bind(Preset source, const std::array<int, Size> &values) {
    source.initial = values.data();
    return source;
}
} // namespace rg::factory

#include "../optimized/factory_layouts.inc"
