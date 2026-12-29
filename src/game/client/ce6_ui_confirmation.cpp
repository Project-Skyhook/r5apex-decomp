#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CGameUI::IsGenericConfirmationScreenShowing.
// ---------------------------------------------------------------------------

namespace
{
struct Panel;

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
    byte pad[0x310];
    s64 confirmation;
};

extern "C" PanelRegistry* g_PanelRegistry;
extern "C" Surface* g_Surface;
extern "C" BasePanel* g_BasePanel;
extern "C" const char g_ClientModule[];
}

// @decomp va=0x140925020 symbol=GameUI_IsGenericConfirmationScreenShowing status=cleaned name=CGameUI::IsGenericConfirmationScreenShowing subsys=client_entities
extern "C" DECOMP_NOINLINE bool GameUI_IsGenericConfirmationScreenShowing()
{
    if (g_BasePanel)
    {
        s64 handle = g_BasePanel->confirmation;
        if (handle != -1)
        {
            void* resolved = g_PanelRegistry->methods->ResolveHandle(g_PanelRegistry, handle);
            if (resolved)
            {
                Panel* panel = g_Surface->methods->FindPanel(g_Surface, resolved, g_ClientModule);
                if (panel)
                {
                    _ReadWriteBarrier();
                    return true;
                }
            }
        }
    }
    return false;
}
