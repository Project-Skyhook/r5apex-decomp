// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_free_values.h"
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

// --- Merged from zqui_global_purge.cpp ---
namespace src_m0 {
// VGui: purges nodes from the global VGui CUtlRBTree.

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
} // namespace src_m0

// --- Merged from zqui_tree_balance.cpp ---
namespace src_m1 {
// VGui: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_141F0B0D8;
extern "C" u64 g_Root_141F0B0F0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_14053C220(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_141F0B0D8[index];
}

static DECOMP_NOINLINE void RotateLeft_14053C490(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14053C220(self, x)->m_Right;
    auto& nodes = g_Nodes_141F0B0D8;
    nodes[x].m_Right = Links_14053C220(self, y)->m_Left;
    if (Links_14053C220(self, y)->m_Left != IdxT(-1))
        nodes[Links_14053C220(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14053C220(self, x)->m_Parent;
    if (IdxT(g_Root_141F0B0F0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_141F0B0F0) = y;
    else if (Links_14053C220(self, Links_14053C220(self, x)->m_Parent)->m_Left == x)
        nodes[Links_14053C220(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_14053C220(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_14053C5B0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14053C220(self, x)->m_Left;
    auto& nodes = g_Nodes_141F0B0D8;
    nodes[x].m_Left = Links_14053C220(self, y)->m_Right;
    if (Links_14053C220(self, y)->m_Right != IdxT(-1))
        nodes[Links_14053C220(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14053C220(self, x)->m_Parent;
    if (IdxT(g_Root_141F0B0F0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_141F0B0F0) = y;
    else if (Links_14053C220(self, Links_14053C220(self, x)->m_Parent)->m_Right == x)
        nodes[Links_14053C220(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_14053C220(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x14053c2a0 symbol=BalanceTree_14053C2A0 status=cleaned name=BalanceTree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BalanceTree_14053C2A0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_141F0B0F0) && Links_14053C220(self, Links_14053C220(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_14053C220(self, elem)->m_Parent;
        IdxT grandparent = Links_14053C220(self, parent)->m_Parent;
        IdxT gpLeft = Links_14053C220(self, Links_14053C220(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_14053C220(self, grandparent)->m_Right;
            if (Links_14053C220(self, uncle)->m_Tag == 0)
            {
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[uncle].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14053C220(self, Links_14053C220(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_14053C490(self, elem);
                    parent = Links_14053C220(self, elem)->m_Parent;
                    grandparent = Links_14053C220(self, parent)->m_Parent;
                }
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                RotateRight_14053C5B0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_14053C220(self, grandparent)->m_Left;
            if (Links_14053C220(self, uncle)->m_Tag == 0)
            {
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[uncle].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14053C220(self, Links_14053C220(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_14053C5B0(self, elem);
                    parent = Links_14053C220(self, elem)->m_Parent;
                    grandparent = Links_14053C220(self, parent)->m_Parent;
                }
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                RotateLeft_14053C490(self, grandparent);
            }
        }
    }
    g_Nodes_141F0B0D8[IdxT(g_Root_141F0B0F0)].m_Tag = 1;
}
} // namespace src_m1
