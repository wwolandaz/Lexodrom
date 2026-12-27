#include "editor.hpp"
#ifdef LEX_AU
#define LXNativeCanvas LXDRNativeAUCanvas
#else
#define LXNativeCanvas LXDRNativeVSTCanvas
#endif
using namespace lx;
@interface LXNativeCanvas : NSView {
  @public
    std::unique_ptr<lx::Editor> editor;
    NSTimer *timer;
    NSTrackingArea *tracking;
}
@end
@implementation LXNativeCanvas
- (BOOL)isFlipped {
    return YES;
}
- (BOOL)isOpaque {
    return YES;
}
- (BOOL)acceptsFirstResponder {
    return YES;
}
- (BOOL)acceptsFirstMouse:(NSEvent *)ev {
    return YES;
}
- (void)dealloc {
    [timer invalidate];
}
- (void)viewDidMoveToWindow {
    [super viewDidMoveToWindow];
    [timer invalidate];
    timer = nil;
    if (!self.window || !editor)
        return;
    __weak LXNativeCanvas *weakSelf = self;
    timer = [NSTimer timerWithTimeInterval:1. / 30
                                   repeats:YES
                                     block:^(NSTimer *t) {
                                       LXNativeCanvas *panel = weakSelf;
                                       if (panel && panel->editor->poll())
                                           panel.needsDisplay = YES;
                                     }];
    [[NSRunLoop mainRunLoop] addTimer:timer forMode:NSRunLoopCommonModes];
}
- (void)updateTrackingAreas {
    if (tracking)
        [self removeTrackingArea:tracking];
    tracking =
        [[NSTrackingArea alloc] initWithRect:self.bounds
                                     options:NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited |
                                             NSTrackingActiveInActiveApp | NSTrackingInVisibleRect
                                       owner:self
                                    userInfo:nil];
    [self addTrackingArea:tracking];
    [super updateTrackingAreas];
}
- (void)drawRect:(NSRect)dirty {
    if (!editor)
        return;
    using Pixels = relex::EditorPixels;
    constexpr size_t stride = Pixels::pixelWidth * 4;
    auto provider =
        CGDataProviderCreateWithData(nullptr, editor->paint(), stride * Pixels::pixelHeight, nullptr);
    if (!provider)
        return;
    auto color = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto frame = CGImageCreate(Pixels::pixelWidth, Pixels::pixelHeight, 8, 32, stride, color,
                               static_cast<CGBitmapInfo>(kCGBitmapByteOrder32Little) |
                                   static_cast<CGBitmapInfo>(kCGImageAlphaNoneSkipFirst),
                               provider, nullptr, false, kCGRenderingIntentDefault);
    CGColorSpaceRelease(color);
    CGDataProviderRelease(provider);
    if (!frame)
        return;
    auto context = NSGraphicsContext.currentContext.CGContext;
    CGContextSaveGState(context);
    CGContextTranslateCTM(context, 0, NSHeight(self.bounds));
    CGContextScaleCTM(context, 1, -1);
    CGContextSetInterpolationQuality(context, kCGInterpolationHigh);
    CGContextDrawImage(context, self.bounds, frame);
    CGContextRestoreGState(context);
    CGImageRelease(frame);
}
- (NSPoint)point:(NSEvent *)e {
    NSPoint p = [self convertPoint:e.locationInWindow fromView:nil];
    return NSMakePoint(p.x * lx::Width / std::max(1., self.bounds.size.width),
                       p.y * lx::Height / std::max(1., self.bounds.size.height));
}
- (void)mouseDown:(NSEvent *)e {
    [self.window makeFirstResponder:self];
    auto p = [self point:e];
    editor->down(p.x, p.y, e.clickCount == 2, e.modifierFlags & NSEventModifierFlagShift);
    self.needsDisplay = YES;
}
- (void)mouseMoved:(NSEvent *)e {
    auto p = [self point:e];
    editor->move(p.x, p.y, e.modifierFlags & NSEventModifierFlagShift);
    self.needsDisplay = YES;
}
- (void)mouseDragged:(NSEvent *)e {
    [self mouseMoved:e];
}
- (void)mouseUp:(NSEvent *)e {
    editor->up();
    self.needsDisplay = YES;
}
- (void)mouseExited:(NSEvent *)e {
    editor->leave();
    self.needsDisplay = YES;
}
- (void)scrollWheel:(NSEvent *)e {
    auto p = [self point:e];
    if (e.scrollingDeltaY)
        editor->wheel(p.x, p.y, e.scrollingDeltaY > 0 ? 1 : -1,
                      e.modifierFlags & NSEventModifierFlagShift);
    self.needsDisplay = YES;
}
- (BOOL)resignFirstResponder {
    editor->blur();
    self.needsDisplay = YES;
    return YES;
}
- (void)copy:(id)sender {
    auto selection = editor->selection();
    if (selection.empty())
        return;
    NSPasteboard *board = NSPasteboard.generalPasteboard;
    [board clearContents];
    [board setString:[NSString stringWithUTF8String:selection.c_str()] forType:NSPasteboardTypeString];
}
- (void)cut:(id)sender {
    auto selection = editor->selection();
    if (selection.empty())
        return;
    NSPasteboard *board = NSPasteboard.generalPasteboard;
    [board clearContents];
    if ([board setString:[NSString stringWithUTF8String:selection.c_str()]
                 forType:NSPasteboardTypeString])
        editor->cut();
    self.needsDisplay = YES;
}
- (void)paste:(id)sender {
    if (!editor->typing())
        return;
    NSString *text = [NSPasteboard.generalPasteboard stringForType:NSPasteboardTypeString];
    if (text && text.length <= 128 && text.UTF8String)
        editor->paste(text.UTF8String);
    self.needsDisplay = YES;
}
- (void)selectAll:(id)sender {
    if (editor->typing())
        editor->key(Key::All);
    self.needsDisplay = YES;
}
- (BOOL)handleShortcut:(NSEvent *)e {
    if (!(e.modifierFlags & NSEventModifierFlagCommand))
        return NO;
    BOOL shift = e.modifierFlags & NSEventModifierFlagShift;
    if (!editor->typing()) {
        if (e.keyCode != 40)
            return NO;
        editor->key(Key::Search);
    } else
        switch (e.keyCode) {
        case 0:
            [self selectAll:nil];
            break;
        case 7:
            [self cut:nil];
            break;
        case 8:
            [self copy:nil];
            break;
        case 9:
            [self paste:nil];
            break;
        case 6:
            editor->key(shift ? Key::Redo : Key::Undo);
            break;
        case 123:
            editor->key(Key::Home, shift);
            break;
        case 124:
            editor->key(Key::End, shift);
            break;
        default:
            return NO;
        }
    self.needsDisplay = YES;
    return YES;
}
- (BOOL)performKeyEquivalent:(NSEvent *)e {
    if (self.window.firstResponder == self && [self handleShortcut:e])
        return YES;
    return [super performKeyEquivalent:e];
}
- (void)keyDown:(NSEvent *)e {
    if ([self handleShortcut:e])
        return;
    bool shift = e.modifierFlags & NSEventModifierFlagShift;
    std::optional<Key> k;
    switch (e.keyCode) {
    case 123:
        k = Key::Left;
        break;
    case 124:
        k = Key::Right;
        break;
    case 125:
        k = Key::Down;
        break;
    case 126:
        k = Key::Up;
        break;
    case 116:
        k = Key::Prev;
        break;
    case 121:
        k = Key::Next;
        break;
    case 115:
        k = Key::Home;
        break;
    case 119:
        k = Key::End;
        break;
    case 36:
    case 76:
        k = Key::Enter;
        break;
    case 53:
        k = Key::Escape;
        break;
    case 51:
        k = Key::Backspace;
        break;
    case 117:
        k = Key::Delete;
        break;
    case 48:
        k = Key::Tab;
        break;
    }
    bool handled = k ? editor->key(*k, shift, e.modifierFlags & NSEventModifierFlagOption)
                     : e.characters.length == 1 && [e.characters characterAtIndex:0] < 128 &&
                           editor -> type([e.characters characterAtIndex:0]);
    if (handled)
        self.needsDisplay = YES;
    else
        [super keyDown:e];
}
@end
NSView *lx::makeView(Read b, Edit e, int zoomMs) {
    LXNativeCanvas *panel = [[LXNativeCanvas alloc] initWithFrame:NSMakeRect(0, 0, Width, Height)];
    panel->editor = std::make_unique<lx::Editor>(std::move(b), std::move(e), zoomMs);
    [panel setAccessibilityLabel:@"Lexodrom editor"];
    return panel;
}
