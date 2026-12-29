// @decomp-flags /GA
// CUtlRBTree sentinel link accessor instantiations used by client containers.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

using namespace UtlTree;

namespace
{
// Each specialization has a black sentinel with no payload.
template<typename Index>
struct TreeSentinel
{
    Index left, right, parent, color;

    TreeSentinel()
    {
        _ReadWriteBarrier();
        left = Index(-1);
        right = Index(-1);
        parent = Index(-1);
        color = 1;
    }
};
}

extern "C" RBNode<u16, 24>* g_Nodes_142327DE8;

// @decomp va=0x1409015c0 symbol=TreeLinks_1409015C0 status=cleaned name=sub_1409015c0 subsys=client_entities
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_1409015C0(CUtlRBTree<u16, 24>* , u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &g_Nodes_142327DE8[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140911cb0 symbol=TreeLinks_140911CB0 status=cleaned name=sub_140911cb0 subsys=client_entities
extern "C" DECOMP_NOINLINE RBNode<u16, 64>* TreeLinks_140911CB0(CUtlRBTree<u16, 64>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 64>*>(&invalid);
}
