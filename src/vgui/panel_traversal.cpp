#include "panel_access.h"

using namespace PanelAccess;

// @decomp va=0x1404ce0c0 symbol=Panel_SetEnabled status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetEnabled(Panel* self, bool enabled)
{
    auto manager = g_Manager_14D40B358;
    auto methods = manager->methods;
    methods->SetEnabled(manager, self->methods->Handle(self), enabled);
    for (int i = 0; i < ChildCount(self); ++i)
    {
        Panel* child = Child(self, i);
        if (child)
            child->methods->SetEnabled(child, enabled);
    }
    if (!enabled)
    {
        auto parent = self->methods->Parent(self);
        if (parent && parent->methods->CurrentFocus(parent) == self->methods->Handle(self))
            parent->methods->RequestFocus(parent, 0);
    }
}

namespace
{
struct PanelList { void** data; byte reserved[16]; int count; };
extern "C" bool Panel_IsModalAllowed(void*);
extern "C" void UtlVec8_AddToTail(PanelList*);
}

// @decomp va=0x1404d2760 symbol=Panel_CollectAtPoint status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_CollectAtPoint(void* self, PanelList* out, int x, int y, void* handle)
{
    auto manager = g_Manager_14D40B358;
    if (!manager->methods->Visible(manager, handle))
        return;
    if (Panel_IsModalAllowed(handle))
    {
        manager = g_Manager_14D40B358;
        if (manager->methods->Traverse(manager, handle, x, y, false))
        {
            int index = out->count;
            UtlVec8_AddToTail(out);
            out->data[index] = handle;
        }
    }

    manager = g_Manager_14D40B358;
    auto children = static_cast<PanelList*>(manager->methods->Children(manager, handle));
    int count = children->count;
    for (int i = 0; i < count; ++i)
        Panel_CollectAtPoint(self, out, x, y, children->data[i]);
}
