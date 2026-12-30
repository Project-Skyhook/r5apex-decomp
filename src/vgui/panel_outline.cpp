#include "panel_access.h"

using namespace PanelAccess;

namespace
{
struct PanelSelection { byte pad[24]; int count; };
struct Surface
{
    struct Methods
    {
        void* pad[13];
        void (*SetColor)(Surface*, u32);
        void* pad70[5];
        void (*Outline)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404d2cc0 symbol=Panel_DrawDoubleOutline status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_DrawDoubleOutline(Panel* self, void*, PanelSelection* selection)
{
    if (!selection->count)
        return;
    int px, py, w, h;
    GetSize(self, w, h);
    GetAbsPos(self, px, py);
    int x = px, y = py;
    auto surface = g_Surface_14D40B3B0;
    surface->methods->SetColor(surface, self->color);
    surface = g_Surface_14D40B3B0;
    surface->methods->Outline(surface, x, y, x + w, y + h);
    surface = g_Surface_14D40B3B0;
    surface->methods->Outline(surface, x + 1, y + 1, x + w - 1, y + h - 1);
}
