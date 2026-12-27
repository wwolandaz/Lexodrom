#pragma once
#ifdef __OBJC__
#import <Cocoa/Cocoa.h>
#endif
#include "core.hpp"
namespace lx {
constexpr int Width = 866, Height = 806;
struct Display {
    uint64_t version;
    Snapshot s;
    unsigned headroom;
    float reduction, detector;
    void read(Bank &b) {
        version = b.version.load();
        s = b.snapshot(b.selected());
        headroom = b.headroom;
        reduction = b.reduction;
        detector = b.detector;
    }
};
static_assert(std::is_trivially_copyable_v<Display>);
using Read = std::function<bool(Display &)>;
// Editor-only preference, outside the automated parameter range.
constexpr int ZoomEdit = QualityEdit + 1;
constexpr int DefaultZoomMs = 3000;
inline bool validZoom(int ms) {
    return ms == 150 || ms == 600 || ms == 1000 || ms == 3000 || ms == 6000;
}
#ifdef __OBJC__
NSView *makeView(Read, Edit, int zoomMs);
#endif
} // namespace lx
