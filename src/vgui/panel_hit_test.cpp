// @decomp-flags /d2SSAOptimizer-
#include "panel_access.h"

using namespace PanelAccess;

// @decomp va=0x1404c7f00 symbol=Panel_IsWithin status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_IsWithin(Panel* self, int x, int y)
{
    auto mgr = g_Manager_14D40B358;
    auto methods = mgr->methods;
    bool popup = methods->IsPopup(mgr, self->methods->Handle(self));
    mgr = g_Manager_14D40B358;
    methods = mgr->methods;
    if (popup)
        return methods->Contains(mgr, self->methods->Handle(self), x, y);

    struct { int left, top, right, bottom; } r;
    methods->GetClipRect(mgr, self->methods->Handle(self), &r.left, &r.top, &r.right, &r.bottom);
    if (x < r.left)
        return false;
    if (y < r.top)
        return false;
    if (x >= r.right)
        return false;
    return y < r.bottom;
}
