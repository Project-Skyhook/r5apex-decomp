// VGUI: performs recursive hit-testing across child panels and popups.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[38];
        bool (*Visible)(Panel*);
        void* slots2[104];
        bool (*MouseEnabled)(Panel*);
    }* methods;
    byte pad[0x90];
    unsigned flags;
};
struct Children
{
    void** items;
    byte pad[16];
    int count;
};
struct Panels
{
    struct Methods
    {
        void* slots[35];
        Children* (*List)(Panels*, void*);
        void* slots2[7];
        bool (*Popup)(Panels*, void*);
        void* slots3[22];
        void* (*Traverse)(Panels*, void*, int, int, bool);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" bool Contains_1404C7F00(Panel*, int, int);
static FORCEINLINE Children* List(Panel* self)
{
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    return methods->List(panels, self->methods->Handle(self));
}
static FORCEINLINE void* Hit(Children* children, int last, int x, int y, bool popup, bool traversePopups)
{
    for (int i = last; i >= 0; --i)
    {
        auto child = children->items[i];
        bool isPopup = g_Panels_14D40B358->methods->Popup(g_Panels_14D40B358, child);
        if (popup ? isPopup : !isPopup)
        {
            if (auto hit = g_Panels_14D40B358->methods->Traverse(g_Panels_14D40B358, child, x, y, traversePopups))
                return hit;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c7fd0 symbol=Panel_IsWithinTraverse_1404C7FD0 status=cleaned name=vgui::Panel::IsWithinTraverse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_IsWithinTraverse_1404C7FD0(Panel* self, int x, int y, bool popups)
{
    if (!self->methods->Visible(self) || !self->methods->MouseEnabled(self))
        return nullptr;
    if (popups)
    {
        auto children = List(self);
        int last = children->count - 1;
        if (auto hit = Hit(children, last, x, y, true, true))
            return hit;
        if (auto hit = Hit(children, last, x, y, false, true))
            return hit;
        if (!((byte)(self->flags >> 15) & 1) && Contains_1404C7F00(self, x, y))
            return self->methods->Handle(self);
    }
    else if (Contains_1404C7F00(self, x, y))
    {
        auto children = List(self);
        if (auto hit = Hit(children, children->count - 1, x, y, false, false))
            return hit;
        if (!((byte)(self->flags >> 15) & 1))
            return self->methods->Handle(self);
    }
    return nullptr;
}
