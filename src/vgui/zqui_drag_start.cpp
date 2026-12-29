// VGUI: initiates panel drag tracking in vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Drag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[49];
        bool (*HasParent)(Panel*, void*);
        void* pad2[101];
        bool (*CanDrag)(Panel*);
        void* pad3[11];
        Drag* (*DragInfo)(Panel*);
        void* pad4[9];
        Panel* (*DragPanel)(Panel*);
        void* pad5[31];
        void (*Start)(Panel*);
        void* unused;
        void (*End)(Panel*, bool, int, bool);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Panels*, void*, const char*);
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
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE Panel* Current()
{
    if (g_DraggingSlider_1417386C8 != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, g_DraggingSlider_1417386C8);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404d2db0 symbol=Panel_StartDrag_1404D2DB0 status=cleaned name=vgui::Panel::StartDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_StartDrag_1404D2DB0(Panel* self)
{
    if (Current())
    {
        auto old = Current();
        auto parent = &self->methods->HasParent;
        if ((*parent)(self, old->methods->Handle(old)))
            return;
        old = Current();
        bool moved = old->methods->DragInfo(old)->moved;
        old = Current();
        old->methods->End(old, true, -1, false);
        if (moved)
            return;
    }
    if (auto panel = self->methods->DragPanel(self))
    {
        auto info = panel->methods->DragInfo(panel);
        if (info && panel->methods->CanDrag(panel) && !info->dragging)
            panel->methods->Start(panel);
    }
}
