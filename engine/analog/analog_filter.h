#pragma once
#include <math.h>

/* Impulse-invariant mapping of a complete continuous transfer function.
   Each complex pole stands for a conjugate pair with twice the residue.
   All boards here have four such pairs, followed by one to four real poles. */
typedef struct { double pr, pi, rr, ri; } AnalogPole;
typedef struct { double re, im; } AnalogPair;
typedef struct {
    AnalogPair decay[4], weight[4];
    double real_decay[4], real_weight[4], direct;
} AnalogFilter;
typedef struct { AnalogPair pair[4]; double real[4]; } AnalogState;

/* dt is the sample period in the prototype's units. The zero-time term
   enforces the circuit DC gain, including a true zero for AC coupling. */
static inline void analog_filter_init(AnalogFilter *f, const AnalogPole *poles,
                                      unsigned real_count, double dt, double dc) {
    f->direct = dc;
    for (unsigned j = 0; j < 4; ++j) {
        const AnalogPole p = poles[j];
        const double radius = exp(p.pr * dt);
        const AnalogPair e = {radius * cos(p.pi * dt), radius * sin(p.pi * dt)};
        const AnalogPair r = {p.rr * dt, p.ri * dt};
        f->decay[j] = e;
        f->weight[j] = r;
        const double a = 1. - e.re;
        f->direct -= (a * r.re - e.im * r.im) / (a * a + e.im * e.im);
    }
    for (unsigned j = 0; j < real_count; ++j) {
        const AnalogPole p = poles[j + 4];
        f->real_decay[j] = exp(p.pr * dt);
        f->real_weight[j] = p.rr * dt;
        f->direct -= f->real_weight[j] / (1. - f->real_decay[j]);
    }
}

static inline double analog_filter_step(const AnalogFilter *f, AnalogState *s,
                                        unsigned real_count, double x) {
    double y = f->direct * x;
    for (unsigned j = 0; j < 4; ++j) {
        const AnalogPair e = f->decay[j], r = f->weight[j], prev = s->pair[j];
        const double re = e.re * prev.re - e.im * prev.im + x;
        const double im = e.re * prev.im + e.im * prev.re;
        s->pair[j].re = re;
        s->pair[j].im = im;
        y += r.re * re - r.im * im;
    }
    for (unsigned j = 0; j < real_count; ++j) {
        s->real[j] = f->real_decay[j] * s->real[j] + x;
        y += f->real_weight[j] * s->real[j];
    }
    return y;
}
