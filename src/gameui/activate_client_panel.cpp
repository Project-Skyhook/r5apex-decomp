#include "tier0/pointer_bits.h"

namespace
{
struct CGameUI;
struct Panel { byte reserved[0x98]; u32 flags; };
struct BasePanel { byte reserved[0x318]; s64 handle; };
struct VGuiRegistry
{
    struct Methods
    {
        void* reserved[19];
        void* (*Resolve)(VGuiRegistry*, s64);
    }* methods;
};
struct VGuiSurface
{
    struct Methods
    {
        void* reserved[78];
        Panel* (*Find)(VGuiSurface*, void*, const char*);
    }* methods;
};
extern "C" BasePanel* g_pPanel_14d4dcfe8;
extern "C" VGuiRegistry* g_PanelRegistry_14d40b3c0;
extern "C" VGuiSurface* g_PanelSurface_14d40b358;
extern "C" const char g_ClientModule_167f4faf0[];
extern "C" void PanelPost_14094ac10(Panel*);
}

// @decomp va=0x140924b40 symbol=ReinitializeLoadingProgress_140924B40 status=cleaned name=CGameUI::ReinitializeLoadingProgress subsys=client_entities
extern "C" DECOMP_NOINLINE void ReinitializeLoadingProgress_140924B40(CGameUI*)
{
    s64 id = g_pPanel_14d4dcfe8->handle;
    if (id == -1)
        return;
    auto* registry = g_PanelRegistry_14d40b3c0;
    auto* p = registry->methods->Resolve(registry, id);
    if (!p)
        return;
    auto* surface = g_PanelSurface_14d40b358;
    auto* panel = surface->methods->Find(surface, p, g_ClientModule_167f4faf0);
    if (!panel)
        return;
    panel->flags |= 0x103dcu;
    PointerOps::ThroughCarry(panel)->flags |= 0x400u;
    PanelPost_14094ac10(panel);
}
