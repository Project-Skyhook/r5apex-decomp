// Client UI: clears all HUD entry slots and resets global HUD state.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct HudEntries
{
    byte active[80];
    byte records[0x2d0];
    float value;
    float state[3];

    FORCEINLINE void Reset();
};

struct HudState
{
    byte reserved[0x224];
    int handle;
};

extern "C" HudEntries g_Entries_1655B7EC0[3];
extern "C" HudState g_State_1423356E0;
extern "C" void ReleaseHandle_14099E310(HudState*);

FORCEINLINE void HudEntries::Reset()
{
    memset(active, 0, sizeof(active));
    state[0] = 0.0f;
    state[1] = 0.0f;
    state[2] = 0.0f;
    value = 0.0f;
}
}

// @decomp va=0x14099e3b0 symbol=ResetHudEntries_14099E3B0 status=cleaned name=ResetHudEntries subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ResetHudEntries_14099E3B0()
{
    g_Entries_1655B7EC0[0].Reset();
    g_Entries_1655B7EC0[1].Reset();
    g_Entries_1655B7EC0[2].Reset();
    ReleaseHandle_14099E310(&g_State_1423356E0);
    g_State_1423356E0.handle = -1;
}
