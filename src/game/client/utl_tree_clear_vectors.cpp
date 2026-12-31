// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "tier1/utl_tree_ops.h"
#include "tier1/utlvector.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 56>;
using Node = UtlTree::RBNode<int, 56>;

static FORCEINLINE Node& NodeAt(Node* nodes, s64 offset)
{
    return *reinterpret_cast<Node*>(reinterpret_cast<byte*>(nodes) + offset);
}

static FORCEINLINE CUtlVector<int>& Values(Node& node)
{
    return *reinterpret_cast<CUtlVector<int>*>(&node.m_pad[8]);
}

extern "C" Node* TreeLinks_1406BA860(Tree*, int);
}

// @decomp va=0x1406ba700 symbol=TreeClear_1406BA700 status=cleaned name=TreeClear_1406BA700 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeClear_1406BA700(Tree* tree)
{
    if (tree->m_LastAlloc == -1)
        return;

    int index = 0;
    index = u32(index) >= u32(tree->m_nNumAllocated) ? -1 : index;
    while (index != -1)
    {
        if (u32(index) < u32(tree->m_nNumAllocated) && index <= tree->m_LastAlloc
            && TreeLinks_1406BA860(tree, index)->m_Left != IndexOps::ThroughCarry(index))
        {
            _ReadBarrier();
            auto* nodes = PointerOps::ThroughCarry(tree->m_pElements);
            const s64 offset = sizeof(Node) * static_cast<s64>(index);
            Values(NodeAt(nodes, offset)).Purge();
            Values(NodeAt(PointerOps::ThroughCarry(nodes), offset)).m_Memory.Purge();
            NodeAt(tree->m_pElements, offset).m_Right = tree->m_FirstFree;
            NodeAt(tree->m_pElements, offset).m_Left = index;
            tree->m_FirstFree = index;
        }
        if (index == tree->m_LastAlloc)
            break;
        const int next = IndexOps::ThroughSimd(index + 1);
        index = u32(next) < u32(tree->m_nNumAllocated) ? next : -1;
    }
    tree->m_Root = -1;
    tree->m_NumElements = 0;
}