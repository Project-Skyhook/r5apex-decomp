// @decomp-flags /GA
// Source Engine filesystem: red-black tree sentinel and link maintenance helpers.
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

// @decomp va=0x140363290 symbol=TreeLinks_140363290 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<int, 32>* TreeLinks_140363290(CUtlRBTree<int, 32>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 32>*>(&invalid);
}

// @decomp va=0x140363320 symbol=TreeLinks_140363320 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<int, 32>* TreeLinks_140363320(CUtlRBTree<int, 32>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 32>*>(&invalid);
}

// @decomp va=0x140392c90 symbol=TreeLinks_140392C90 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<int, 64>* TreeLinks_140392C90(CUtlRBTree<int, 64>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 64>*>(&invalid);
}

// @decomp va=0x140397bc0 symbol=TreeLinks_140397BC0 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140397BC0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x1403a6f60 symbol=TreeLinks_1403A6F60 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<int, 32>* TreeLinks_1403A6F60(CUtlRBTree<int, 32>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 32>*>(&invalid);
}

// @decomp va=0x1403b2d20 symbol=TreeLinks_1403B2D20 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_1403B2D20(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x1403b3190 symbol=TreeLinks_1403B3190 status=cleaned name=TreeLinks subsys=files_and_rpak
extern "C" DECOMP_NOINLINE RBNode<int, 20>* TreeLinks_1403B3190(CUtlRBTree<int, 20>* tree, int index)
{
    static TreeSentinel<int> invalid;
    if (index != int(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<int, 20>*>(&invalid);
}
