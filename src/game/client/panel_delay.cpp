#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include "tier1/convar_ref.h"

namespace
{
struct Panel
{
    byte pad[0x7B8];
    float startTime;
};

struct PanelRegistry
{
    struct Methods
    {
        void* reserved[19];
        void* (*ResolveHandle)(PanelRegistry*, s64);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* reserved[78];
        Panel* (*FindPanel)(Surface*, void*, const char*);
    }* methods;
};

struct BasePanel
{
    byte pad[0x318];
    s64 confirmation;
    byte pad320[0x59];
    bool active;
};

extern "C" double Plat_FloatTime();
extern "C" ConsoleVariable::ConVar* g_PanelDelay_142332E68;
extern "C" PanelRegistry* g_PanelRegistry_14D40B3C0;
extern "C" Surface* g_Surface_14D40B358;
extern "C" BasePanel* g_BasePanel_14D4DCFE8;
extern "C" const char g_ClientModule_167F4FAF0[];
}

static FORCEINLINE bool CheckPanel(BasePanel* base)
{
    s64 handle = base->confirmation;
    Panel* panel = nullptr;
    if (handle != -1)
    {
        void* resolved = g_PanelRegistry_14D40B3C0->methods->ResolveHandle(g_PanelRegistry_14D40B3C0, handle);
        resolved = PointerOps::ThroughCarry(resolved);
        if (!resolved)
            return false;
        panel = g_Surface_14D40B358->methods->FindPanel(g_Surface_14D40B358, resolved, g_ClientModule_167F4FAF0);
    }
    if (!panel)
        return false;
    float delay = g_PanelDelay_142332E68->number;
    return Plat_FloatTime() - panel->startTime < delay;
}

// @decomp va=0x140924f30 symbol=GameUI_IsWithinPanelDelay status=cleaned name=CGameUI::IsWithinPanelDelay subsys=client_entities
extern "C" DECOMP_NOINLINE bool GameUI_IsWithinPanelDelay()
{
    if (!g_BasePanel_14D4DCFE8)
        return false;
    if (!g_BasePanel_14D4DCFE8->active)
    {
        _ReadBarrier();
        return false;
    }

    return CheckPanel(g_BasePanel_14D4DCFE8);
}
