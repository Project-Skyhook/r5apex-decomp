// @decomp-flags /GA
// Source Engine filesystem: red-black tree link maintenance helpers for unsigned-keyed UtlRBTree.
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

// @decomp va=0x1403631e0 symbol=TreeLinks_1403631E0 status=cleaned name=UtlRBTree::Unlink_1403631E0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<u64, 48>* TreeLinks_1403631E0(CUtlRBTree<u64, 48>* tree, u64 elem)
{
    static TreeSentinel<u64> invalid;
    if (elem != u64(-1))
        return &tree->m_pElements[elem];
    return reinterpret_cast<RBNode<u64, 48>*>(&invalid);
}

// @decomp va=0x1403a6d90 symbol=TreeLinks_1403A6D90 status=cleaned name=UtlRBTree::Unlink_1403A6D90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<u32, 32>* TreeLinks_1403A6D90(CUtlRBTree<u32, 32>* tree, u32 elem)
{
    static TreeSentinel<u32> invalid;
    if (elem != u32(-1))
        return &tree->m_pElements[elem];
    return reinterpret_cast<RBNode<u32, 32>*>(&invalid);
}
