// Source Engine: Network server entity and map index helpers.
#include "tier0/platform.h"

// =============================================================================
// 0x140313e20 CVEngineServer::vfunc_8
// =============================================================================
extern void* g_pNetworkMapObj; // 0x1634f13d8

// @decomp va=0x140313e20 symbol=CVEngineServer_vfunc_8 status=cleaned name=CVEngineServer::vfunc_8 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CVEngineServer_vfunc_8(void* /*self*/)
{
    s32 idx;
    if (!g_pNetworkMapObj)
    {
        idx = -1;
    }
    else
    {
        typedef s32 (__fastcall* GetIdxFn)(void*);
        idx = (*(GetIdxFn**)g_pNetworkMapObj)[0x48 / 8](g_pNetworkMapObj);
        if (idx == 0xffff)
            idx = -1;
    }
    return idx != -1;
}

// =============================================================================
// 0x140314150 CVEngineServer::vfunc_20
// =============================================================================
extern s32 g_MaxEdictSeen;   // 0x1634423c4
extern void* g_pEdictSystem; // 0x14b37de78
extern u8 g_ServerObj[];     // 0x16073ae00

// @decomp va=0x140314150 symbol=CVEngineServer_vfunc_20 status=cleaned name=CVEngineServer::vfunc_20 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CVEngineServer_vfunc_20(void* /*self*/, s16 edictIdx)
{
    if ((u16)(edictIdx - 1) <= 0x80)
        return;
    if (g_MaxEdictSeen >= edictIdx)
        g_MaxEdictSeen = edictIdx;
    typedef void (__fastcall* OnFreeFn)(void*);
    (*(OnFreeFn**)g_pEdictSystem)[0x10 / 8](g_pEdictSystem);
    s64 i = (s64)edictIdx;
    *(u16*)(g_ServerObj + i * 2 + 0x2d07600) = 0;
    *(u16*)(g_ServerObj + i * 2 + 0x2d17600) += 1;
}
