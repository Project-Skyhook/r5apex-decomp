#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: vgui::RuiScrollBar::vfunc_94 (RuiScrollBar_ApplySchemeSettings).
// ---------------------------------------------------------------------------

namespace
{
struct ScrollBar;
struct Scheme;
struct AxisControl
{
    struct Methods
    {
        void* reserved[241];
        bool (*IsVertical)(AxisControl*);
    }* methods;
};

struct ScrollBar
{
    struct Methods
    {
        void* (*GetVPanel)(ScrollBar*);
        void* reserved[25];
        int (*GetScheme)(ScrollBar*);
        bool (*IsProportional)(ScrollBar*);
    }* methods;
    byte pad[0x278];
    AxisControl* control;
};

struct Scheme
{
    struct Methods
    {
        void* reserved;
        const char* (*GetResource)(Scheme*, const char*);
    }* methods;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[11];
        void (*SetSize)(PanelSurface*, void*, int, int);
        void (*GetSize)(PanelSurface*, void*, int*, int*);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* reserved[15];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void Panel_ApplySchemeSettings_1404C98C0(ScrollBar*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int W13P_Panel_GetTall(ScrollBar*);
extern "C" void W13P_Panel_SetSize(ScrollBar*, int, int);
}

// @decomp va=0x140939560 symbol=RuiScrollBar_ApplySchemeSettings status=cleaned name=vgui::RuiScrollBar::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiScrollBar_ApplySchemeSettings(ScrollBar* bar, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(bar, scheme);
    const char* text = scheme->methods->GetResource(scheme, "ScrollBar.Wide");
    if (!text)
        return;
    int thickness = ParseInt_1411ADD80(text);
    if (bar->methods->IsProportional(bar))
    {
        SchemeManager* manager = g_SchemeManager_14D40B3A8;
        auto* methods = manager->methods;
        thickness = methods->Scale(manager, bar->methods->GetScheme(bar), thickness);
    }

    if (bar->control == nullptr || !bar->control->methods->IsVertical(bar->control))
    {
        int width, height;
        PanelSurface* surface = g_PanelSurface_14D40B358;
        auto* methods = surface->methods;
        methods->GetSize(surface, bar->methods->GetVPanel(bar), &width, &height);
        surface = g_PanelSurface_14D40B358;
        methods = surface->methods;
        const int updatedWidth = width;
        methods->SetSize(surface, bar->methods->GetVPanel(bar), updatedWidth, thickness);
    }
    else
        return W13P_Panel_SetSize(bar, thickness, W13P_Panel_GetTall(bar));
}
