#ifndef RELEX_DSP_H
#define RELEX_DSP_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct rd_engine rd_engine;
typedef struct {
    const char *id, *name;
    int model, rate, inputs;
    size_t edge_count;
    int outputs;
} rd_program;
enum { RD_STATIC=0, RD_ENVELOPE=1, RD_WAVE=2, RD_OSCILLATOR=4, RD_SWEEP=8,
       RD_WALK=16, RD_DECAY=32, RD_START=64 };
/* UTF-8 preset description and kernel name. Static lifetime. NULL for missing IDs. */
const char *rd_tree(const char *id);
const char *rd_algorithm(const char *id);
size_t rd_count(void);
const rd_program *rd_at(size_t index);
rd_engine *rd_create(const char *id);
/* Load a 300L preset with one SIZE control already set, in absolute panel
   units. Key 0 or 24 selects the corresponding machine. No audio is processed.
   Returns NULL on an unsupported key, invalid value or allocation failure.
   rd_control_at describes factory defaults. rd_position reports the loaded value. */
rd_engine *rd_create_size300(const char *id, int key, int value);
void rd_destroy(rd_engine *e);
/* Capability flags, independent of bypass. */
int rd_motion(const rd_engine *e);
void rd_freeze(rd_engine *e, int frozen);
/* 224X walk and PCM70 Hall. Nonzero selects xorshift32. Zero selects
   the build default, measured decisions or fixed procedural seed. */
void rd_seed(rd_engine *e, uint32_t seed);
/* Hall only. Depth 0..16, advance every 1..255 service cycles. */
int rd_wave(rd_engine *e, int depth, int interval);
typedef struct {int key,minimum,maximum,initial;const char *name;int mapped;} rd_control;
enum { RD_OK=0, RD_INVALID=-1, RD_UNMAPPED=-2 };
/* Enumerate by index. Read and edit by key in absolute panel units.
   Call between render blocks on the same thread. PCM70 Duration waits 8192 frames and crossfades
   delay networks over 4096 frames. Other edits keep the current network.
   mapped indicates a model exists, not its accuracy. */
size_t rd_control_count(const rd_engine *e);
const rd_control *rd_control_at(const rd_engine *e,size_t index);
int rd_position(const rd_engine *e,int key,int *out);
int rd_set(rd_engine *e,int key,int value);
/* Separate interleaved int32 buffers in native units. Input is mono on
   224X and PCM70, stereo on 300L and 480L. rd_render returns L/R.
   rd_render_full writes rd_program.outputs channels per frame. */
int rd_render_full(rd_engine *e,const int32_t *input,int32_t *output,size_t frames);
int rd_render(rd_engine *e, const int32_t *input, int32_t *output, size_t frames);
#ifdef __cplusplus
}
#endif
#endif
