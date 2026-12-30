#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[23];
        const char* (*Name)(Panel*);
        void* gap[0x628 / 8 - 25];
        bool (*IsColoredPanel)(Panel*);
    }* methods;
};
struct HudElement
{
    u8 pad[0x28];
    Panel* panel;
};
struct PanelManager
{
    struct Methods
    {
        void* reserved[14];
        float (*GetValue)(PanelManager*, void*);
    }* methods;
};

extern "C" PanelManager* g_Manager_14D40B358;
extern "C" void DevWarning_1408DDB70(const char*, ...);
}

// @decomp va=0x1409830e0 symbol=HudPanelValue_1409830E0 status=cleaned name=HudPanelValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudPanelValue_1409830E0(HudElement* self)
{
    if (!self->panel->methods->IsColoredPanel(self->panel))
    {
        DevWarning_1408DDB70("No ImagePanel element with name '%s'.", self->panel->methods->Name(self->panel));
        return 0.0f;
    }
    Panel* panel = self->panel;
    PanelManager* manager = g_Manager_14D40B358;
    return manager->methods->GetValue(manager, panel->methods->Handle(panel));
}
