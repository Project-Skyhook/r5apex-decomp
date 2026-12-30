#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Color {
    u8 r, g, b, a;
};

struct VirtualObj {
    void** vtbl;
};
extern "C" {
    extern VirtualObj* g_pVGuiInput;
    extern VirtualObj* g_pVGuiPanel;
    extern VirtualObj* g_pVGuiSurface_14D40B3B0;
    s32 V_snwprintf_14047CAC0(wchar_t* dst, size_t maxLen, const wchar_t* fmt, ...);
}
static FORCEINLINE void** VT(void* p) { return *reinterpret_cast<void***>(p); }
}

// @decomp va=0x1404d2b30 size=388 symbol=DragPanel_PaintCount status=cleaned name=DragPanel_PaintCount subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DragPanel_PaintCount(u8* self) {
    VirtualObj* ip = g_pVGuiPanel;
    void** ipv = ip->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
    s32 w, h;
    reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x60 / 8])(ip, vp, w, h);
    s32 cx, cy;
    reinterpret_cast<void (*)(void*, s32&, s32&)>(g_pVGuiInput->vtbl[0x40 / 8])(g_pVGuiInput, cx, cy);
    s32 bw = (w < 80) ? w : 80;
    s32 bh = (h < 80) ? h : 80;
    cx -= bw >> 1;
    cy -= bh >> 1;
    VirtualObj* surf = g_pVGuiSurface_14D40B3B0;
    reinterpret_cast<void (*)(void*, Color)>(surf->vtbl[0x68 / 8])(surf, *reinterpret_cast<Color*>(self + 0x38));
    surf = g_pVGuiSurface_14D40B3B0;
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(surf->vtbl[0x98 / 8])(
        surf, cx, cy, cx + bw, cy + bh);
    u8* list = *reinterpret_cast<u8**>(self + 0x30);
    s32 count = *reinterpret_cast<s32*>(list + 0x50);
    if (count > 1) {
        surf = g_pVGuiSurface_14D40B3B0;
        reinterpret_cast<void (*)(void*, Color)>(surf->vtbl[0xC0 / 8])(surf, *reinterpret_cast<Color*>(self + 0x38));
        surf = g_pVGuiSurface_14D40B3B0;
        reinterpret_cast<void (*)(void*, s32)>(surf->vtbl[0xB0 / 8])(surf, *reinterpret_cast<s32*>(self + 0x5C));
        surf = g_pVGuiSurface_14D40B3B0;
        reinterpret_cast<void (*)(void*, s32, s32)>(surf->vtbl[0xD0 / 8])(surf, cx + 5, cy + 2);
        wchar_t buf[64];
        V_snwprintf_14047CAC0(buf, 64, L"[ %i ]", *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x30) + 0x50));
        s32 len = static_cast<s32>(wcslen(buf));
        reinterpret_cast<void (*)(void*, const wchar_t*, s64)>(g_pVGuiSurface_14D40B3B0->vtbl[0xF0 / 8])(g_pVGuiSurface_14D40B3B0, buf, len);
    }
}
