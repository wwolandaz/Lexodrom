#pragma once
#include "core.hpp"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include <algorithm>
#include <cmath>

namespace lx {
class Automation {
    // One cursor per host queue. Never copy a block's worth of points or
    // allocate in process(). Step controls hold their value until the event.
    struct Cursor {
        Steinberg::Vst::IParamValueQueue *queue;
        int id, index, count, previous, next;
        double start, end;

        void advance(int frames) {
            while (index < count) {
                Steinberg::int32 offset;
                double x;
                if (queue->getPoint(index++, offset, x) == Steinberg::kResultOk && offset >= 0 &&
                    offset < frames && offset >= previous && std::isfinite(x)) {
                    next = offset;
                    end = std::clamp(x, 0., 1.);
                    return;
                }
            }
            next = frames;
        }

        int apply(Bank &bank, int sample, int frames) {
            bool changed = false;
            while (next <= sample) {
                previous = next;
                start = end;
                changed = true;
                advance(frames);
            }
            double value = start;
            int boundary = next;
            // VST3 supplies an implicit anchor at -1. Only the continuous
            // fader slots have stepCount == 0. Lists never visit intermediate programs.
            if (id >= Start && next < frames && start != end) {
                value += (end - start) * (double(sample - previous) / (next - previous));
                changed = true;
                boundary = sample + 1;
            }
            if (changed)
                bank.set(id, Bank::raw(id, bank.selected(), value));
            return boundary;
        }
    };
    Cursor active[Params];
    int count = 0;
    int frames;

  public:
    Automation(Steinberg::Vst::IParameterChanges *changes, const Bank &bank, int samples)
        : frames(std::max(1, samples)) {
        if (!changes)
            return;
        const int queues = changes->getParameterCount();
        for (int i = 0; i < queues && count < Params; ++i) {
            auto *q = changes->getParameterData(i);
            if (!q || q->getParameterId() >= Params || q->getPointCount() <= 0)
                continue;
            const int id = int(q->getParameterId());
            auto &c = active[count];
            c = {q, id, 0, q->getPointCount(), -1, 0, bank.normalized(id), 0};
            c.advance(frames);
            if (c.next == frames)
                continue;
            // Fader ranges depend on the program selected at the same offset.
            if (id == Program && count)
                std::swap(c, active[0]);
            ++count;
        }
    }

    int apply(Bank &bank, int sample) {
        int boundary = frames;
        for (int i = 0; i < count; ++i)
            boundary = std::min(boundary, active[i].apply(bank, sample, frames));
        return boundary;
    }
};
} // namespace lx
