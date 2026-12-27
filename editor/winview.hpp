#pragma once
#include "editor.hpp"
#include <windows.h>
#include <cstring>
#include <windowsx.h>
#include "public.sdk/source/main/moduleinit.h"
extern HINSTANCE ghInst;
namespace lx {
inline constexpr wchar_t nativeClass[] = L"Lexodrom.VST3.Native." LEXODROM_VERSION;
static Steinberg::ModuleTerminator unregisterWindow([] { UnregisterClassW(nativeClass, ghInst); });
struct Window {
    Editor editor;
    HWND hwnd = nullptr;
    HDC cached = nullptr;
    HBITMAP bitmap = nullptr;
    int remainder = 0;
    bool valid = false;
    Window(std::shared_ptr<Bank> b, Edit edit, std::shared_ptr<int> zoom)
        : editor(
              [b](Display &d) {
                  d.read(*b);
                  return true;
              },
              std::move(edit), *zoom) {}
    ~Window() {
        close();
        if (cached)
            DeleteDC(cached);
        if (bitmap)
            DeleteObject(bitmap);
    }
    bool attach(HWND parent) {
        WNDCLASSW wc{};
        wc.style = CS_DBLCLKS;
        wc.lpfnWndProc = events;
        wc.hInstance = ghInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = nativeClass;
        if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            return false;
        hwnd = CreateWindowExW(0, nativeClass, L"Lexodrom", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, Width,
                               Height, parent, nullptr, ghInst, this);
        if (!hwnd || !SetTimer(hwnd, 1, 33, nullptr)) {
            close();
            return false;
        }
        ShowWindow(hwnd, SW_SHOW);
        return true;
    }
    void close() {
        if (hwnd) {
            KillTimer(hwnd, 1);
            DestroyWindow(hwnd);
            hwnd = nullptr;
        }
    }
    void redraw() {
        valid = false;
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    void draw(HDC dc) {
        if (!cached) {
            bitmap = CreateCompatibleBitmap(dc, Width, Height);
            if (bitmap) {
                cached = CreateCompatibleDC(dc);
                if (cached)
                    SelectObject(cached, bitmap);
            }
        }
        if (!valid || !cached) {
            auto to = cached ? cached : dc;
            BITMAPINFO info{};
            info.bmiHeader = {sizeof(BITMAPINFOHEADER), Width * 2, -Height * 2, 1, 32, BI_RGB};
            SetStretchBltMode(to, HALFTONE);
            SetBrushOrgEx(to, 0, 0, nullptr);
            auto lines = StretchDIBits(to, 0, 0, Width, Height, 0, 0, Width * 2, Height * 2,
                                       editor.paint(), &info, DIB_RGB_COLORS, SRCCOPY);
            valid = lines > 0;
        }
        if (cached && valid)
            BitBlt(dc, 0, 0, Width, Height, cached, 0, 0, SRCCOPY);
    }
    static bool clipboard(HWND h, Editor &e, UINT command) {
        if (!e.typing() || !OpenClipboard(h))
            return false;
        struct Close {
            ~Close() { CloseClipboard(); }
        } close;
        if (command == WM_PASTE) {
            HANDLE data = GetClipboardData(CF_UNICODETEXT);
            if (!data)
                return false;
            auto text = static_cast<const wchar_t *>(GlobalLock(data));
            if (!text)
                return false;
            size_t length = 0, limit = std::min<size_t>(129, GlobalSize(data) / sizeof(wchar_t));
            while (length < limit && text[length])
                ++length;
            char bytes[512];
            int n = length < limit
                        ? WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text, int(length), bytes,
                                              sizeof bytes, nullptr, nullptr)
                        : 0;
            GlobalUnlock(data);
            return n > 0 && e.paste(std::string_view(bytes, n));
        }
        auto selected = e.selection();
        if (selected.empty())
            return false;
        std::wstring text(selected.begin(), selected.end());
        size_t bytes = (text.size() + 1) * sizeof(wchar_t);
        HANDLE data = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (!data)
            return false;
        void *ptr = GlobalLock(data);
        if (!ptr) {
            GlobalFree(data);
            return false;
        }
        std::memcpy(ptr, text.c_str(), bytes);
        GlobalUnlock(data);
        if (!EmptyClipboard() || !SetClipboardData(CF_UNICODETEXT, data)) {
            GlobalFree(data);
            return false;
        }
        if (command == WM_CUT)
            e.cut();
        return true;
    }
    static LRESULT CALLBACK events(HWND h, UINT m, WPARAM w, LPARAM l) {
        if (m == WM_NCCREATE)
            SetWindowLongPtrW(
                h, GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(reinterpret_cast<CREATESTRUCTW *>(l)->lpCreateParams));
        auto *self = reinterpret_cast<Window *>(GetWindowLongPtrW(h, GWLP_USERDATA));
        if (!self)
            return DefWindowProcW(h, m, w, l);
        auto &e = self->editor;
        int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
        bool fine = GetKeyState(VK_SHIFT) < 0;
        switch (m) {
        case WM_NCDESTROY:
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            self->hwnd = nullptr;
            return DefWindowProcW(h, m, w, l);
        case WM_PRINTCLIENT:
            self->draw(reinterpret_cast<HDC>(w));
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            auto dc = BeginPaint(h, &ps);
            self->draw(dc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_TIMER:
            if (e.poll())
                self->redraw();
            return 0;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, h, 0};
            TrackMouseEvent(&track);
            e.move(x, y, fine);
            break;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            SetFocus(h);
            SetCapture(h);
            e.down(x, y, m == WM_LBUTTONDBLCLK, fine);
            break;
        case WM_LBUTTONUP:
            e.up();
            if (GetCapture() == h)
                ReleaseCapture();
            break;
        case WM_CAPTURECHANGED:
            e.up();
            break;
        case WM_MOUSELEAVE:
            e.leave();
            break;
        case WM_KILLFOCUS:
            e.blur();
            break;
        case WM_MOUSEWHEEL: {
            POINT p{x, y};
            ScreenToClient(h, &p);
            self->remainder += GET_WHEEL_DELTA_WPARAM(w);
            int step = self->remainder / WHEEL_DELTA;
            self->remainder %= WHEEL_DELTA;
            if (step)
                e.wheel(p.x, p.y, step, fine);
            break;
        }
        case WM_GETDLGCODE:
            return DLGC_WANTCHARS | DLGC_WANTARROWS | (e.typing() ? DLGC_WANTALLKEYS : 0);
        case WM_COPY:
        case WM_CUT:
        case WM_PASTE:
            clipboard(h, e, m);
            break;
        case WM_UNDO:
            e.key(Key::Undo);
            break;
        case WM_KEYDOWN: {
            bool control = GetKeyState(VK_CONTROL) < 0;
            if (e.typing() && control && (w == 'V' || w == 'C' || w == 'X')) {
                clipboard(h, e, w == 'V' ? WM_PASTE : w == 'C' ? WM_COPY : WM_CUT);
                break;
            }
            std::optional<Key> key;
            switch (w) {
            case VK_UP:
                key = Key::Up;
                break;
            case VK_DOWN:
                key = Key::Down;
                break;
            case VK_LEFT:
                key = Key::Left;
                break;
            case VK_RIGHT:
                key = Key::Right;
                break;
            case VK_HOME:
                key = Key::Home;
                break;
            case VK_END:
                key = Key::End;
                break;
            case VK_PRIOR:
                key = Key::Prev;
                break;
            case VK_NEXT:
                key = Key::Next;
                break;
            case VK_RETURN:
                key = Key::Enter;
                break;
            case VK_ESCAPE:
                key = Key::Escape;
                break;
            case VK_BACK:
                key = Key::Backspace;
                break;
            case VK_DELETE:
                key = Key::Delete;
                break;
            case VK_TAB:
                key = Key::Tab;
                break;
            case 'K':
                if (GetKeyState(VK_CONTROL) < 0)
                    key = Key::Search;
                break;
            case 'A':
                if (GetKeyState(VK_CONTROL) < 0)
                    key = Key::All;
                break;
            case 'Z':
            case 'Y':
                if (control)
                    key = w == 'Y' || fine ? Key::Redo : Key::Undo;
                break;
            }
            if (!key || !e.key(*key, fine, control))
                return DefWindowProcW(h, m, w, l);
            break;
        }
        case WM_CHAR:
            if (w < 128 && e.type(char(w)))
                break;
            return DefWindowProcW(h, m, w, l);
        default:
            return DefWindowProcW(h, m, w, l);
        }
        if (self->hwnd)
            self->redraw();
        return 0;
    }
};
} // namespace lx
