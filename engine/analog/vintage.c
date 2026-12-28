#include "l224x_analog.h"
#include <stdlib.h>
#include <math.h>
// A native-rate approximation of the 224X pins, not the FPC/PWM clock.
typedef struct {L224XAnalogModel in,out; L224XAnalogState src,dst[2]; unsigned long long t,step;} Pair;
Pair *pair_create(double rate) {
    Pair *p=calloc(1,sizeof *p);
    if(p){l224x_analog_model(&p->in,0,0);l224x_analog_model(&p->out,1,0);p->step=llround(576000000000./rate);}
    return p;
}
void pair_reset(Pair *p) {
    p->t=0;
    p->src=p->dst[0]=p->dst[1]=(L224XAnalogState){0};
}
float pair_in(Pair *p,float v) {
    p->t+=p->step;
    return l224x_analog_advance(&p->in,&p->src,p->t,v,0);
}
float pair_out(Pair *p,int c,float v){return l224x_analog_advance(&p->out,&p->dst[c],p->t,v,0);}
