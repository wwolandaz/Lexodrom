#include <mutex>
#include "converter.hpp"
#ifndef L224X_CONTINUOUS_SRC_HPP
#define L224X_CONTINUOUS_SRC_HPP
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <array>
#include <complex>
#if defined(__aarch64__) && defined(__ARM_NEON)
#include <arm_neon.h>
#endif

/* Causal, streaming stereo windowed-sinc converter. All storage is fixed;
   configuration builds the phase table outside the sample loop. The integer
   clock represents the exact input/output rate ratio, including WCS row rates.
   Original implementation; no reflecticon code is included. */
class L224XContinuousSRC {
public:
    static constexpr int max_taps=1024, phases=1024, history=2048;
    // Optional zero-order hold, complex pair and real pole, all at unity DC.
    // H(s) = 1 / ((1 + linear*s + quadratic*s*s) * (1 + rc*s)).
    // holdRate is the DAC clock divided by the DSP clock (zero for an ADC).
    struct AnalogStage { double linear, quadratic, rc=0; unsigned holdRate=1; };
    int group_delay()const{return taps/2;}
    private:
    // Only touched at configuration time. Each SRC keeps its own sample history.
    struct Key {
        uint64_t inNum,inDen,outNum,outDen;
        bool analog;
        double linear,quadratic,rc;
        unsigned hold;
        bool operator==(const Key&)const=default;
    };
    struct Coefficients {
        std::array<lx::converter::Kernel,lx::converter::Modes> banks;
        uint64_t step,denominator;
        bool exact;
    };
    std::shared_ptr<const Coefficients> coeff;
    void configure_cached(uint64_t in_num,uint64_t in_den,uint64_t out_num,uint64_t out_den,
                          const AnalogStage* stage){
        const Key key{in_num,in_den,out_num,out_den,bool(stage),
                      stage?stage->linear:0.,stage?stage->quadratic:0.,stage?stage->rc:0.,stage?stage->holdRate:0};
        struct Entry {Key key{};std::shared_ptr<const Coefficients> value;};
        static std::array<Entry,8> cache;
        static unsigned cursor=0;
        static std::mutex mutex;
        auto find=[&]() -> std::shared_ptr<const Coefficients>{
            for(auto& e:cache)if(e.value && e.key==key)return e.value;
            return {};
        };
        std::shared_ptr<const Coefficients> result;
        {std::lock_guard lock(mutex);result=find();}
        if(!result){
            // Concurrent misses may compute twice. Never hold the mutex over a build.
            auto next=std::make_shared<Coefficients>();
            const double in=double(in_num)/in_den,out=double(out_num)/out_den;
            for(int q=0;q<lx::converter::Modes;++q){
                auto& bank=next->banks[q];
                bank.taps=2*lx::converter::delay(in,out,q);
                bank.weights=std::make_unique_for_overwrite<float[]>((phases+1)*bank.taps);
                table=bank.view();
                build(in_num,in_den,out_num,out_den,stage);
                if(exact){
                    // build() has already packed the reachable phases into the first rows.
                    auto size=denominator*bank.taps;
                    auto packed=std::make_unique_for_overwrite<float[]>(size);
                    std::copy_n(bank.weights.get(),size,packed.get());
                    bank.weights=std::move(packed);
                }
            }
            next->step=step;next->denominator=denominator;next->exact=exact;
            Entry evicted;
            std::lock_guard lock(mutex);
            result=find();
            if(!result){
                result=std::move(next);
                auto& slot=cache[cursor++%cache.size()];
                evicted=std::move(slot);
                slot={key,result};
            }
        }
        table={};prior={};
        coeff=std::move(result);
        step=coeff->step;denominator=coeff->denominator;exact=coeff->exact;
        selectQuality(lx::converter::Live,false);
        reset();
    }

    lx::converter::Rows table,prior;
    unsigned transition=0, span=1;
    template<unsigned channels> void blend(float (&out)[channels]){
        if(!transition)return;
        const auto active=table;
        table=prior;taps=table.width;
        float old[channels]={};
        if(exact)accumulate_exact(old,table[fraction]);
        else {
            const auto p=grid_phase(fraction);
            accumulate(old,table[p.index],table[p.index+1],p.mix);
        }
        table=active;taps=table.width;
        const float f=float(transition--)/span;
        for(unsigned ch=0;ch<channels;++ch)out[ch]+=(old[ch]-out[ch])*f;
    }
public:
    void selectQuality(int q,bool smooth){
        const auto next=coeff->banks[q].view();
        if(next.data==table.data)return;
        prior=table;table=next;taps=table.width;
        transition=smooth&&count?span:0;
    }
    void configure(uint64_t in_num,uint64_t in_den,uint64_t out_num,uint64_t out_den,
                   const AnalogStage *stage=nullptr) {
        const double out=double(out_num)/out_den;
        span=std::max(1u,unsigned(std::lround(out*.005)));
        configure_cached(in_num,in_den,out_num,out_den,stage);
    }
    void build(uint64_t in_num,uint64_t in_den,uint64_t out_num,uint64_t out_den,
                   const AnalogStage *stage=nullptr) {
        step=in_num*out_den; denominator=out_num*in_den;
        uint64_t a=step,b=denominator;
        while(b){uint64_t c=a%b;a=b;b=c;}
        step/=a;denominator/=a;
        taps=table.width;
        const int delay=group_delay();
        double cutoff=.97*std::min(1.,double(denominator)/double(step));
        exact=denominator<=phases;
        if (stage) {
            build_analog(cutoff, double(in_den) / (double(in_num) * phases), *stage);
            if (exact) {
                // The source row is at or above the packed destination row.
                for (unsigned n=0;n<denominator;++n) {
                    const auto phase=grid_phase(n);
                    for (int j=0;j<taps;++j)
                        table[n][j]=interpolate(table[phase.index][j],table[phase.index+1][j],phase.mix);
                }
            }
        } else if (exact) {
            std::array<float,max_taps> rows[2];
            float *lo=rows[0].data(), *hi=rows[1].data();
            int last=-2;
            for (unsigned n=0;n<denominator;++n) {
                const auto phase=grid_phase(n);
                if (phase.index==last+1) std::swap(lo,hi);
                else if (phase.index!=last) build_phase(phase.index,delay,cutoff,lo);
                if (phase.index!=last) build_phase(phase.index+1,delay,cutoff,hi);
                for (int j=0;j<taps;++j) table[n][j]=interpolate(lo[j],hi[j],phase.mix);
                last=phase.index;
            }
        } else {
            for (int p=0;p<=phases;++p) build_phase(p,delay,cutoff,table[p]);
        }
        reset();
    }
    bool equalRate()const{
        return step==denominator && !transition && position==count && count>=uint64_t(taps);
    }
    // Four independent sums, two consecutive stereo frames per vector. Never
    // reassociate taps. No additional buffering beyond the current host block.
    void filter8(float (&buf)[8][2]){
        for(auto& f:buf){
            std::memcpy(samples[count%history],f,sizeof(f));
            std::memcpy(samples[(count-1)%history]+2,f,sizeof(f));
            ++count;
        }
        auto a=vdupq_n_f32(0.f),b=a,c=a,d=a;
        const float *w=table[0];
        for(int j=0;j<taps;++j){
            unsigned row=unsigned(position)-j;
            a+=vld1q_f32(samples[row%history])*w[j];
            b+=vld1q_f32(samples[(row+2)%history])*w[j];
            c+=vld1q_f32(samples[(row+4)%history])*w[j];
            d+=vld1q_f32(samples[(row+6)%history])*w[j];
        }
        position+=8;
        std::memcpy(buf+0,&a,sizeof(a));
        std::memcpy(buf+2,&b,sizeof(b));
        std::memcpy(buf+4,&c,sizeof(c));
        std::memcpy(buf+6,&d,sizeof(d));
    }
#if defined(__aarch64__) && defined(__ARM_NEON)
    // The two converters have reciprocal clocks. Keep the equal-rate filter8
    // path, and let push_channels handle startup and quality transitions.
    uint64_t blockLimit(unsigned size) const {
        if(transition || step==denominator || count<uint64_t(taps))return 0;
        // ceil(size * out / in) bounds every starting phase.
        return (size*denominator + step-1)/step;
    }
    unsigned filterBlock(const float (*src)[2],unsigned size,float (*dst)[2]) {
        // Writing the whole input block cannot overwrite an outstanding tap.
        static_assert(history >= max_taps + 16);
        for(unsigned i=0;i<size;++i) {
            vst1_f32(samples[count%history],vld1_f32(src[i]));
            ++count;
        }
        return exact ? grouped<true>(dst) : grouped<false>(dst);
    }
private:
    struct Phase {
        unsigned row;
        const float *weights;
        float mix;
    };
    // Keep a separate stereo sum for each phase. Parallelize over output
    // frames, never over taps: changing the addition order changes the audio.
    template<bool packed, unsigned lanes>
    void convolve(const Phase *phase, float (*dst)[2]) const {
        float32x2_t sum[lanes]{};
        for(int j=0;j<taps;++j) {
#if defined(__clang__)
#pragma clang loop unroll(full)
#endif
            for(unsigned k=0;k<lanes;++k) {
                const auto &p=phase[k];
                float weight=p.weights[j];
                if constexpr(!packed)
                    weight=interpolate(weight,p.weights[j+taps],p.mix);
                sum[k]+=vld1_f32(samples[(p.row-j)%history])*weight;
            }
        }
        for(unsigned k=0;k<lanes;++k)vst1_f32(dst[k],sum[k]);
    }
    template<bool packed>
    unsigned grouped(float (*dst)[2]) {
        unsigned produced=0;
        while(position<count) {
            Phase phase[4];
            unsigned lanes=0;
            do {
                auto &p=phase[lanes++];
                p.row=unsigned(position);
                if constexpr(packed) p.weights=table[fraction];
                else {
                    const auto g=grid_phase(fraction);
                    p.weights=table[g.index];
                    p.mix=g.mix;
                }
                advance_phase();
            } while(lanes<4 && position<count);
            switch(lanes) {
                case 1: convolve<packed,1>(phase,dst+produced); break;
                case 2: convolve<packed,2>(phase,dst+produced); break;
                case 3: convolve<packed,3>(phase,dst+produced); break;
                case 4: convolve<packed,4>(phase,dst+produced); break;
            }
            produced+=lanes;
        }
        return produced;
    }
public:
#endif
    void reset(){transition=0;std::memset(samples,0,sizeof(samples));count=0;position=0;fraction=0;}
    template<unsigned channels,class Sink> void push_channels(const float (&frame)[channels],Sink sink) {
        static_assert(channels==2 || channels==4, "two stereo pairs maximum");
        std::memcpy(samples[count%history],frame,sizeof(frame));
        if constexpr(channels==2)if(step==denominator)
            std::memcpy(samples[(count-1)%history]+2,frame,sizeof(frame));
        while(position<=count) {
            float out[channels]={};
            if (exact) {
#if defined(__aarch64__) && defined(__ARM_NEON)
                // The next output starts at the same history row.
                if (!transition && step<denominator-fraction) {
                    float next[channels];
                    accumulate_pair(out,next,table[fraction],table[fraction+step]);
                    sink(out);
                    fraction+=step;
                    sink(next);
                    advance_phase();
                    continue;
                }
#endif
                accumulate_exact(out,table[fraction]);
            }
            else {
                const auto phase=grid_phase(fraction);
                accumulate(out,table[phase.index],table[phase.index+1],phase.mix);
            }
            blend(out);
            sink(out);
            advance_phase();
        }
        ++count;
    }
    template<class Sink> void push(float l,float r,Sink sink) {
        const float frame[2]={l,r};
        push_channels(frame,[&](const float (&out)[2]){sink(out[0],out[1]);});
    }
private:
    void advance_phase() {
        fraction+=step;
        position+=fraction/denominator;
        fraction%=denominator;
    }
    struct GridPhase { int index; float mix; };
    GridPhase grid_phase(uint64_t numerator) const {
        const double phase=double(numerator)*phases/denominator;
        const int index=int(phase);
        return {index,float(phase-index)};
    }
    static float interpolate(float lo,float hi,float mix) { return lo+mix*(hi-lo); }
#if defined(__aarch64__) && defined(__ARM_NEON)
    template<unsigned channels, bool paired, class Vector>
    void accumulate_span(Vector &sum, Vector &next, int row, int begin, int end,
                         const float *weights, const float *next_weights) const {
        // Preserve tap order for each phase, sharing sample loads between outputs.
#if defined(__clang__)
#pragma clang loop unroll_count(4)
#endif
        for (int j=begin;j<end;++j,--row) {
            const auto sample=load_frame<channels>(samples[row]);
            sum+=sample*weights[j];
            if constexpr (paired) next+=sample*next_weights[j];
        }
    }
    template<unsigned channels>
    static auto load_frame(const float *frame) {
        if constexpr (channels==2) return vld1_f32(frame);
        else return vld1q_f32(frame);
    }
    template<unsigned channels>
    static void store_frame(float *frame, decltype(load_frame<channels>(nullptr)) value) {
        if constexpr (channels==2) vst1_f32(frame,value);
        else vst1q_f32(frame,value);
    }
    template<unsigned channels, bool paired>
    void accumulate_neon(float (&out)[channels], float *next_out, const float *weights,
                         const float *next_weights) const {
        float zero[channels]{};
        auto sum=load_frame<channels>(zero),next=sum;
        const int available=int(std::min<uint64_t>(taps,position+1));
        const int row=int(position%history);
        const int first=std::min(available,row+1);
        accumulate_span<channels,paired>(sum,next,row,0,first,weights,next_weights);
        if (first<available)
            accumulate_span<channels,paired>(sum,next,history-1,first,available,weights,next_weights);
        store_frame<channels>(out,sum);
        if constexpr (paired) store_frame<channels>(next_out,next);
    }
    template<unsigned channels>
    void accumulate_pair(float (&out)[channels],float (&next)[channels],const float *weights,
                         const float *next_weights) const {
        accumulate_neon<channels,true>(out,next,weights,next_weights);
    }
#endif
    template<unsigned channels>
    void accumulate_exact(float (&out)[channels],const float *weights) const {
#if defined(__aarch64__) && defined(__ARM_NEON)
        accumulate_neon<channels,false>(out,nullptr,weights,nullptr);
#else
        accumulate(out,weights,nullptr,0);
#endif
    }
    template<unsigned channels>
    void accumulate(float (&out)[channels],const float *lo,const float *hi,float mix) const {
        const int available=int(std::min<uint64_t>(taps,position+1));
        if constexpr(channels==2){
            if(hi){
                auto sum=vdup_n_f32(0.f);
                int j=0;
                for(;j+4<=available;j+=4){
                    auto a=vld1q_f32(lo+j),b=vld1q_f32(hi+j);
                    auto w=a+(b-a)*mix;
                    sum+=vmul_laneq_f32(vld1_f32(samples[(position-j)%history]),w,0);
                    sum+=vmul_laneq_f32(vld1_f32(samples[(position-j-1)%history]),w,1);
                    sum+=vmul_laneq_f32(vld1_f32(samples[(position-j-2)%history]),w,2);
                    sum+=vmul_laneq_f32(vld1_f32(samples[(position-j-3)%history]),w,3);
                }
                for(;j<available;++j)
                    sum+=vld1_f32(samples[(position-j)%history])*interpolate(lo[j],hi[j],mix);
                vst1_f32(out,sum);
                return;
            }
        }
        for (int j=0;j<available;++j) {
            const float *source=samples[(position-j)%history];
            const float weight=hi ? interpolate(lo[j],hi[j],mix) : lo[j];
            for (unsigned ch=0;ch<channels;++ch) out[ch]+=source[ch]*weight;
        }
    }
    void build_phase(int phase,int delay,double cutoff,float *row) const {
        double sum=0;
        for (int j=0;j<taps;++j) {
            const double weight=windowed_sinc(j+double(phase)/phases-delay,delay,cutoff);
            row[j]=float(weight);
            sum+=weight;
        }
        for (int j=0;j<taps;++j) row[j]/=sum;
    }
    static double windowed_sinc(double x, int delay, double cutoff) {
        constexpr double pi=3.14159265358979323846;
        const double u=x/delay;
        // Four-term Blackman-Harris window: approximately 92 dB sidelobes.
        const double w=std::abs(u)>1 ? 0 : .35875+.48829*std::cos(pi*u)
            +.14128*std::cos(2*pi*u)+.01168*std::cos(3*pi*u);
        const double v=std::abs(x)<1e-12 ? cutoff : std::sin(pi*cutoff*x)/(pi*x);
        return v*w;
    }
    void normalize(int phase, double sum) {
        for(int j=0;j<taps;j++)table[phase][j]/=sum;
    }
    void build_analog(double cutoff, double dt, const AnalogStage &stage) {
        const unsigned hold=stage.holdRate ? phases/stage.holdRate : 0;
        const double alpha=stage.rc ? -std::expm1(-dt/stage.rc) : 0;
        const double decay=stage.quadratic ? -stage.linear/(2*stage.quadratic) : 0;
        const double frequency=stage.quadratic ? std::sqrt(1/stage.quadratic-decay*decay) : 0;
        const std::complex<double> pole(decay,frequency);
        const auto advance=std::exp(pole*dt);
        const auto integrate=stage.quadratic ? (advance-1.)/pole : std::complex<double>{};
        double previous=0,filtered=0,previousRC=0;
        std::complex<double> aperture{};
        std::array<double,phases> hold_window{};
        std::array<double,phases+1> sums{};
        double held=0, previous_source=0, previous_delayed=0;
        const int delay=group_delay();
        // Fold the analog section into the phase table at setup. Even an
        // oversampling DAC needs only one FIR at playback.
        for(int k=0;k<=taps*phases;k++) {
            const int tap=k/phases, phase=k%phases;
            const double source=windowed_sinc(double(k)/phases-delay,delay,cutoff);
            double weight=source;
            if (hold) {
                auto &cell=hold_window[phase%hold];
                const double delayed=cell;
                cell=source;
                held+=(previous_source+source-previous_delayed-delayed)/(2*hold);
                previous_source=source;
                previous_delayed=delayed;
                weight=held;
            }
            if (stage.quadratic) {
                aperture=advance*aperture+integrate*(.5*(previous+weight));
                previous=weight;
                weight=aperture.imag()/(stage.quadratic*frequency);
            }
            if (stage.rc) {
                filtered+=alpha*(.5*(previousRC+weight)-filtered);
                previousRC=weight;
                weight=filtered;
            }
            if(tap<taps) {
                table[phase][tap]=float(weight);
                sums[phase]+=weight;
            }
            if(phase==0 && tap>0) {
                table[phases][tap-1]=float(weight);
                sums[phases]+=weight;
            }
        }
        for(int phase=0;phase<=phases;phase++)normalize(phase,sums[phase]);
    }
    int taps=256;
    bool exact=false;
    uint64_t step=1,denominator=1,count=0,position=0,fraction=0;
    float samples[history][4]={};
    
};
#endif
