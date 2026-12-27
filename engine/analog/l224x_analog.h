#ifndef L224X_ANALOG_H
#define L224X_ANALOG_H
#include <stdint.h>
#include <complex.h>
#define L224X_ANALOG_MODES 8
/* A direct-mapped cache covers the common durations between FPC edges.
   An exact tick comparison disambiguates host grids and longer intervals. */
#define L224X_ANALOG_CLOCKS 640
#define L224X_ANALOG_CACHE (2*L224X_ANALOG_CLOCKS+1)
typedef struct {double pr,pi,rr,ri;int multiplicity;} L224XAnalogMode;
typedef struct {
    uint64_t ticks;
    double complex e[L224X_ANALOG_MODES],g[L224X_ANALOG_MODES],h[L224X_ANALOG_MODES];
} L224XAnalogTransition;
typedef struct {
    const L224XAnalogMode *modes;
    unsigned count;
    double complex exponential[3][256][L224X_ANALOG_MODES];
    double complex inverse[L224X_ANALOG_MODES];
    int fractional_grid;
    L224XAnalogTransition cache[L224X_ANALOG_CACHE];
} L224XAnalogModel;
typedef struct {uint64_t tick;double complex z[L224X_ANALOG_MODES];} L224XAnalogState;
void l224x_analog_model(L224XAnalogModel *m, int output, int fractional_grid);
/* Exact transition for a linear input segment. u is its value at state.tick. */
/* Integrate through an intermediate edge without reading the output. */
void l224x_analog_integrate(L224XAnalogModel *m,L224XAnalogState *s,
    uint64_t tick,double u,double slope);
double l224x_analog_advance(L224XAnalogModel *m,L224XAnalogState *s,
    uint64_t tick,double u,double slope);
#endif
