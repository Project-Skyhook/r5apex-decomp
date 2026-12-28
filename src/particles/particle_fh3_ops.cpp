// @decomp-flags /EHsc /fp:precise
// Particle system RB-tree node & head-node allocators (FH3 unwind)

#include "tier0/platform.h"
#include <stddef.h>

struct ParticleRBNode
{
    ParticleRBNode* m_pLeft;
    ParticleRBNode* m_pParent;
    ParticleRBNode* m_pRight;
    u8 m_nColor;
    u8 m_bIsNil;
    u16 m_nPad1A;
    u32 m_nPad1C;
};

extern "C" {
void* Particle_AllocMem(size_t nBytes);
void Particle_FreeMem(void* pMem, size_t nBytes);
void Particle_CopyKey68(void* pDst, const void* pSrc);
void Particle_CopyKey78(void* pDst, const void* pSrc);
}

#define DEFINE_PARTICLE_RB_HEAD_ALLOC(SYM, SZ) \
extern "C" DECOMP_NOINLINE ParticleRBNode* SYM(ParticleRBNode* volatile pSelf) \
{ \
    ParticleRBNode* p = static_cast<ParticleRBNode*>(Particle_AllocMem(SZ)); \
    pSelf = p; \
    try \
    { \
        p->m_pLeft = p; \
        p->m_pParent = p; \
        p->m_pRight = p; \
    } \
    catch (...) \
    { \
        Particle_FreeMem(pSelf, SZ); \
        throw; \
    } \
    p->m_nColor = 1; \
    p->m_bIsNil = 1; \
    return p; \
}

#define DEFINE_PARTICLE_RB_NODE0_ALLOC(SYM, SZ) \
extern "C" DECOMP_NOINLINE ParticleRBNode* SYM(ParticleRBNode** pSelf) \
{ \
    ParticleRBNode* p = static_cast<ParticleRBNode*>(Particle_AllocMem(SZ)); \
    try \
    { \
        p->m_pLeft = *pSelf; \
        p->m_pParent = *pSelf; \
        p->m_pRight = *pSelf; \
    } \
    catch (...) \
    { \
        Particle_FreeMem(p, SZ); \
        throw; \
    } \
    return p; \
}

// @decomp va=0x140b2a2a0 symbol=Particle_RBHeadAlloc_30 status=cleaned name=Particle_RBHeadAlloc_30 subsys=particles
DEFINE_PARTICLE_RB_HEAD_ALLOC(Particle_RBHeadAlloc_30, 0x30)

// @decomp va=0x140b2a2e0 symbol=Particle_RBHeadAlloc_78 status=cleaned name=Particle_RBHeadAlloc_78 subsys=particles
DEFINE_PARTICLE_RB_HEAD_ALLOC(Particle_RBHeadAlloc_78, 0x78)

// @decomp va=0x140b2a380 symbol=Particle_RBHeadAlloc_60 status=cleaned name=Particle_RBHeadAlloc_60 subsys=particles
DEFINE_PARTICLE_RB_HEAD_ALLOC(Particle_RBHeadAlloc_60, 0x60)

// @decomp va=0x140b2a430 symbol=Particle_RBHeadAlloc_68 status=cleaned name=Particle_RBHeadAlloc_68 subsys=particles
DEFINE_PARTICLE_RB_HEAD_ALLOC(Particle_RBHeadAlloc_68, 0x68)

// @decomp va=0x140b2b710 symbol=Particle_RBNode0Alloc_30 status=cleaned name=Particle_RBNode0Alloc_30 subsys=particles
DEFINE_PARTICLE_RB_NODE0_ALLOC(Particle_RBNode0Alloc_30, 0x30)

// @decomp va=0x140b2b750 symbol=Particle_RBNode0Alloc_78 status=cleaned name=Particle_RBNode0Alloc_78 subsys=particles
DEFINE_PARTICLE_RB_NODE0_ALLOC(Particle_RBNode0Alloc_78, 0x78)

// @decomp va=0x140b2b790 symbol=Particle_RBNode0Alloc_60 status=cleaned name=Particle_RBNode0Alloc_60 subsys=particles
DEFINE_PARTICLE_RB_NODE0_ALLOC(Particle_RBNode0Alloc_60, 0x60)

// @decomp va=0x140b2b7d0 symbol=Particle_RBNode0Alloc_68 status=cleaned name=Particle_RBNode0Alloc_68 subsys=particles
DEFINE_PARTICLE_RB_NODE0_ALLOC(Particle_RBNode0Alloc_68, 0x68)

// @decomp va=0x140b2b610 symbol=Particle_RBBuyNode_68 status=cleaned name=Particle_RBBuyNode_68 subsys=particles
extern "C" DECOMP_NOINLINE ParticleRBNode* Particle_RBBuyNode_68(ParticleRBNode** pSelf, const void* pVal)
{
    ParticleRBNode* pNode = Particle_RBNode0Alloc_68(pSelf);
    pNode->m_nColor = 0;
    pNode->m_bIsNil = 0;
    try
    {
        Particle_CopyKey68(reinterpret_cast<u8*>(pNode) + 0x20, pVal);
    }
    catch (...)
    {
        Particle_FreeMem(pNode, 0x68);
        throw;
    }
    return pNode;
}

// @decomp va=0x140b2b660 symbol=Particle_RBBuyNode_78 status=cleaned name=Particle_RBBuyNode_78 subsys=particles
extern "C" DECOMP_NOINLINE ParticleRBNode* Particle_RBBuyNode_78(ParticleRBNode** pSelf, const void* pVal)
{
    ParticleRBNode* pNode = Particle_RBNode0Alloc_78(pSelf);
    pNode->m_nColor = 0;
    pNode->m_bIsNil = 0;
    try
    {
        Particle_CopyKey78(reinterpret_cast<u8*>(pNode) + 0x20, pVal);
    }
    catch (...)
    {
        Particle_FreeMem(pNode, 0x78);
        throw;
    }
    return pNode;
}
