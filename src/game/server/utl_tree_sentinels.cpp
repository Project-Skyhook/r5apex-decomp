// @decomp-flags /GA
// CUtlRBTree sentinel link accessor instantiations used by server containers.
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

extern "C" RBNode<u16, 48>* g_Nodes_14238F198;

// @decomp va=0x140c8e730 symbol=TreeLinks_140C8E730 status=cleaned name=TreeLinks_140C8E730 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 48>* TreeLinks_140C8E730(CUtlRBTree<u16, 48>* , u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &g_Nodes_14238F198[index];
    return reinterpret_cast<RBNode<u16, 48>*>(&invalid);
}

// @decomp va=0x140c8e7d0 symbol=TreeLinks_140C8E7D0 status=cleaned name=TreeLinks_140C8E7D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140C8E7D0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140c8ec40 symbol=TreeLinks_140C8EC40 status=cleaned name=TreeLinks_140C8EC40 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140C8EC40(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140c8efa0 symbol=TreeLinks_140C8EFA0 status=cleaned name=TreeLinks_140C8EFA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140C8EFA0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140c8f4e0 symbol=TreeLinks_140C8F4E0 status=cleaned name=TreeLinks_140C8F4E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 40>* TreeLinks_140C8F4E0(CUtlRBTree<u16, 40>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 40>*>(&invalid);
}

extern "C" RBNode<u16, 24>* g_Nodes_142391238;

// @decomp va=0x140c915a0 symbol=TreeLinks_140C915A0 status=cleaned name=TreeLinks_140C915A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140C915A0(CUtlRBTree<u16, 24>* , u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &g_Nodes_142391238[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140d280e0 symbol=TreeLinks_140D280E0 status=cleaned name=TreeLinks_140D280E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 16>* TreeLinks_140D280E0(CUtlRBTree<u16, 16>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 16>*>(&invalid);
}

extern "C" RBNode<u16, 32>* g_Nodes_1423A3748;

// @decomp va=0x140d28390 symbol=TreeLinks_140D28390 status=cleaned name=TreeLinks_140D28390 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 32>* TreeLinks_140D28390(CUtlRBTree<u16, 32>* , u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &g_Nodes_1423A3748[index];
    return reinterpret_cast<RBNode<u16, 32>*>(&invalid);
}

// @decomp va=0x140d289a0 symbol=TreeLinks_140D289A0 status=cleaned name=TreeLinks_140D289A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 40>* TreeLinks_140D289A0(CUtlRBTree<u16, 40>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 40>*>(&invalid);
}

// @decomp va=0x140e7dd00 symbol=TreeLinks_140E7DD00 status=cleaned name=TreeLinks_140E7DD00 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140E7DD00(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140e7e3d0 symbol=TreeLinks_140E7E3D0 status=cleaned name=TreeLinks_140E7E3D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 12>* TreeLinks_140E7E3D0(CUtlRBTree<u16, 12>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 12>*>(&invalid);
}

// @decomp va=0x140e7e7f0 symbol=TreeLinks_140E7E7F0 status=cleaned name=TreeLinks_140E7E7F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140E7E7F0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140e7fe60 symbol=TreeLinks_140E7FE60 status=cleaned name=TreeLinks_140E7FE60 subsys=server_and_world
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_140E7FE60(CUtlRBTree<u16, 24>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}
