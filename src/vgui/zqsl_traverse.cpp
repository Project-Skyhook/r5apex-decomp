#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Surface_14D40B3B0;
extern "C" void* g_Panels_14D40B358;
extern "C" void* g_System_14D40B3B8;
extern "C" byte g_Transform_14D4108A8[];

struct Panel
{
    byte reserved[0x90];
    void* border;
    unsigned flags;
    byte reserved2[0x101 - 0x9c];
    byte mode;
    byte reserved3[6];
    byte transform;
    byte reserved4[0x204 - 0x109];
    float alpha;

    FORCEINLINE bool Test(unsigned bit) const
    {
        return (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> bit)) & 1) != 0;
    }

    template<unsigned slot>
    FORCEINLINE void Paint(void* handle, bool insets)
    {
        Call<0x58>(g_Surface_14D40B3B0, handle, insets);
        Call<slot>(this);
        Call<0x60>(g_Surface_14D40B3B0, handle);
    }
};
}

// @decomp va=0x1404c4130 symbol=PaintTraverse_1404C4130 status=cleaned name=vgui__Panel__PaintTraverse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintTraverse_1404C4130(Panel* self, bool repaint, bool popup, bool allowForce)
{
    void* panel = Call<0, void*>(self);
    if (!popup && Call<0x170, bool>(g_Panels_14D40B358, panel))
    {
        Call<0x390>(g_Surface_14D40B3B0, panel);
        return;
    }
    switch (self->mode)
    {
    case 1:
        if (Call<0x240, bool>(g_System_14D40B3B8))
            return;
        break;
    case 2:
        if (!Call<0x240, bool>(g_System_14D40B3B8))
            return;
        break;
    }
    byte transform = self->transform & 16;
    if (transform)
    {
        Call<0x188>(g_Surface_14D40B3B0);
        int x, y;
        auto* panels = g_Panels_14D40B358;
        auto* getPosition = *reinterpret_cast<void***>(panels) + 12;
        reinterpret_cast<void (*)(void*, void*, int*, int*)>(*getPosition)(panels, Call<0, void*>(self), &x, &y);
        Call<0x180>(g_Surface_14D40B3B0, g_Transform_14D4108A8, x, y);
    }
    float alpha = Call<0x448, float>(g_Surface_14D40B3B0);
    Call<0x440>(g_Surface_14D40B3B0, alpha * self->alpha * (1.0f / 255.0f));
    if (!repaint && allowForce && self->Test(1))
    {
        self->flags &= ~2u;
        repaint = true;
    }
    int clip[4];
    Call<0xB0>(g_Panels_14D40B358, panel, clip, clip + 1, clip + 2, clip + 3);
    if (clip[2] <= clip[0] || clip[3] <= clip[1])
        repaint = false;
    bool first = self->border ? Call<0x50, bool>(self->border) : false;
    if (repaint)
    {
        if (first && self->Test(2))
            self->Paint<0x440>(panel, false);
        if (self->Test(3))
            self->Paint<0x430>(panel, false);
        if (self->Test(4))
            self->Paint<0x438>(panel, true);
    }
    for (void* child = Call<0x120, void*>(g_Panels_14D40B358, panel); child;
         child = Call<0x130, void*>(g_Panels_14D40B358, child))
    {
        if (Call<0x350, bool>(g_Surface_14D40B3B0, child))
            Call<0x200>(g_Panels_14D40B358, child, repaint, popup, allowForce);
    }
    if (repaint)
    {
        if (self->border && !first && self->Test(2))
            self->Paint<0x440>(panel, false);
        if (self->Test(5))
            self->Paint<0x450>(panel, false);
    }
    Call<0x440>(g_Surface_14D40B3B0, alpha);
    if (transform)
        Call<0x190>(g_Surface_14D40B3B0);
    Call<0x208>(g_Surface_14D40B3B0, panel);
}
