#include "tier1/utl_tree_ops.h"

using namespace UtlTree;
using ClientTree = CUtlRBTree<u16, 64>;
using ClientNode = RBNode<u16, 64>;
extern "C" ClientNode* GetLinks_140911CB0(ClientTree*, u16);
extern "C" void ReleaseValue_140911480(void*);

// @decomp va=0x1409118b0 symbol=ClearClientTree_1409118B0 status=cleaned name=ClearClientTree subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearClientTree_1409118B0(ClientTree* tree)
{
    constexpr u16 invalid = static_cast<u16>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = static_cast<u16>(index) >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<u16>(index) < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && GetLinks_140911CB0(tree, index)->m_Left != index)
        {
            ClientNode* node = &tree->m_pElements[index];
            ReleaseValue_140911480(node->m_pad + 16);
            tree->m_pElements[index].m_Right = tree->m_FirstFree;
            tree->m_pElements[index].m_Left = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
