// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ConVar { u8 pad[0x6c]; s32 m_nValue; };
struct ChlcItemVtbl
{
    u8 m_pad00[0x70];
    void (*Run)(void* self);
};

struct ChlcItem
{
    ChlcItemVtbl* vtbl;
};

struct ChlcNodeVtbl
{
    u8 m_pad00[0x328];
    void (*Notify)(void* self);
};

struct ChlcNode
{
    ChlcNodeVtbl** object;
    u16 m_w08;
    u16 m_w0A;
};

struct ChlcSysVtbl
{
    u8 m_pad00[0x40];
    void (*SetFlag)(void* self, bool val);
};

struct ChlcSys
{
    ChlcSysVtbl* vtbl;
};

struct ChlcVec
{
    u8* m_pMem;
    u8 m_pad08[0x10];
    s32 m_nCount;
};

extern "C" ConVar* g_pChlcCv_1422D93D8;
extern "C" ChlcVec g_ChlcVec_16447F7B0;
extern "C" u8 g_bChlcState_14D415264;
extern "C" ChlcSys* g_pChlcSys_167F508D8;
extern "C" s32 g_nChlcItemCount_1422CAE38;
extern "C" ChlcItem** g_ppChlcItems_1422CAE20;
extern "C" ChlcSys g_ChlcSys2_141F29880;
extern "C" u16 g_nChlcHead_1422B3FF8;
extern "C" ChlcNode* g_pChlcNodes_1422B3FE0;
extern "C" void Chlc_Pre_14074CDD0();
extern "C" void ChlcVec_Push_1401E1080(ChlcVec* vec, s32 n);
}

static FORCEINLINE ChlcNodeVtbl** Next(u16& cur)
{
    if (cur == 0xffff)
        return nullptr;
    auto obj = g_pChlcNodes_1422B3FE0[cur].object;
    cur = g_pChlcNodes_1422B3FE0[cur].m_w0A;
    return obj;
}

// @decomp va=0x1405c0d90 symbol=CHLClient_vfunc76_1405C0D90 status=cleaned name=CHLClient::vfunc_76 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_vfunc76_1405C0D90()
{
    Chlc_Pre_14074CDD0();
    s32 val = g_pChlcCv_1422D93D8->m_nValue;
    s32 idx = g_ChlcVec_16447F7B0.m_nCount;
    ChlcVec_Push_1401E1080(&g_ChlcVec_16447F7B0, 1);
    const u8 saved = g_bChlcState_14D415264;
    g_ChlcVec_16447F7B0.m_pMem[idx] = saved;
    g_bChlcState_14D415264 = (val != 0);
    g_pChlcSys_167F508D8->vtbl->SetFlag(g_pChlcSys_167F508D8, false);
    for (s32 i = 0; i < g_nChlcItemCount_1422CAE38; ++i)
        g_ppChlcItems_1422CAE20[i]->vtbl->Run(g_ppChlcItems_1422CAE20[i]);
    s32 top = g_ChlcVec_16447F7B0.m_nCount - 1;
    g_bChlcState_14D415264 = g_ChlcVec_16447F7B0.m_pMem[top];
    g_ChlcVec_16447F7B0.m_nCount = top;
    g_ChlcSys2_141F29880.vtbl->SetFlag(&g_ChlcSys2_141F29880, true);
    u16 cur = g_nChlcHead_1422B3FF8;
    while (auto obj = Next(cur))
        (*obj)->Notify(obj);
}
