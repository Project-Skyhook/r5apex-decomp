// Source Engine: Surface cursor bounds check helper.
#include "tier0/platform.h"

struct Surface_w6cps { void (**vtable)(); };

struct MatSurface_w6cps
{
    u8 pad00[0x10280];
    u8 hasCustomSize;
    u8 pad10281[3];
    s32 customW;
    s32 customH;
};

extern "C" {
    extern Surface_w6cps* g_pInput_14d40b380;
    extern Surface_w6cps* g_pScreen_14d40b320;
}

// @decomp va=0x140548ec0 symbol=CMatSystemSurface_vfunc124_548ec0 status=cleaned name=CMatSystemSurface::vfunc_124 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_vfunc124_548ec0(MatSurface_w6cps* self)
{
    s32 x, y;
    typedef void (*GetFn)(Surface_w6cps*, s32*, s32*);
    reinterpret_cast<GetFn>(g_pInput_14d40b380->vtable[0x120 / 8])(g_pInput_14d40b380, &x, &y);
    s32 w, h;
    if (self->hasCustomSize)
    {
        w = self->customW;
        h = self->customH;
    }
    else
    {
        // Slot order matches original frame layout; swap restores (w, h) to match (arg2, arg3).
        reinterpret_cast<GetFn>(g_pScreen_14d40b320->vtable[0x1c8 / 8])(g_pScreen_14d40b320, &h, &w);
        s32 t = w;
        w = h;
        h = t;
    }
    return x >= 0 && x <= w && y >= 0 && y <= h;
}
