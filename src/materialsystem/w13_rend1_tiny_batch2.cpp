#include "tier0/platform.h"

namespace RenderCtxAndQueue
{

struct GlobalStateA
{
    u8 pad0[0xd3c48];
    s16 m_hHandle;
    u8 pad1[6];
    u8 m_bFlag;
};

struct CqNode
{
    void (__fastcall* m_pFn)(u32 a, u32 b);
    u32 m_nA;
    u32 m_nB;
};

extern "C"
{
extern GlobalStateA* g_pGlobalStateA_14171AE80;
}

} // namespace RenderCtxAndQueue

using namespace RenderCtxAndQueue;

// Updates global state byte +0xD3C50 and invalidates cached handle +0xD3C48 when the value changes.
// @decomp va=0x1403d32f0 symbol=SetGlobalFlagD3C50_1403D32F0 status=cleaned name=CMatRenderContext::SetGlobalFlagD3C50 subsys=rendering
extern "C" DECOMP_NOINLINE void SetGlobalFlagD3C50_1403D32F0(void* self, u8 val)
{
    (void)self;
    GlobalStateA* p = g_pGlobalStateA_14171AE80;
    if (p->m_bFlag != val)
    {
        p->m_bFlag = val;
        p->m_hHandle = -1;
    }
}

// Aligns pCmd to 8 bytes, invokes a queued two-u32 callback node, and returns the pointer past the node.
// @decomp va=0x140407db0 symbol=CQ_ExecU32U32_140407DB0 status=cleaned name=CQ_Exec_U32_U32 subsys=rendering
extern "C" DECOMP_NOINLINE void* CQ_ExecU32U32_140407DB0(u8* pCmd)
{
    u32 pad = (-(s32)(u64)pCmd) & 7;
    CqNode* pNode = (CqNode*)(pCmd + pad);
    pNode->m_pFn(pNode->m_nA, pNode->m_nB);
    return pNode + 1;
}
