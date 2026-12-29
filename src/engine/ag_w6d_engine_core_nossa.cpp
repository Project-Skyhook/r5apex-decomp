// @decomp-flags /d2SSAOptimizer-
// Source Engine: Engine core community query helpers compiled without the SSA optimizer.
#include "tier0/platform.h"
#include <windows.h>

// =============================================================================
// 0x1402011d0 - CEngineClient::vfunc_450
// =============================================================================
struct CommItem201 { u8 active; u8 pad01[3]; s32 id; };
extern CRITICAL_SECTION g_CommLock201;    // 0x14c063640
extern s64 g_CommMaxA201;                 // 0x167105c08
extern s64 g_CommCountA201;               // 0x167105c18
extern CommItem201* g_CommItemsA201[];    // 0x167105c28
extern "C" void __fastcall Comm_Notify201(s32 kind, s32 id); // 0x14031d460

// @decomp va=0x1402011d0 symbol=CEngineClient_vfunc_450 status=cleaned name=CEngineClient::vfunc_450 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_450(void* /*self*/, s32 id)
{
    EnterCriticalSection(&g_CommLock201);
    for (s32 i = 0; i < (s32)g_CommCountA201; ++i)
    {
        CommItem201* item = g_CommItemsA201[i];
        if (item->active && item->id == id)
        {
            if (g_CommMaxA201 < (s64)id)
                g_CommMaxA201 = (s64)id;
            break;
        }
    }
    LeaveCriticalSection(&g_CommLock201);
    Comm_Notify201(1, id);
}
