#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
namespace ClientFocusPanel
{
struct Panel;
struct Focus
{
    struct Table
    {
        void* reserved[8];
        Panel* (*Get)(Focus*);
        void (*Set)(Focus*, void*, int);
    }* methods;
};
struct Panel
{
    struct Table
    {
        void* (*GetVPanel)(Panel*);
        void* pad[20];
        void* (*GetFocus)(Panel*);
        void* pad2[17];
        bool (*IsVisible)(Panel*);
        void* pad3[24];
        bool (*IsPopup)(Panel*);
    }* methods;
    byte pad[0x288 - 8];
    Focus focus;
    byte pad2[0x328 - 0x290];
    s64 excluded;
};
struct Registry
{
    struct Table
    {
        void* reserved[19];
        void* (*Find)(Registry*, s64);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* reserved[33];
        int (*GetChildCount)(Surface*, void*);
        void* (*GetChild)(Surface*, void*, int);
        void* reserved2[43];
        Panel* (*GetPanel)(Surface*, void*, const char*);
    }* methods;
};
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];
static FORCEINLINE Panel* Lookup(s64 handle)
{
    if (handle != -1)
    {
        auto* gui = g_VGui_14D40B3C0;
        void* entry = gui->methods->Find(gui, handle);
        if (entry)
        {
            auto* surface = g_PanelSurface_14D40B358;
            return surface->methods->GetPanel(surface, entry, g_Module_167F4FAF0);
        }
    }
    return nullptr;
}


// @decomp va=0x14092d840 symbol=FindFocusedPanel_14092D840 status=cleaned name=BaseModUI::CBaseModPanel::FindFocusedPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindFocusedPanel_14092D840(Panel* self)
{
    Focus* focus = &self->focus;
    if (!focus->methods->Get(focus))
    {
        for (int index = 0; ; ++index)
        {
            Surface* system = g_PanelSurface_14D40B358;
            int count = system ? system->methods->GetChildCount(system, self->methods->GetVPanel(self)) : 0;
            if (index >= count)
                break;
            u64 surfaceAddress;
            _addcarry_u64(0, reinterpret_cast<u64>(g_PanelSurface_14D40B358), 0, &surfaceAddress);
            system = reinterpret_cast<Surface*>(surfaceAddress);
            auto* methods = system->methods;
            void* child = methods->GetChild(system, self->methods->GetVPanel(self), index);
            Panel* panel = methods->GetPanel(system, child, g_Module_167F4FAF0);
            if (panel->methods->IsVisible(panel) && panel != Lookup(self->excluded))
            {
                focus->methods->Set(focus, panel->methods->GetVPanel(panel), 0);
                if (focus->methods->Get(focus))
                    break;
            }
        }
    }
    u64 result;
    _addcarry_u64(0, reinterpret_cast<u64>(focus->methods->Get(focus)), 0, &result);
    auto* panel = reinterpret_cast<Panel*>(result);
    if (panel == self || !panel || panel->methods->IsPopup(panel))
        return nullptr;
    if (auto* child = panel->methods->GetFocus(panel))
        return child;
    return panel->methods->GetVPanel(panel);
}
}
