// Server-side hierarchy node selector helper.

#include "tier0/platform.h"

struct HierarchyNode
{
    u8 pad00[0x5b4];
    u32 m_Flags;            // +0x5b4
    u8 pad5b8[0x558];
    HierarchyNode* m_pPrev; // +0xb10
    HierarchyNode* m_pNext; // +0xb18
    HierarchyNode* m_pAlt;  // +0xb20
};

// Selects the alternate link (+0xB20) when flags & 0x8004 == 0x8004, otherwise next (+0xB18);
// falls back to node if ctx[0x66D0] is set or the target is missing/flagged with bit 0x1.
// @decomp va=0x140caddc0 symbol=HierarchyNode_SelectTarget status=cleaned name=HierarchyNode::SelectTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE HierarchyNode* HierarchyNode_SelectTarget(const u8* ctx, HierarchyNode* node)
{
    if (ctx[0x66d0])
        return node;
    HierarchyNode* first = (node->m_pAlt && (node->m_Flags & 0x8004) == 0x8004) ? node->m_pAlt : node->m_pNext;
    if (!first || (first->m_Flags & 1))
        return node;
    HierarchyNode* second = (node->m_pAlt && (node->m_Flags & 0x8004) == 0x8004) ? node->m_pAlt : node->m_pNext;
    if (!second)
        return nullptr;
    return (second->m_Flags & 1) ? nullptr : second;
}
