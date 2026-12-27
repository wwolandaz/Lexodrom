#include "l224x_analog.h"
#include <string.h>
#include <math.h>
#include "l224x_analog_coeffs.h"
void l224x_analog_model(L224XAnalogModel *m, int output, int fractional_grid){
    memset(m->cache,0,sizeof m->cache);
    m->modes=output ? output_modes:input_modes;
    m->count=output ? sizeof(output_modes)/sizeof(*output_modes):sizeof(input_modes)/sizeof(*input_modes);
    m->fractional_grid = fractional_grid;
    if (!fractional_grid) return;
    // Fractional host clocks (e.g. 44.1 kHz) produce many distinct durations.
    // Factor exp(p * dt) by the three bytes of the integer tick interval.
    // This retains every tick without calling cexp on each fractional edge.
    for (unsigned i=0; i<m->count; ++i) {
        const double complex p=m->modes[i].pr+I*m->modes[i].pi;
        m->inverse[i]=1./p;
        for (unsigned b=0; b<3; ++b)
            for (unsigned n=0; n<256; ++n)
                m->exponential[b][n][i]=cexp(p*((n<<(8*b))/576000000000.));
    }
}

static void build_transition(L224XAnalogModel *m, L224XAnalogTransition *t, uint64_t ticks) {
    const double dt=(double)ticks/576000000000.;
    t->ticks=ticks;
    if (m->fractional_grid && ticks < (1u<<24)) {
        const double complex *lo=m->exponential[0][ticks&255];
        const double complex *mid=m->exponential[1][(ticks>>8)&255];
        const double complex *hi=m->exponential[2][ticks>>16];
        for (unsigned i=0; i<m->count; ++i) {
            t->e[i]=(hi[i]*mid[i])*lo[i];
            t->g[i]=(t->e[i]-1.)*m->inverse[i];
            t->h[i]=(t->g[i]-dt)*m->inverse[i];
        }
    } else {
        for (unsigned i=0; i<m->count; ++i) {
            const double complex p=m->modes[i].pr+I*m->modes[i].pi;
            t->e[i]=cexp(p*dt);
            t->g[i]=(t->e[i]-1.)/p;
            t->h[i]=(t->g[i]-dt)/p;
        }
    }
}
static inline void integrate(L224XAnalogModel *m,L224XAnalogState *s,
    uint64_t tick,double u,double slope){
    if(tick<s->tick)return;
    uint64_t ticks=tick-s->tick;
    if(ticks){
        /* The converter splits frames at a fixed phase of a 18750-tick
           clock. Separate leading and trailing fractions so they do not
           evict each other. Always compare the exact duration, even when
           the timeline is rebased or the converter phase changes. */
        const uint64_t clock=18750;
        const uint64_t whole=ticks/clock, fraction=ticks%clock;
        const unsigned slot=whole<L224X_ANALOG_CLOCKS ?
            (unsigned)(2*whole+(fraction>=clock/2)) : L224X_ANALOG_CACHE-1;
        L224XAnalogTransition *t=&m->cache[slot];
        if(t->ticks!=ticks)build_transition(m,t,ticks);
        for(unsigned i=0;i<m->count;i++){
            s->z[i]=t->e[i]*s->z[i]+u*t->g[i]+slope*t->h[i];
            /* Avoid a CRT hypot call for every pole on Windows. Keep cabs
               at the threshold for exactly the same silence decision. */
            double re=fabs(creal(s->z[i])),im=fabs(cimag(s->z[i]));
            if(re<1e-30 && im<1e-30 &&
               ((re<5e-31 && im<5e-31) || cabs(s->z[i])<1e-30)) s->z[i]=0;
        }
        s->tick=tick;
    }
}

void l224x_analog_integrate(L224XAnalogModel *m,L224XAnalogState *s,
    uint64_t tick,double u,double slope){
    integrate(m,s,tick,u,slope);
}

double l224x_analog_advance(L224XAnalogModel *m,L224XAnalogState *s,
    uint64_t tick,double u,double slope){
    if(tick<s->tick)return 0;
    integrate(m,s,tick,u,slope);
    double y=0;
    for(unsigned i=0;i<m->count;i++)y+=m->modes[i].multiplicity*
        creal((m->modes[i].rr+I*m->modes[i].ri)*s->z[i]);
    return y;
}
