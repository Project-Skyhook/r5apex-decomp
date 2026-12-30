// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TextImage
{
    struct Methods
    {
        void* reserved[39];
        int (*Font)(TextImage*);
    }* methods;
};
struct Frame
{
    struct Methods
    {
        void* (*Handle)(Frame*);
        void* pad[4];
        void (*Layout)(Frame*);
    }* methods;
    byte pad08[0x2f0];
    TextImage* caption;
    byte pad300[0x80];
    int inset, top;
    byte pad388[0x14];
    byte flags, style;
    byte pad39E[10];
    int border;
};
struct Surface
{
    struct Methods
    {
        void* pad[62];
        void (*SetTitle)(Surface*, void*, const wchar_t*);
        void* pad1F8[25];
        int (*FontTall)(Surface*, int);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* pad[12];
        void (*GetSize)(Manager*, void*, int*, int*);
    }* methods;
};
extern "C" Manager* g_Manager_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404a60e0 symbol=Frame_GetClientArea status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_GetClientArea(Frame* self, int* x, int* y, int* w, int* h)
{
    *x = self->inset;
    *y = 0;
    auto manager = g_Manager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, self->methods->Handle(self), w, h);
    if (self->flags & 0x20)
    {
        auto image = self->caption;
        auto surface = g_Surface_14D40B3B0;
        auto table = surface->methods;
        int fontHeight = table->FontTall(surface, image->methods->Font(image));
        int extra = (self->style & 8) ? 0 : self->top;
        extra += self->border;
        int padding = (self->style & 8) ? 1 : 8;
        int top = padding;
        top += fontHeight;
        _ReadBarrier();
        top += extra;
        *y = top;
        *h -= top + extra;
    }
    if (self->style & 8)
        *h -= 5;
    *w -= *x + self->inset;
}
