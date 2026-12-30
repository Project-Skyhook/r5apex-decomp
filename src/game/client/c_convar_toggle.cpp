#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

namespace
{
struct ToggleButton
{
    struct Methods
    {
        void* pad[0x8F0 / 8];
        void (*SetSelected)(ToggleButton*, bool);
    }* methods;
    byte pad[0x498 - 8];
    const char* name;
    bool selected;
};
}

extern "C" void Panel_DrawInset(void*);

// @decomp va=0x140923720 symbol=CCvarToggleCheckButton_Paint_140923720 status=cleaned name=CCvarToggleCheckButton::Paint subsys=client_entities
extern "C" DECOMP_NOINLINE void CCvarToggleCheckButton_Paint_140923720(ToggleButton* self)
{
    if (!self->name || !*self->name)
        return Panel_DrawInset(self);

    ConVar* var = g_Cvars_14D40B348
        ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, self->name)
        : &g_EmptyCvar_141F0A360;
    IConVar* obj = var;
    if (!obj)
        obj = &g_EmptyCvar_141F0A360;
    if (obj == &g_EmptyCvar_141F0A360)
    {
        if (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F)
            g_WarnMissing_1427D7D3F = false;
        return;
    }
    bool selected = static_cast<ConVar*>(obj)->value != 0;
    if (selected != self->selected)
    {
        self->methods->SetSelected(self, selected);
        self->selected = selected;
    }
    Panel_DrawInset(self);
}
