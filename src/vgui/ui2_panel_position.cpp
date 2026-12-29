// Source Engine vgui: vgui::VPanel::GetScaledPanelPosition implementation.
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
    byte reserved[0x6c];
    short x, y;
};
extern "C" Surface* volatile g_pSurface_14D410958;
}

// @decomp va=0x14052adf0 symbol=GetScaledPanelPosition_14052ADF0 status=cleaned name=vgui::VPanel::GetScaledPanelPosition subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetScaledPanelPosition_14052ADF0(Panel* panel, int& x, int& y)
{
    x = panel->x;
    const int position = panel->y;
    Surface* surface = g_pSurface_14D410958;
    y = position;
    surface->methods->ScalePoint(surface, x, y);
}
