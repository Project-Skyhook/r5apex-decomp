// VGui: panel sizing/layout and button state update helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[62];
        bool (*Enabled)(Panel*);
        void* slots1[188];
        void (*Layout)(Panel*);
        void* slots2[56];
        void (*SetState)(Panel*, int, bool);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(Manager*, void*, int, int);
    }* methods;
};
extern "C" Manager* g_PanelManager_14D40B358;
}

// @decomp va=0x1404e53b0 symbol=Panel_SizeAndLayout_1404E53B0 status=cleaned name=Panel_SizeAndLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SizeAndLayout_1404E53B0(Panel* self, int wide, int tall)
{
    auto manager = g_PanelManager_14D40B358;
    manager->methods->SetSize(manager, self->methods->Handle(self), wide, tall);
    self->methods->Layout(self);
}

// @decomp va=0x140497fc0 symbol=Button_UpdateStates_140497FC0 status=cleaned name=Button_UpdateStates subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateStates_140497FC0(Panel* panel)
{
    if (panel->methods->Enabled(panel))
    {
        panel->methods->SetState(panel, 1, true);
        panel->methods->SetState(panel, 3, false);
        panel->methods->SetState(panel, 2, false);
    }
    else
    {
        panel->methods->SetState(panel, 1, false);
        panel->methods->SetState(panel, 3, false);
        panel->methods->SetState(panel, 2, true);
    }
}
