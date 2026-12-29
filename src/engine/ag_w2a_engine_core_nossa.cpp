// @decomp-flags /d2SSAOptimizer-
// Source Engine: Engine core tracked entry update.
#include "tier0/platform.h"
#include <windows.h>

struct TrackedEntry200
{
    u8 active;
    u8 pad01[3];
    s32 value;
};

extern CRITICAL_SECTION g_TrackedCS200;
extern s64 g_nTrackedCount200;
extern TrackedEntry200* g_TrackedEntries200[];
extern s64 g_nMaxTrackedVal200;

// @decomp va=0x140200fa0 symbol=CEngineClient_vfunc_441 status=cleaned name=CEngineClient::vfunc_441 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_441(void* /*self*/, s32 val)
{
    EnterCriticalSection(&g_TrackedCS200);
    s64 count = g_nTrackedCount200;
    for (s32 i = 0; i < (s32)count; ++i)
    {
        TrackedEntry200* e = g_TrackedEntries200[i];
        if (e->active && e->value == val)
        {
            if (g_nMaxTrackedVal200 < (s64)val)
                g_nMaxTrackedVal200 = (s64)val;
            break;
        }
    }
    LeaveCriticalSection(&g_TrackedCS200);
}
