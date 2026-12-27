#pragma once
#include "core.hpp"
#include <span>
#include <vector>
namespace lx::codec {
using Bytes = std::vector<uint8_t>;
constexpr size_t HeaderSize = 8;
size_t sizeFor(std::span<const uint8_t> header);
Bytes encode(const State &);
bool decode(std::span<const uint8_t>, State &);
} // namespace lx::codec
