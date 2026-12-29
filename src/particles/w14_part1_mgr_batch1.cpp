// Particle system manager lookup and collection completion helpers.

#include "tier0/platform.h"

extern "C" bool sub_140b1c830(void* pDict, u16 nIdx);
extern "C" void* sub_140b1c8a0(void* pDict, u16 nIdx);

struct ParticleDictMgrW14
{
    void** m_pItems;         // +0x00
    u8 _pad08[0x3a];
    u16 m_nDictCount;        // +0x42
};

struct ParticleMgrListW14
{
    s32* m_pItems;           // +0x00
    u8 _pad08[0x10];
    s32 m_nSize;             // +0x18
    s32 _pad1c;
};

struct ParticleSysMgrW14
{
    u8 _pad00[0x100];
    ParticleDictMgrW14* m_pDict;      // +0x100
    u8 _pad108[0x150];
    ParticleMgrListW14 m_Precache[2]; // +0x258, +0x278
};

extern "C" ParticleSysMgrW14* g_pParticleSystemMgr_14d4e6d68;

// @decomp va=0x140b1afc0 symbol=CParticleSystemMgr_GetPrecachedDef_140b1afc0 status=matched name=sub_140b1afc0 subsys=particles
extern "C" DECOMP_NOINLINE void* CParticleSystemMgr_GetPrecachedDef_140b1afc0(void* pUnused, s32 nIndex)
{
    (void)pUnused;
    ParticleSysMgrW14* pMgr = g_pParticleSystemMgr_14d4e6d68;
    ParticleMgrListW14* pList = (nIndex < 0) ? &pMgr->m_Precache[1] : &pMgr->m_Precache[0];
    s32 nIdx = (nIndex < 0) ? ~nIndex : nIndex;
    if (nIdx >= pList->m_nSize)
        return nullptr;
    ParticleDictMgrW14* pDict = pMgr->m_pDict;
    s32 hIdx = pList->m_pItems[nIdx];
    if (!sub_140b1c830(pDict, static_cast<u16>(hIdx)))
        return nullptr;
    return sub_140b1c8a0(pDict, static_cast<u16>(hIdx));
}

struct ParticleCollFinishW14
{
    u8 _pad00[0x50];
    f32 m_flCurTime;                       // +0x50
    u8 _pad54[0x28];
    f32 m_flMaxTime;                       // +0x7c
    u8 _pad80[0x2d];
    u8 m_nFlags;                           // +0xad
    u8 _padAE[0x03];
    u8 m_bFinished;                        // +0xb1
    u8 _padB2[0xb6];
    ParticleCollFinishW14* m_pNextSibling; // +0x168
    u8 _pad170[0x30];
    ParticleCollFinishW14* m_pFirstChild;  // +0x1a0
};

// @decomp va=0x140b1c7a0 symbol=CParticleCollection_CheckFinished_140b1c7a0 status=matched name=sub_140b1c7a0 subsys=particles
extern "C" DECOMP_NOINLINE bool CParticleCollection_CheckFinished_140b1c7a0(ParticleCollFinishW14* pColl)
{
    if (pColl->m_bFinished && pColl->m_flCurTime >= pColl->m_flMaxTime)
    {
        if (pColl->m_nFlags & 2)
            return true;
        for (ParticleCollFinishW14* pChild = pColl->m_pFirstChild; pChild; pChild = pChild->m_pNextSibling)
        {
            if (!CParticleCollection_CheckFinished_140b1c7a0(pChild))
                return false;
        }
        pColl->m_nFlags |= 2;
        return true;
    }
    return false;
}
