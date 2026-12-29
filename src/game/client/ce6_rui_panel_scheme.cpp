#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RuiPanel::vfunc_94 (RuiPanel_ApplySchemeSettings).
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
    }* methods;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[57];
        void (*SetCursorPriority)(PanelSurface*, void*, int);
    }* methods;
};

struct Scheme
{
    struct Methods
    {
        void* reserved;
        const char* (*GetResource)(Scheme*, const char*);
    }* methods;
};

extern "C" void Panel_ApplySchemeSettings_1404C98C0(Panel*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" PanelSurface* g_PanelSurface_14D40B358;
}

// @decomp va=0x140938b50 symbol=RuiPanel_ApplySchemeSettings status=cleaned name=RuiPanel::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiPanel_ApplySchemeSettings(Panel* panel, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(panel, scheme);
    PanelSurface* surface = g_PanelSurface_14D40B358;
    auto* methods = surface->methods;
    int priority = ParseInt_1411ADD80(scheme->methods->GetResource(scheme, "RuiPanel.CursorPriority"));
    methods->SetCursorPriority(surface, panel->methods->GetVPanel(panel), priority);
}
