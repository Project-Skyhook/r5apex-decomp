// @decomp-flags /GA
// Source Engine: Function-local black sentinel node accessors for CUtlRBTree invalid indices.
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

// @decomp va=0x1401eec70 symbol=TreeLinks_1401EEC70 status=cleaned name=TreeLinks_1401EEC70 subsys=engine_core
extern "C" DECOMP_NOINLINE RBNode<s16, 24>* TreeLinks_1401EEC70(CUtlRBTree<s16, 24>* tree, s16 index)
{
    static TreeSentinel<s16> invalid;
    if (index != s16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<s16, 24>*>(&invalid);
}

// @decomp va=0x140226540 symbol=TreeLinks_140226540 status=cleaned name=TreeLinks_140226540 subsys=engine_core
extern "C" DECOMP_NOINLINE RBNode<int, 32>* TreeLinks_140226540(CUtlRBTree<int, 32>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 32>*>(&invalid);
}
