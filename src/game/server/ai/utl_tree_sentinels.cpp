// Server AI balanced tree sentinel link initialization.
// @decomp-flags /GA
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

// @decomp va=0x140f3f8a0 symbol=TreeLinks_140F3F8A0 status=cleaned name=TreeLinks subsys=ai_and_nav
extern "C" DECOMP_NOINLINE RBNode<u8, 24>* TreeLinks_140F3F8A0(CUtlRBTree<u8, 24>* tree, u8 index)
{
    static TreeSentinel<u8> invalid;
    if (index != u8(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u8, 24>*>(&invalid);
}
