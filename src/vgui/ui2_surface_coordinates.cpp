// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[169];
        void (*ScalePoint)(Surface*, int&, int&);
    }* methods;
};

struct Panel
{
    byte reserved[0x64];
    short clip[4];
    byte intervening[0x10];
    short inset[4];
};

extern "C" Surface* volatile g_pSurface_14D410958;

struct Coordinates
{
    float x, y, z;
};
}

// @decomp va=0x14052ae80 symbol=GetClipCoordinates_14052AE80 status=matched name=vgui::VPanel::vfunc_27 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetClipCoordinates_14052AE80(Panel* panel, int& x0, int& y0, int& x1, int& y1)
{
    x0 = panel->clip[0];
    y0 = panel->clip[1];
    x1 = panel->clip[2];
    const int bottom = panel->clip[3];
    Surface* surface = g_pSurface_14D410958;
    y1 = bottom;
    surface->methods->ScalePoint(surface, x0, y0);
    surface = g_pSurface_14D410958;
    surface->methods->ScalePoint(surface, x1, y1);
}

// @decomp va=0x14052aee0 symbol=GetInsetCoordinates_14052AEE0 status=matched name=vgui::VPanel::vfunc_28 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetInsetCoordinates_14052AEE0(Panel* panel, int& x0, int& y0, int& x1, int& y1)
{
    x0 = panel->inset[0];
    y0 = panel->inset[1];
    x1 = panel->inset[2];
    const int bottom = panel->inset[3];
    Surface* surface = g_pSurface_14D410958;
    y1 = bottom;
    surface->methods->ScalePoint(surface, x0, y0);
    surface = g_pSurface_14D410958;
    surface->methods->ScalePoint(surface, x1, y1);
}

// @decomp va=0x14053cb20 symbol=CoordinatesDiffer_14053CB20 status=matched name=sub_14053cb20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CoordinatesDiffer_14053CB20(const Coordinates* lhs, const Coordinates* rhs)
{
    return rhs->x != lhs->x || rhs->y != lhs->y || rhs->z != lhs->z;
}
