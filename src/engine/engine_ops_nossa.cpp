// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <windows.h>

// --- Merged from engine_ops_nossa.cpp ---
namespace ag_u0 {
// Source Engine: Engine core tracked entry update.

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
} // namespace ag_u0

// --- Merged from engine_ops_nossa_2.cpp ---
namespace ag_u1 {
// Engine dispatch table lookup helpers.
typedef unsigned char u8;
typedef int s32;
typedef long long s64;

struct Obj456 {
    u8 m_pad00[0x48];
    void* m_table[3][10]; // 0x48
    s32 m_types[3];       // 0x138
    s32 m_cur;            // 0x144
};

extern "C" {
    extern u8* g_pCtx_14d3f7d38; // 0x14d3f7d38
    extern void** g_arr_167edd8f0[]; // 0x167edd8f0

// @decomp va=0x1404563d0 size=95 status=cleaned symbol=sub_1404563d0
void* __fastcall sub_1404563d0(Obj456* self, u8 col, u8 row) {
    void* res;
    s64 cur = self->m_cur;
    switch (self->m_types[cur]) {
    case 6:
        res = g_arr_167edd8f0[row][col];
        break;
    case 7: {
        void** base = *reinterpret_cast<void***>(g_pCtx_14d3f7d38 + 0x60);
        if (row)
            base += 10;
        res = base[col];
        break;
    }
    default:
        res = self->m_table[cur][col];
        break;
    }
    return res;
}

} // extern "C"
} // namespace ag_u1

// --- Merged from engine_ops_nossa_3.cpp ---
namespace ag_u2 {
// Source Engine: Engine core community query helpers compiled without the SSA optimizer.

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
} // namespace ag_u2
