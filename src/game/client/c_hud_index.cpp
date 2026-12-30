#include "tier0/platform.h"

namespace
{
struct GF_BitObj { u8 pad[0x10]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 rest : 4; };
struct Engine { void** vtbl; };
extern "C" GF_BitObj g_HudFlags_1423321E0;
extern "C" Engine* g_Engine_14D415040;
extern "C" int g_HudIndex_14D4DCF8C;
extern "C" int g_HudCount_1647B5698;
extern "C" void* g_Hud_14D4DCFE8;
extern "C" void TouchHud_140923E70(void*);
extern "C" void ApplyHud_14092B7D0(void*);
extern "C" bool IsHudReady_14092B170(void*);
extern "C" void RefreshHud_140786E60();
}

// @decomp va=0x14094d170 symbol=RefreshHudIndex_14094D170 status=cleaned name=RefreshHudIndex subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void RefreshHudIndex_14094D170()
{
    using FnInt = int (*)(void*);
    if (IsHudReady_14092B170(g_Hud_14D4DCFE8))
        return;
    RefreshHud_140786E60();
    if (g_HudCount_1647B5698 <= 0 && !IsHudReady_14092B170(g_Hud_14D4DCFE8))
        return;
    TouchHud_140923E70(&g_HudFlags_1423321E0);
    u8 wasSet = g_HudFlags_1423321E0.b1;
    g_HudFlags_1423321E0.b1 = 1;
    if (!wasSet)
    {
        int cur = (*(FnInt*)(g_Engine_14D415040->vtbl + 0x8b8 / 8))(g_Engine_14D415040);
        if (g_HudIndex_14D4DCF8C != cur)
            g_HudIndex_14D4DCF8C = cur;
    }
    g_HudFlags_1423321E0.b3 = 0;
    ApplyHud_14092B7D0(g_Hud_14D4DCFE8);
}
