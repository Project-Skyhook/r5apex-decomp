// Wave 9 - Side A particles: control point clamping and pool unlink helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

struct CParticleSystemL1
{
    u8 m_pad00[0x1A0];
    void* m_pRenderer; // +0x1A0
};

struct COP_DistCPsToCPL1
{
    u8 m_pad00[0x78];
    s32 m_nOutCP;        // +0x78
    s32 m_nOutField;     // +0x7C
    u8 m_pad80[0x08];
    s32 m_nStartCP;      // +0x88
    s32 m_nEndCP;        // +0x8C
    u8 m_pad90;
    char m_szName[0x8B]; // +0x91
    s32 m_nNameId;       // +0x11C
};

struct COP_CPOffsetPctL1
{
    u8 m_pad00[0x7C];
    s32 m_nCP0;
    s32 m_nCP1;
    s32 m_nCP2;
    s32 m_nCP3;
    s32 m_nCP4;
};

struct CPoolNode16L1
{
    u8 m_pad00[0x08];
    u16 m_nPrev;
    u16 m_nNext;
    u8 m_pad0C[0x04];
};

extern "C" {
extern CParticleSystemL1* g_pParticleSysL1;
extern CPoolNode16L1* g_pPoolNodesL1;
extern u16 g_nPoolCapL1;
extern u16 g_nPoolHeadL1;
extern u16 g_nPoolTailL1;
extern u16 g_nPoolCountL1;
extern u16 g_nPoolMaxL1;
}

static __forceinline s32 ClampIntL1(s32 v, s32 lo, s32 hi)
{
    if (v <= hi)
    {
        if (v < lo)
        {
            _ReadWriteBarrier();
            return lo;
        }
        return v;
    }
    return hi;
}

// @decomp va=0x140ad93e0 symbol=COP_DistanceBetweenCPsToCP_InitW9 status=cleaned name=C_OP_DistanceBetweenCPsToCP::vfunc_1 subsys=particles
extern "C" void COP_DistanceBetweenCPsToCP_InitW9(COP_DistCPsToCPL1* pOp)
{
    void* pRenderer = g_pParticleSysL1->m_pRenderer;
    void** vtbl = *(void***)pRenderer;
    pOp->m_nNameId = ((s32 (*)(void*, const char*))vtbl[0xA0 / 8])(pRenderer, pOp->m_szName);
    pOp->m_nStartCP = ClampIntL1(pOp->m_nStartCP, 0, 63);
    pOp->m_nEndCP = ClampIntL1(pOp->m_nEndCP, 0, 63);
    pOp->m_nOutCP = ClampIntL1(pOp->m_nOutCP, 0, 63);
    pOp->m_nOutField = ClampIntL1(pOp->m_nOutField, 0, 2);
}

// @decomp va=0x140adb230 symbol=COP_CPOffsetToPercentageBetweenCPs_InitW9 status=cleaned name=C_OP_CPOffsetToPercentageBetweenCPs::vfunc_1 subsys=particles
extern "C" void COP_CPOffsetToPercentageBetweenCPs_InitW9(COP_CPOffsetPctL1* pOp)
{
    pOp->m_nCP0 = ClampIntL1(pOp->m_nCP0, 0, 63);
    pOp->m_nCP1 = ClampIntL1(pOp->m_nCP1, 0, 63);
    pOp->m_nCP2 = ClampIntL1(pOp->m_nCP2, 0, 63);
    pOp->m_nCP3 = ClampIntL1(pOp->m_nCP3, 0, 63);
    pOp->m_nCP4 = ClampIntL1(pOp->m_nCP4, 0, 63);
}

// @decomp va=0x140bcb2e0 symbol=PoolNode16_UnlinkW9 status=cleaned name=PoolNode16_Unlink subsys=particles
extern "C" void PoolNode16_UnlinkW9(void* /*pUnused*/, u16 nIdx)
{
    if (nIdx >= g_nPoolCapL1 || nIdx > g_nPoolMaxL1)
        return;

    CPoolNode16L1* pBase = g_pPoolNodesL1;
    u16 nPrev = pBase[nIdx].m_nPrev;
    CPoolNode16L1* pNode = &pBase[nIdx];
    if (nPrev == nIdx)
        return;

    u16 nNext = pNode->m_nNext;
    if (nPrev != 0xFFFFu)
    {
        pBase[nPrev].m_nNext = nNext;
        pBase = g_pPoolNodesL1;
    }
    else
    {
        g_nPoolHeadL1 = nNext;
    }

    u16 nNext2 = pNode->m_nNext;
    u16 nPrev2 = pNode->m_nPrev;
    if (nNext2 != 0xFFFFu)
        pBase[nNext2].m_nPrev = nPrev2;
    else
        g_nPoolTailL1 = nPrev2;

    pNode->m_nNext = nIdx;
    pNode->m_nPrev = nIdx;
    --g_nPoolCountL1;
}
