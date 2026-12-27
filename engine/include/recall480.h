#pragma once
#include "configured.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Random Hall SIZE (0), SPIN (20) or WANDER (21) before the controller scan.
   An explicit recall also runs the scan for a factory-valued control. */
rd_engine *rd_create_spin480(const char *id,int key,int position);
/* Single WANDER setting at factory recall. No change to live rd_set. */
rd_engine *rd_create_wander480(const char *id,int key,int position);
#ifdef __cplusplus
}
#endif
