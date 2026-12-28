// AI/nav tiny flag-update helper.

#include "tier0/platform.h"

struct IntVec_AT
{
    s32* m_pData;  // +0x00
    u8 pad08[0x10];
    s32 m_nSize;   // +0x18
};

struct NodeA_AT { u8 pad00[4]; u8 m_bFlag; };
struct NodeB_AT { u8 pad00[8]; u8 m_bFlags; };

extern "C" NodeA_AT** g_pNodesA_f2acd0;
extern "C" NodeB_AT** g_pNodesB_f2acd0;

// @decomp va=0x140f2acd0 symbol=NavLists_SetFlag_f2acd0 status=matched subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NavLists_SetFlag_f2acd0(const IntVec_AT* listA, const IntVec_AT* listB, bool enable)
{
    for (s32 i = 0; i < listA->m_nSize; ++i)
        g_pNodesA_f2acd0[listA->m_pData[i]]->m_bFlag = enable;
    for (s32 i = 0; i < listB->m_nSize; ++i)
    {
        NodeB_AT* n = g_pNodesB_f2acd0[listB->m_pData[i]];
        if (enable)
            n->m_bFlags |= 4;
        else
            n->m_bFlags &= ~4;
    }
}
