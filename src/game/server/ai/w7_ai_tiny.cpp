// AI/nav flag-update helper for indexed node lists.

#include "tier0/platform.h"

struct NavIndexVec
{
    s32* m_pData;  // +0x00
    u8 pad08[0x10];
    s32 m_nSize;   // +0x18
};

struct NavNodeFlagByte { u8 pad00[4]; u8 m_bFlag; };
struct NavNodeFlagBits { u8 pad00[8]; u8 m_bFlags; };

extern "C" NavNodeFlagByte** g_pNavNodesA;
extern "C" NavNodeFlagBits** g_pNavNodesB;

// Sets the boolean flag at +0x4 on each node indexed by listA, and sets/clears
// bit 0x4 of the flags byte at +0x8 on each node indexed by listB.
// @decomp va=0x140f2acd0 symbol=NavLists_SetFlag status=cleaned name=NavLists_SetFlag subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NavLists_SetFlag(const NavIndexVec* listA, const NavIndexVec* listB, bool enable)
{
    for (s32 i = 0; i < listA->m_nSize; ++i)
        g_pNavNodesA[listA->m_pData[i]]->m_bFlag = enable;
    for (s32 i = 0; i < listB->m_nSize; ++i)
    {
        NavNodeFlagBits* n = g_pNavNodesB[listB->m_pData[i]];
        if (enable)
            n->m_bFlags |= 4;
        else
            n->m_bFlags &= ~4;
    }
}
