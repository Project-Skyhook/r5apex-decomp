// Client UI: refreshes registered GameUI panel instances.
#include "tier0/platform.h"
namespace ClientPanelLookup
{
struct Panel { byte pad[0x428]; s64 child; };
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
        void* reserved[78];
        Panel* (*GetPanel)(Surface*, void*, const char*);
    }* methods;
};
struct Scheme
{
    struct Table
    {
        void* reserved[2];
        void (*Reload)(Scheme*);
    }* methods;
};
struct GameUI
{
    byte pad[0x308];
    s64 handles[5];
};
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" Scheme* g_Scheme_14D40B3A8;
extern "C" char g_Module_167F4FAF0[];
extern "C" int GetMode_14092B210(void*);
extern "C" void Prepare_140939A50(void*);
extern "C" void Refresh_140927B60(Panel*);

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

// @decomp va=0x140939b40 symbol=RefreshPanels_140939B40 status=cleaned name=RefreshPanels subsys=client_entities
extern "C" DECOMP_NOINLINE void RefreshPanels_140939B40(void* self)
{
    Prepare_140939A50(self);
    int index = GetMode_14092B210(g_pGameUI_14D4DCFE8);
    if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[index]))
        Refresh_140927B60(panel);
    if (g_pGameUI_14D4DCFE8)
        if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[4]))
            Refresh_140927B60(panel);
    g_Scheme_14D40B3A8->methods->Reload(g_Scheme_14D40B3A8);
}

}
