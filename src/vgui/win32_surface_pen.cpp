#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VGuiDC
{
    u8    pad_00[0x08];
    void* m_hDC; // +0x08
};

struct VGuiPlatform
{
    struct Methods
    {
        void* reserved[2];
        VGuiDC* (*GetDC)(VGuiPlatform*);
    }* methods;
};

struct Win32Surface
{
    u8            pad_00[0x58];
    VGuiPlatform* m_pPlatform; // +0x58
    u8            pad_60[0xF8];
    void*         m_hPen;    // +0x158
};
struct ColorVal
{
    u8 r, g, b, a;
};
extern "C"
{
    __declspec(dllimport) void* __stdcall CreatePen(int, int, u32);
    __declspec(dllimport) void* __stdcall SelectObject(void*, void*);
    __declspec(dllimport) int __stdcall DeleteObject(void*);
}
}

// @decomp va=0x1405159e0 symbol=Surface_CreatePen status=cleaned name=Surface_CreatePen subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Surface_CreatePen(Win32Surface* self, ColorVal c)
{
    void* oldPen = self->m_hPen;
    u32 green = _mm_cvtsi128_si32(_mm_cvtsi32_si128(c.g << 8));
    u32 blue = c.b << 16;
    u32 rgb = green | blue | c.r;
    void* newPen = CreatePen(0, 0, rgb);
    self->m_hPen = newPen;
    if (newPen)
    {
        VGuiDC* dc = self->m_pPlatform->methods->GetDC(self->m_pPlatform);
        SelectObject(dc->m_hDC, newPen);
    }
    if (oldPen)
        DeleteObject(oldPen);
}
