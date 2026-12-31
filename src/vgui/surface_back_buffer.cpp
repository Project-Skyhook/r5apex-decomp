#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SurfaceWindow
{
    void* hwnd;
    void* hdc;
    void* windowDC;
    void* memoryDC;
    u8 pad20[0x10];
    void* bitmap;
    s32 w;
    s32 h;
};

struct SurfaceWinInfoVtbl
{
    void* pad0[2];
    SurfaceWindow* (*GetWindow)(void* self);
    void* pad3[15];
    void (*GetSize)(void* self, s32* w, s32* h);
};
struct SurfaceWinInfo { SurfaceWinInfoVtbl* vtbl; };
extern "C"
{
    __declspec(dllimport) int DeleteObject(void*);
    __declspec(dllimport) void* GetDC(void*);
    __declspec(dllimport) void* CreateCompatibleBitmap(void*, int, int);
    __declspec(dllimport) int DeleteDC(void*);
    __declspec(dllimport) void* SelectObject(void*, void*);
    __declspec(dllimport) void* CreateCompatibleDC(void*);
    __declspec(dllimport) int ReleaseDC(void*, void*);
}
}

// @decomp va=0x140517920 symbol=Surface_ResizeBuffer status=cleaned name=CWin32Surface::vfunc_107 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Surface_ResizeBuffer(void*, SurfaceWinInfo* win)
{
    if (!win || !win->vtbl->GetWindow(win))
    {
        _ReadBarrier();
        return true;
    }

    SurfaceWindow* sw = win->vtbl->GetWindow(win);
    s32 w, h;
    win->vtbl->GetSize(win, &w, &h);
    if (w > sw->w || h > sw->h || w < sw->w - 200 || h < sw->h - 200)
    {
        if (sw->bitmap)
            DeleteObject(sw->bitmap);
        sw->windowDC = GetDC(sw->hwnd);
        sw->bitmap = CreateCompatibleBitmap(sw->windowDC, w + 100, h + 100);
        sw->w = w + 100;
        sw->h = h + 100;
        if (sw->memoryDC)
            DeleteDC(sw->memoryDC);
        SelectObject(sw->hdc, sw->bitmap);
        sw->memoryDC = CreateCompatibleDC(sw->hdc);
        ReleaseDC(sw->hwnd, sw->windowDC);
        sw->windowDC = nullptr;

        return true;
    }

    return true;
}

// @decomp va=0x14053e5d0 symbol=MatSystemSurface_SupportsFeature status=cleaned name=CMatSystemSurface::SupportsFeature subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool MatSystemSurface_SupportsFeature(void*, s32 cap)
{
    if (cap > 0)
        return cap <= 2 || cap == 6;
    return false;
}

// @decomp va=0x14053e5f0 size=25 status=cleaned symbol=MatSystemSurface_SupportsExtendedFeature subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool MatSystemSurface_SupportsExtendedFeature(void* /*self*/, s32 cap)
{
    if (cap > 0)
        return cap <= 2 || static_cast<unsigned>(cap) == 3u || cap == 6;
    return false;
}
