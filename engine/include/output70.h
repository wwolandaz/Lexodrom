#pragma once
#include "relex_dsp.h"
#ifdef __cplusplus
extern "C" {
#endif
/* PCM70 native rate, 16-bit mono input, 18-bit stereo wet DSP in int32_t,
   stereo floating output before host trim, bypass or additional dry/wet.
   MIX uses absolute panel codes 462..562 and FX ADJ 461..563. */
typedef struct {int wet_code,dry_code;float wet,dry;} rd70_levels;
int rd70_output_levels(int mix,int fx,rd70_levels *levels);
int rd70_mix_block(const rd70_levels *levels,const int32_t *mono,
                   const int32_t *raw,float *stereo,size_t frames);
/* This interface owns the two level controls and never applies the legacy
   panel mixer to the raw DSP signal. Other keys go to the existing panel. */
typedef struct rd70_unit rd70_unit;
rd70_unit *rd70_create(const char *id);
/* First factory selection instead of stored-patch recall. Distinct
   launch phases are calibrated for Six Voice. Other modes use recall. */
rd70_unit *rd70_create_factory(const char *id);
/* Apply a live gesture. PAN MST charges the shared Six Voice scanner.
   A first CHORUSING gesture after factory selection finishes pending scans.
   Use rd70_set for direct parameter setup without controller work. */
int rd70_gesture(rd70_unit *unit,int key,int value);
void rd70_destroy(rd70_unit *unit);
/* Cascade BPM returns the stored voice position, including displacement
   by its master. This may exceed the direct edit range. Use the declared
   limits for rd70_set. The audible voice value saturates at either rail. */
int rd70_position(const rd70_unit *unit,int key,int *value);
int rd70_set(rd70_unit *unit,int key,int value);
int rd70_render(rd70_unit *unit,const int32_t *mono,float *stereo,size_t frames);
#ifdef __cplusplus
}
#endif
