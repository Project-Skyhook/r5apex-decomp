#include "tier0/platform.h"
#include "panel_vector_remove.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetPanel)(Panel*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* pad00[18];
        void* (*PanelToHandle)(VGui*, void*);
    }* methods;
};
struct Holder
{
    byte pad00[0xa0];
    CUtlVector<void*> targets;
};
extern "C" VGui* g_VGui_14D40B3C0;
}

// @decomp va=0x1404c87b0 symbol=Panel_RemoveActionTarget status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_RemoveActionTarget(Holder* self, Panel* target)
{
    auto vgui = g_VGui_14D40B3C0;
    auto handle = vgui->methods->PanelToHandle(vgui, target->methods->GetPanel(target));
    FindAndRemove(self->targets, handle);
}
