// @decomp-flags /fp:precise
// Source Engine: Engine client model color check compiled with /fp:precise.
#include "tier0/platform.h"

extern s32 g_ModelStrCount_201b00; // 0x14173b2d8
extern u8* g_EngineEntMgr_201b60;  // 0x141740d58

// @decomp va=0x140201b60 symbol=CEngineClient_HasModelColor status=cleaned name=CEngineClient::vfunc_13 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_HasModelColor(void* self, s32 idx)
{
    (void)self;
    if (idx == -1)
        return false;
    u8* mgr = g_EngineEntMgr_201b60;
    if (!mgr)
        return false;
    s32 base = *(s32*)(mgr + 0x14c);
    if (!base || !g_ModelStrCount_201b00)
        return false;
    u8* entry = *(u8**)(mgr + 0x140) + (s64)(base + idx) * 0x70;
    float sum = *(float*)(entry + 0x10) + *(float*)(entry + 0x0c) + *(float*)(entry + 0x14);
    return 0.0f != sum;
}
