#pragma once
#include "tempo_types.hpp"
#include <memory>
struct RelexBoards;
namespace relex {
struct ProgramKey;
class PresetMemory;
namespace tempo {
class SendDelay {
    struct Frame {float l,r;};
    static constexpr unsigned capacity=384001;
    std::unique_ptr<Frame[]> ring{new Frame[capacity]};
    unsigned write=0,valid=0,from=0,to=0,next=0,fade=0,length=0;
    double rate=0;
    bool started=false;
public:
    void reset() { write=valid=from=to=next=fade=0;started=false; }
    double begin(double ms,double hz);
    bool active() const { return to || from || next; }
    void process(float &l,float &r) {
        ring[write]={l,r};
        auto read=[&](unsigned n) {
            if (n>valid) return Frame{};
            return ring[write>=n ? write-n : write+capacity-n];
        };
        auto a=read(to);
        if (fade) {
            auto b=read(from);
            float mix=float(fade)/length;
            a.l+=(b.l-a.l)*mix;
            a.r+=(b.r-a.r)*mix;
            if (!--fade) {
                from=to;
                if (to!=next) { to=next;fade=length; }
            }
        }
        l=a.l;r=a.r;
        if (++write==capacity) write=0;
        // Once the fade to bypass ends the caller stops clocking the ring.
        // Frozen samples must not become audible on the next activation.
        if (!active()) valid=0;
        else if (valid<capacity-1) ++valid;
    }
};
struct Sync {
    SendDelay send;
    Status state[2]{};
    // A stopped host may suspend processing but still have a known tempo.
    void predelayChanged(RelexBoards &boards,double rate,Clock clock,PresetMemory &memory,
                         ProgramKey key,ProgramKey second);
    void begin(RelexBoards &boards,double rate,Clock clock,PresetMemory &memory,
               ProgramKey key,ProgramKey second);
    Status status(PresetMemory &memory,ProgramKey key,unsigned lane,Clock clock) const;
};
}
}
