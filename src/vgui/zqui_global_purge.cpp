// VGui: purges nodes from the global VGui CUtlRBTree.
// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier1/utl_tree_free_values.h"

namespace
{
using namespace TreeValueCleanup;
using Index = u16;
using TreeType = UtlTree::CUtlRBTree<Index, 48>;
using Node = UtlTree::RBNode<Index, 48>;

static DECOMP_NOINLINE Node* TreeLinks_1404A10D0(TreeType*, Index);
template<TreeType& tree, void (*Clear)()>
static FORCEINLINE void FreeGlobalValues()
{
    constexpr Index invalid = Index(-1);
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&tree.m_Root);
    Index i = u16(rootAndCount);
    while (TreeLinks_1404A10D0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_1404A10D0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { Index index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(tree.m_pElements[i].m_pad));
        if (TreeLinks_1404A10D0(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_1404A10D0(nullptr, i)->m_Right;
            while (TreeLinks_1404A10D0(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_1404A10D0(nullptr, next.index)->m_Left;
        }
        else
        {
            Index parent = TreeLinks_1404A10D0(nullptr, i)->m_Parent;
            while (TreeLinks_1404A10D0(nullptr, TreeLinks_1404A10D0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_1404A10D0(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    Clear();
}

extern "C" TreeType g_Tree_141F0A500;
extern "C" void TreeClear_1404A0F90();

static DECOMP_NOINLINE Node* TreeLinks_1404A10D0(TreeType*, Index index)
{
    struct Invalid
    {
        Index left, right, parent, tag;
        Invalid() { _ReadWriteBarrier(); left = right = parent = 0xffff; tag = 1; }
    };
    static Invalid nil;
    if (index == 0xffff)
        return reinterpret_cast<Node*>(&nil);
    return &g_Tree_141F0A500.m_pElements[index];
}

}

// @decomp va=0x1404a0d80 symbol=PurgeTree_1404A0D80 status=cleaned name=PurgeTree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_1404A0D80()
{
    FreeGlobalValues<g_Tree_141F0A500, TreeClear_1404A0F90>();
}

