// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stdlib.h>

// --- Merged from ui2_surface_coordinates.cpp ---
namespace src_u0 {
// Source Engine vgui: vgui::VPanel::GetClipCoordinates, vgui::VPanel::GetInsetCoordinates, and CoordinatesDiffer helpers.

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

// @decomp va=0x14052ae80 symbol=GetClipCoordinates_14052AE80 status=cleaned name=vgui::VPanel::GetClipCoordinates subsys=vgui_and_input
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

// @decomp va=0x14052aee0 symbol=GetInsetCoordinates_14052AEE0 status=cleaned name=vgui::VPanel::GetInsetCoordinates subsys=vgui_and_input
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

// @decomp va=0x14053cb20 symbol=CoordinatesDiffer_14053CB20 status=cleaned name=CoordinatesDiffer subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CoordinatesDiffer_14053CB20(const Coordinates* lhs, const Coordinates* rhs)
{
    return rhs->x != lhs->x || rhs->y != lhs->y || rhs->z != lhs->z;
}
} // namespace src_u0

// --- Merged from ui2_system_run_frame.cpp ---
namespace src_u1 {
// Source Engine vgui: CSystem::RunFrame implementation.

namespace
{
struct System
{
    struct Methods
    {
        void* reserved[5];
        double (*GetTime)(System*);
        int (*GetTimeMillis)(System*);
    }* methods;
    bool trackCursor;
    byte fields[0x17];
    double activityTime;
    int lastX;
    int lastY;
    double frameTime;
};
struct Input
{
    struct Methods
    {
        void* reserved[8];
        void (*GetCursorPosition)(Input*, int*, int*);
    }* methods;
};
extern "C" Input g_Input_1641E58D0;
}

// @decomp va=0x140511be0 symbol=RunSystemFrame_140511BE0 status=cleaned name=CSystem::RunFrame subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RunSystemFrame_140511BE0(System* self)
{
    self->frameTime = self->methods->GetTime(self);
    if (self->trackCursor)
    {
        int x, y;
        g_Input_1641E58D0.methods->GetCursorPosition(&g_Input_1641E58D0, &x, &y);
        if (abs(x - self->lastY - self->lastX + y) > 50)
        {
            const double time = self->methods->GetTimeMillis(self);
            self->lastX = x;
            self->lastY = y;
            self->activityTime = time / 1000.0;
        }
    }
}
} // namespace src_u1
