#pragma once
#include "relex_dsp.h"
#ifdef __cplusplus
extern "C" {
#endif
enum { RD_WANDER_SHAPED=0, RD_WANDER_UNIFORM=1 };
/* Before the first frame only. Zero selects the reproducible default seed.
   Returns RD_INVALID on engines
   without a spinning pair model. Existing rd_seed keeps its old meaning. */
int rd_wander_source(rd_engine *engine,int profile,uint32_t seed);
#ifdef __cplusplus
}
#endif
