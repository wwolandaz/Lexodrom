#pragma once
#include "output70.h"

namespace lx {
// Restore the same factory program without reallocating the delay banks.
void resetProgram(rd_engine *);
void resetProgram(rd70_unit *);
} // namespace lx
