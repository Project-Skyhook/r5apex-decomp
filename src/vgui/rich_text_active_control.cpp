#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Control
{
    struct Methods
    {
        void* (*Handle)(Control*);
        void* pad08[37];
        void (*SetVisible)(Control*, bool);
    }* methods;
};
struct RichText
{
    byte pad00[0x314];
    int font;
    byte pad318[0x40];
    Control** controls;
    byte pad360[0x10];
    int count;
    byte pad374[0x4];
    int active;
};
struct Surface
{
    struct Methods
    {
        void* pad00[88];
        int (*GetFontTall)(Surface*, int);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* pad00[3];
        void (*GetPos)(Panel*, void*, int*, int*);
        void* pad20[7];
        void (*SetSize)(Panel*, void*, int, int);
    }* methods;
};
extern "C" Panel* g_Panel_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404dbb90 symbol=RichText_LayoutActiveControl status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_LayoutActiveControl(RichText* self, int width, int y)
{
    int index = self->active;
    if (index < 0 || index >= self->count)
        return;
    auto control = self->controls[index];
    if (!control)
        return;
    int left, top;
    auto panel = g_Panel_14D40B358;
    panel->methods->GetPos(panel, control->methods->Handle(control), &left, &top);
    auto surface = g_Surface_14D40B3B0;
    int tallInput = surface->methods->GetFontTall(surface, self->font);
    int tall = _mm_cvtsi128_si32(_mm_cvtsi32_si128(tallInput));

    int wide = 6 < width - left ? width - left : 6;
    panel = g_Panel_14D40B358;
    panel->methods->SetSize(panel, control->methods->Handle(control), wide, tall - top + y);
    control->methods->SetVisible(control, true);
    if (width - left <= 0)
    {
        --self->active;
        control->methods->SetVisible(control, false);
    }
}
