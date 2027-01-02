#include "tier0/pointer_bits.h"
#include "vgui/panel_access.h"

using namespace PanelAccess;

// @decomp va=0x14049fab0 symbol=Panel_FindHotkey status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_FindHotkey(Panel* self, u16 key)
{
    if (!self->methods->IsVisible(self) || !self->methods->CanDraw(self))
        return nullptr;
    for (int i = 0;; ++i)
    {
        auto mgr = g_Manager_14D40B358;
        int count;
        if (mgr)
        {
            count = mgr->methods->ChildCount(mgr, self->methods->Handle(self));
            mgr = PointerOps::ThroughSimd(g_Manager_14D40B358);
        }
        else
            count = 0;
        if (i >= count)
            break;

        auto methods = mgr->methods;
        auto handle = methods->Child(mgr, self->methods->Handle(self), i);
        Panel* child = methods->Resolve(mgr, handle, g_Module_167F4FAF0);
        Panel* hit = child->methods->Hotkey(child, key);
        if (hit && hit->methods->IsVisible(hit) && hit->methods->CanDraw(hit))
            return hit;
    }
    return nullptr;
}
