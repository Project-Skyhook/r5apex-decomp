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

// @decomp va=0x1409c51e0 symbol=TreeLinks_1409C51E0 status=matched name=sub_1409c51e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE RBNode<u16, 200>* TreeLinks_1409C51E0(CUtlRBTree<u16, 200>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 200>*>(&invalid);
}

// @decomp va=0x1409c54b0 symbol=TreeLinks_1409C54B0 status=matched name=sub_1409c54b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE RBNode<u16, 112>* TreeLinks_1409C54B0(CUtlRBTree<u16, 112>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 112>*>(&invalid);
}

// @decomp va=0x140a25410 symbol=TreeLinks_140A25410 status=matched name=sub_140a25410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE RBNode<u16, 48>* TreeLinks_140A25410(CUtlRBTree<u16, 48>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 48>*>(&invalid);
}

// @decomp va=0x140a6d860 symbol=TreeLinks_140A6D860 status=matched name=sub_140a6d860 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE RBNode<int, 32>* TreeLinks_140A6D860(CUtlRBTree<int, 32>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 32>*>(&invalid);
}
