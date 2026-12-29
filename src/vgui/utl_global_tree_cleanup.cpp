// Global VGUI RB-tree value cleanup helpers
#include "tier1/utl_tree_free_values.h"

namespace
{
using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

template<TreeType& tree, Node* (*Links)(TreeType*, Index), void (*Clear)()>
static FORCEINLINE void FreeGlobalValues()
{
    constexpr Index invalid = Index(-1);
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&tree.m_Root);
    Index i = int(rootAndCount);
    while (Links(&tree, i)->m_Left != invalid)
        i = Links(&tree, i)->m_Left;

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
        Index right = Links(&tree, i)->m_Right;
        Node* current = Links(&tree, i);
        if (right != invalid)
        {
            next.index = current->m_Right;
            while (Links(&tree, next.index)->m_Left != invalid)
                next.index = Links(&tree, next.index)->m_Left;
        }
        else
        {
            Index parent = current->m_Parent;
            while (Links(&tree, Links(&tree, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = Links(&tree, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    Clear();
}
}

extern "C" TreeType g_Tree_142865800;
extern "C" Node* TreeLinks_1404D5370(TreeType*, Index);
extern "C" void TreeClear_1404D4D20();

// @decomp va=0x1404d49c0 symbol=FreeGlobalValues_4D49C0 status=cleaned name=FreeGlobalValues_4D49C0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FreeGlobalValues_4D49C0()
{
    FreeGlobalValues<g_Tree_142865800, TreeLinks_1404D5370, TreeClear_1404D4D20>();
}

extern "C" TreeType g_Tree_1428657C0;
extern "C" Node* TreeLinks_1404D52E0(TreeType*, Index);
extern "C" void TreeClear_1404D5220();

// @decomp va=0x1404d4ef0 symbol=FreeGlobalValues_4D4EF0 status=cleaned name=FreeGlobalValues_4D4EF0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FreeGlobalValues_4D4EF0()
{
    FreeGlobalValues<g_Tree_1428657C0, TreeLinks_1404D52E0, TreeClear_1404D5220>();
}
