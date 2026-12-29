#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::FlyoutMenu::vfunc_94 (FlyoutMenu_ApplySchemeSettings).
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
        void* reserved[23];
        const char* (*GetName)(Panel*);
        void* pad[13];
        void (*SetVisible)(Panel*, bool);
        void* unused[38];
        void (*SetInputEnabled)(Panel*, bool);
    }* methods;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[2];
        void (*SetPos)(PanelSurface*, void*, int, int);
        void (*GetPos)(PanelSurface*, void*, int*, int*);
        void* pad[7];
        void (*SetSize)(PanelSurface*, void*, int, int);
        void (*GetSize)(PanelSurface*, void*, int*, int*);
        void* unused[20];
        int (*GetChildCount)(PanelSurface*, void*);
        void* (*GetChild)(PanelSurface*, void*, int);
        void* extra[43];
        Panel* (*ResolvePanel)(PanelSurface*, void*, const char*);
    }* methods;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_ButtonType_142883450[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int ChildCount(Panel* panel)
{
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface)
    {
        auto* methods = surface->methods;
        return methods->GetChildCount(surface, panel->methods->GetVPanel(panel));
    }
    return 0;
}

static FORCEINLINE Panel* ChildAt(Panel* panel, int index)
{
    PanelSurface* surface = g_PanelSurface_14D40B358;
    auto* methods = surface->methods;
    void* child = methods->GetChild(surface, panel->methods->GetVPanel(panel), index);
    return methods->ResolvePanel(surface, child, g_ClientModule_167F4FAF0);
}

static FORCEINLINE void QuerySize(Panel* panel, int* width, int* height)
{
    PanelSurface* surface = g_PanelSurface_14D40B358;
    auto* methods = surface->methods;
    methods->GetSize(surface, panel->methods->GetVPanel(panel), width, height);
}

static FORCEINLINE void RefreshButtonPositions(Panel* panel)
{
    for (int index = 0; index < ChildCount(panel); ++index)
    {
        Panel* child = DynamicCast_14119FA5C(ChildAt(panel, index), 0, g_PanelType_1428825B0, g_ButtonType_142883450, 0);
        if (!child)
            continue;
        int x, y;
        PanelSurface* surface = g_PanelSurface_14D40B358;
        auto* methods = surface->methods;
        methods->GetPos(surface, child->methods->GetVPanel(child), &x, &y);
        surface = g_PanelSurface_14D40B358;
        methods = surface->methods;
        const int childY = y;
        const int childX = x;
        methods->SetPos(surface, child->methods->GetVPanel(child), childX, childY);
    }
}
}

// @decomp va=0x14093c0c0 symbol=FlyoutMenu_ApplySchemeSettings status=cleaned name=BaseModUI::FlyoutMenu::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlyoutMenu_ApplySchemeSettings(Panel* panel, const void* scheme)
{
    if (scheme)
    {
        for (int index = 0; index < ChildCount(panel); ++index)
        {
            Panel* background = ChildAt(panel, index);
            if (!background || Compare_140466D30(background->methods->GetName(background), "PnlBackground"))
                continue;

            int backgroundWidth, backgroundHeight, menuWidth, menuHeight;
            QuerySize(background, &backgroundWidth, &backgroundHeight);
            QuerySize(panel, &menuWidth, &menuHeight);
            const int height = backgroundHeight;
            const int width = backgroundWidth;
            if (width != menuWidth || height != menuHeight)
            {
                PanelSurface* surface = g_PanelSurface_14D40B358;
                auto* methods = surface->methods;
                methods->SetSize(surface, panel->methods->GetVPanel(panel), width, height);
                RefreshButtonPositions(panel);
            }
            background->methods->SetVisible(background, false);
            break;
        }
    }
    panel->methods->SetInputEnabled(panel, true);
}
