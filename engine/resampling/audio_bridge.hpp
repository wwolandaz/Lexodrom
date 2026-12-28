#ifndef L224X_AUDIO_BRIDGE_HPP
#define L224X_AUDIO_BRIDGE_HPP
#include "continuous_src.hpp"
#include "board_audio.hpp"
#include "analog300.hpp"

class L224XAudioBridge {
public:
    static constexpr unsigned prime=0,capacity=512;
    explicit L224XAudioBridge(bool unprimed_480=false) : unprimed_480(unprimed_480) {}
    enum class Dac { Digital, PCM60, Model200, PCM70, Relex480, Relex300 };
    // rows=-70 selects the exact PCM70 13 MHz / 384 clock.
    void configure(double host,int rows) {
        host_rate=host;row_count=rows;engine_dac=Dac::Digital;
        if(rows==0 && host==48000){reset();return;}
        // Preserve sub-Hz host rates, and the exact 30.72 MHz / 9 / rows DSP clock.
        uint64_t h=uint64_t(std::llround(host*1000));
        uint64_t n=rows==-70 ? 13000000 : rows ? 30720000:48000;
        uint64_t d=rows==-70 ? 384 : rows ? 9*uint64_t(rows):1;
        input.configure(h,1000,n,d);
        output.configure(n,d,h,1000);
        reset();
    }
    void configure_rate(double host,uint64_t numerator,uint64_t denominator,bool held_dac){
        configure_rate(host,numerator,denominator,held_dac ? Dac::Model200 : Dac::Digital);
    }
    void configure_rate(double host,uint64_t numerator,uint64_t denominator,Dac dac){
        host_rate=host;row_count=-1;engine_n=numerator;engine_d=denominator;
        engine_dac=dac;
        // Model 200, 060-03298 sheet 2: U70/U71 aperture correction.
        constexpr double r=4220, cf=6800e-12, cg=750e-12;
        constexpr L224XContinuousSRC::AnalogStage model200{2*r*cg,r*r*cf*cg};
        // PCM60, 060-03954 sheet 4: the U8B/U9B multiple-feedback network.
        constexpr double r_in=20000, r_fb=20000, r_sum=10000, c_fb=240e-12, c_shunt=2400e-12;
        constexpr L224XContinuousSRC::AnalogStage pcm60{
            c_fb*(r_sum+r_fb+r_sum*r_fb/r_in), c_fb*c_shunt*r_sum*r_fb};
        // PCM70 060-04146 sheet 8, U8, R50/R48/R49 and C29/C28.
        const auto pcm70 = mfb(10000., 8060., 10000., 100e-12, 5100e-12);
        // 480L 060-04377 sheet 6, U48, R110/R109/R106 and C100/C102.
        const auto relex480 = mfb(6980., 8250., 3010., 240e-12, 5100e-12);
        const auto *aperture = dac==Dac::PCM60 ? &pcm60 : dac==Dac::Model200 ? &model200
                              : dac==Dac::PCM70 ? &pcm70 : dac==Dac::Relex480 ? &relex480
                              : dac==Dac::Relex300 ? &m300::analog::output : nullptr;
        if (dac==Dac::Relex300) board.configure300(host);
        else if (hybrid_board()) board.configure(host, dac==Dac::PCM70);
        uint64_t h=uint64_t(std::llround(host*1000));
        input.configure(h,1000,numerator,denominator,dac==Dac::Relex300 ? &m300::analog::input : nullptr);
        output.configure(numerator,denominator,h,1000,aperture);
        reset();
    }
    bool matches_rate(double host,uint64_t n,uint64_t d,Dac dac)const{
        return host_rate==host&&row_count==-1&&engine_n==n&&engine_d==d&&engine_dac==dac;
    }
    int32_t adc480(float sample, unsigned channel) {
        if (engine_dac==Dac::Relex480) return board.adc480(sample, channel);
        return static_cast<int32_t>(std::lrintf(std::fmin(131071.f,std::fmax(-131072.f,sample*131072.f))));
    }
    void selectQuality(int q,bool smooth){input.selectQuality(q,smooth);output.selectQuality(q,smooth);}
    void reset(){input.reset();output.reset();board.reset();read=0;write=queue_lead();failures=0;
        std::memset(queue,0,sizeof(queue));}
    bool matches(double host,int rows) const{return host_rate==host&&row_count==rows;}
    double latency()const{if(row_count==0 && host_rate==48000)return 0;return (queue_lead()+input.group_delay())/host_rate
        +output.group_delay()*(row_count==-1 ? double(engine_d)/engine_n : row_count==-70 ? 384./13000000. : row_count ? 9.*row_count/30720000.:1./48000.);}
    template<unsigned channels,class Engine>
    void frame_channels(float l,float r,float (&out)[channels],Engine engine) {
        if(row_count==0 && host_rate==48000){engine(l,r,out);return;}
        if (hybrid_board() || engine_dac==Dac::Relex300) board.input(l,r);
        input.push(l,r,[&](float a,float b){
            float native[channels]={};engine(a,b,native);
            output.push_channels(native,[&](const float (&ready)[channels]){
                if(write-read>=capacity){++failures;return;}
                std::memcpy(queue[write%capacity],ready,sizeof(ready));++write;
            });
        });
        if(read==write){++failures;std::memset(out,0,sizeof(out));return;}
        std::memcpy(out,queue[read%capacity],sizeof(out));++read;
        if (hybrid_board()) {
            board.output(out[0],out[1]);
            if(channels==4)board.output(out[2],out[3],1);
        }
    }
    template<class Engine> void frame(float l,float r,float &out_l,float &out_r,Engine engine) {
        float out[2]={};
        frame_channels(l,r,out,[&](float a,float b,float (&samples)[2]){engine(a,b,samples[0],samples[1]);});
        out_l=out[0];out_r=out[1];
    }
    // One host block can yield a different number of native samples on
    // successive calls. Bound both conversions before touching either clock.
    static constexpr unsigned nativeCapacity=16, hostCapacity=32;
    bool canBatch() const{
#if defined(__aarch64__) && defined(__ARM_NEON)
        const auto native=input.blockLimit(8);
        if(native && native<=nativeCapacity){
            const auto host=output.blockLimit(unsigned(native));
            return host && host<=hostCapacity && write-read<=capacity-hostCapacity;
        }
#endif
        return (engine_dac==Dac::Relex480 || engine_dac==Dac::Relex300)
               && write==read && input.equalRate() && output.equalRate();
    }
    template<class Engine> void batch(float (&buf)[8][2],Engine engine){
        if(hybrid_board() || engine_dac==Dac::Relex300)
            for(auto& f:buf)board.input(f[0],f[1]);
#if defined(__aarch64__) && defined(__ARM_NEON)
        if(!input.equalRate()) {
            float native[nativeCapacity][2],ready[hostCapacity][2];
            const unsigned n=input.filterBlock(buf,8,native);
            for(unsigned j=0;j<n;++j)
                engine(native[j][0],native[j][1],native[j][0],native[j][1]);
            const unsigned frames=output.filterBlock(native,n,ready);
            for(unsigned j=0;j<frames;++j){
                std::memcpy(queue[write%capacity],ready[j],sizeof(ready[j]));
                ++write;
            }
            // After N host frames the reciprocal clocks have produced
            // ceil(ceil(N*r)/r) >= N frames. Keep extra frames for the next
            // block, including a possible scalar tail in this callback.
            for(auto &f:buf) {
                std::memcpy(f,queue[read%capacity],sizeof(f));
                ++read;
                if(hybrid_board())board.output(f[0],f[1]);
            }
            return;
        }
#endif
        input.filter8(buf);
        for(auto& f:buf)engine(f[0],f[1],f[0],f[1]);
        output.filter8(buf);
        if(hybrid_board())for(auto& f:buf)board.output(f[0],f[1]);
        read+=8;write+=8;
    }
    uint64_t errors()const{return failures;}
private:
    unsigned queue_lead() const {
        return unprimed_480 && (engine_dac==Dac::Relex480 || engine_dac==Dac::Relex300)
               && host_rate*engine_d==engine_n ? 0 : prime;
    }
    static constexpr L224XContinuousSRC::AnalogStage mfb(double input_r, double sum_r, double feedback_r,
                                                       double feedback_c, double shunt_c) {
        return {feedback_c*(sum_r+feedback_r+sum_r*feedback_r/input_r),
                feedback_c*shunt_c*sum_r*feedback_r};
    }
    bool hybrid_board() const { return engine_dac==Dac::PCM70 || engine_dac==Dac::Relex480; }
    L224XBoardAudio board;
    double host_rate=48000;
    int row_count=104;
    uint64_t engine_n=48000,engine_d=1;
    Dac engine_dac=Dac::Digital;
    L224XContinuousSRC input,output;
    float queue[capacity][4]={};
    const bool unprimed_480;
    uint64_t read=0,write=prime,failures=0;
};
#endif
