// VGUI: updates sibling pin constraints for vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
    byte pad[0x108];
    const char* siblingName;
    byte siblingCorner, corner;
    byte pad2[6];
    s64 sibling;
};
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Panels*, void*, const char*);
        void* slots2[6];
        void (*Pin)(Panels*, void*, void*, byte, byte);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" Panel* FindSibling_1404C4E20(Panel*, const char*);
extern "C" void AssignHandle_1404CDEF0(s64*, Panel*);

static FORCEINLINE Panel* Resolve(s64 sibling)
{
    if (sibling != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, sibling);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404c9710 symbol=Panel_UpdateSibling_1404C9710 status=cleaned name=vgui::Panel::UpdateSiblingPin subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdateSibling_1404C9710(Panel* self)
{
    if (!self->siblingName)
    {
        auto panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        methods->Pin(panels, self->methods->Handle(self), nullptr, 0, 0);
        return;
    }

    if (!Resolve(self->sibling))
        AssignHandle_1404CDEF0(&self->sibling, FindSibling_1404C4E20(self, self->siblingName));
    if (Resolve(self->sibling))
    {
        auto sibling = Resolve(self->sibling);
        auto panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        auto target = sibling->methods->Handle(sibling);
        methods->Pin(panels, self->methods->Handle(self), target, self->corner, self->siblingCorner);
        return;
    }

    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pin(panels, self->methods->Handle(self), nullptr, 0, 0);
}
