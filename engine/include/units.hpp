#pragma once
#include "core.hpp"
#include <optional>
#include <string_view>

namespace lx::units {
// Use one snapshot for the whole conversion. SIZE and link mode can change
// both the printed scale and the nearest reachable value.
std::string format(const Snapshot &, int slot, int raw, bool editing = false);
std::optional<int> parse(const Snapshot &, int slot, std::string_view text);
std::optional<int> parseGlobal(int id, int current, std::string_view text);
double tap(const Snapshot &, int slot, int raw);
std::string hostLabel(const Snapshot &, int slot, int raw);
} // namespace lx::units
