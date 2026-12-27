#pragma once
#include "relex_dsp.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Behaviour of a binding. Standard bindings return
   RD_PRIOR. A stored position without a destination is not a DSP path. */
enum { RD_PRIOR=0, RD_AUDIO, RD_MASTER, RD_UNASSIGNED, RD_GATE_STOP, RD_WANDER, RD_SCAN };
int rd_binding_kind(const rd_engine *e,int key);
/* PCM70 Delay / Mod Delay: load DIFFUSION or feedback at its final position
   before starting the audio clock. Unsupported controls return NULL. */
rd_engine *rd_create_delay70(const char *id,int key,int value);
/* 300L rotating tap pairs, SPIN or WANDER loaded at recall. */
rd_engine *rd_create_spin300(const char *id,int key,int value);
/* 300L Hall and Ambience only. Set SIZE, SPIN and WANDER together
   before the first scan. Returns NULL for an invalid dial or program. */
rd_engine *rd_create_room300(const char *id,int size,int spin,int wander);
/* PCM70 group masters (labels containing " MST"). Stored recall updates
   the master position only. Use rd_set for a live edit of the group. */
rd_engine *rd_create_master70(const char *id,int key,int value);
#ifdef __cplusplus
}
#endif
