// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct FlagTreeNode
{
    u8 m_pad00[0xE4];
    u32 m_fFlags;                // +0xE4
    u8 m_padE8[0x80];
    FlagTreeNode* m_pNext;       // +0x168
    u8 m_pad170[0x30];
    FlagTreeNode* m_pFirstChild; // +0x1A0
    u8 m_pad1A8[0x738];
    u8 m_bFlag8E0;               // +0x8E0
};

struct FlagTreeEntry
{
    u8 m_pad00[0x20];
    FlagTreeNode* m_pNode; // +0x20
};

struct FlagTreeList
{
    u8 m_pad00[0x10];
    FlagTreeEntry* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

static DECOMP_NOINLINE void FlagTree_SetBits_140736880(FlagTreeNode* node, u32 bits)
{
    node->m_fFlags |= bits;
    for (FlagTreeNode* child = node->m_pFirstChild; child; child = child->m_pNext)
        FlagTree_SetBits_140736880(child, bits);
}
}

// @decomp va=0x140904850 symbol=SetActiveTreeFlags_140904850 status=cleaned name=SetActiveTreeFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void SetActiveTreeFlags_140904850(FlagTreeList* list)
{
    for (int i = list->m_nCount - 1; i >= 0; --i)
    {
        FlagTreeNode* node = list->m_pEntries[i].m_pNode;
        if (node->m_bFlag8E0)
        {
            node->m_fFlags |= 2u;
            for (auto* child = node->m_pFirstChild; child; child = child->m_pNext)
                FlagTree_SetBits_140736880(child, 2);
        }
    }
}
