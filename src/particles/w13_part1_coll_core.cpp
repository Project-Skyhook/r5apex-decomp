// CParticleCollection unlink from parent CParticleSystemDefinition.

#include "tier0/platform.h"

struct IParticleOpW13
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual s64 GetPerParticleBytes() = 0;                          // +0x10
    virtual s64 GetPerBlockBytes() = 0;                             // +0x18
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void OnDestroyCollection(void* pColl, void* pCtx) = 0;  // +0x30
};

struct CollOpVecW13
{
    IParticleOpW13** m_pMemory; // +0x00
    s64 m_nCap;                 // +0x08
    s64 m_nGrow;                // +0x10
    s32 m_Size;                 // +0x18
    s32 _pad1c;                 // +0x1c
};

struct CollOffVecW13
{
    s64* m_pMemory;             // +0x00
    s64 m_nCap;                 // +0x08
    s64 m_nGrow;                // +0x10
    s32 m_Size;                 // +0x18
    s32 _pad1c;                 // +0x1c
};

struct CParticleDefW13C
{
    u8 _pad00[0x60];
    struct CParticleCollW13C* m_pFirstColl; // +0x60
    u8 _pad68[0x34];
    s32 m_nNumColls;                        // +0x9c
    u8 _padA0[0x168];
    CollOpVecW13 m_OpLists[6];              // +0x208..+0x2c8
    u8 _pad2C8[0x40];
    CollOffVecW13 m_CtxOffsets[6];          // +0x308..+0x3c8
};

struct CParticleCollW13C
{
    u8 _pad00[0x98];
    CParticleDefW13C* m_pDef;               // +0x098
    u8 _padA0[0xc0];
    u8* m_pOpContextData;                   // +0x160
    u8 _pad168[0x5d0];
    CParticleCollW13C* m_pDefNext;          // +0x738
    CParticleCollW13C* m_pDefPrev;          // +0x740
    u8 _pad748[0x08];
}; // 0x750

static_assert(__builtin_offsetof(CParticleCollW13C, m_pDef) == 0x98, "m_pDef");
static_assert(__builtin_offsetof(CParticleCollW13C, m_pOpContextData) == 0x160, "m_pOpContextData");
static_assert(__builtin_offsetof(CParticleCollW13C, m_pDefNext) == 0x738, "m_pDefNext");
static_assert(__builtin_offsetof(CParticleCollW13C, m_pDefPrev) == 0x740, "m_pDefPrev");
static_assert(sizeof(CParticleCollW13C) == 0x750, "size");

// @decomp va=0x140b13d20 symbol=CParticleColl_UnlinkFromDef_140b13d20 status=matched name=sub_140b13d20 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleColl_UnlinkFromDef_140b13d20(CParticleCollW13C* pColl)
{
    CParticleDefW13C* pDef = pColl->m_pDef;
    if (!pDef)
        return;

    CollOpVecW13* lists[6] = {
        &pDef->m_OpLists[0],
        &pDef->m_OpLists[1],
        &pDef->m_OpLists[2],
        &pDef->m_OpLists[3],
        &pDef->m_OpLists[4],
        &pDef->m_OpLists[5],
    };

    for (s32 i = 0; i < 6; ++i)
    {
        CollOpVecW13* pVec = lists[i];
        s64 nCount = pVec->m_Size;
        for (s64 j = 0; j < nCount; ++j)
        {
            IParticleOpW13* pOp = pVec->m_pMemory[j];
            pOp->OnDestroyCollection(pColl, pColl->m_pOpContextData + pDef->m_CtxOffsets[i].m_pMemory[j]);
        }
    }

    pColl->m_pDef->m_nNumColls--;
    CParticleDefW13C* pD = pColl->m_pDef;
    CParticleCollW13C* pNext = pColl->m_pDefNext;
    if (pD->m_pFirstColl == pColl)
        pD->m_pFirstColl = pNext;
    else
        pColl->m_pDefPrev->m_pDefNext = pNext;
    if (pColl->m_pDefNext)
        pColl->m_pDefNext->m_pDefPrev = pColl->m_pDefPrev;
    pColl->m_pDefPrev = nullptr;
    pColl->m_pDefNext = nullptr;
}
