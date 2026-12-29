// @decomp-flags /GA
// Source Engine codecs/miles: red-black tree link/sentinel maintenance helper.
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

// @decomp va=0x14105b150 symbol=TreeLinks_14105B150 status=cleaned name=UtlRBTree::Unlink_14105B150 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_14105B150(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}
