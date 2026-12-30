// @decomp-ltcg
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

namespace
{
struct Timer { char name[0x324]; float end, duration; u32 reserved; };
struct Globals { u8 pad[0x28]; float time; };
extern "C" Timer g_Timers_1655B7EC0[3];
extern "C" Globals* g_Globals_14171F448;
}

// @decomp va=0x14099e070 symbol=ResetHudTimer_14099E070 status=cleaned name=ResetHudTimer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ResetHudTimer_14099E070(const char* name)
{
    for (int i = 0; i < 3; ++i)
    {
        auto& timer = g_Timers_1655B7EC0[i];
        if (Compare_140466D30(name, timer.name) == 0)
        {
            g_Timers_1655B7EC0[i].end = g_Timers_1655B7EC0[i].duration + g_Globals_14171F448->time;
            return;
        }
    }
}
