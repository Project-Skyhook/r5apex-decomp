// Client entities: red-black tree rebalance helper after node insertion.
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 24>;
extern "C" NodeT* g_Nodes_142327DE8;
extern "C" u64 g_Root_142327E00;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_1409015C0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_142327DE8[index];
}

static DECOMP_NOINLINE void RotateLeft_140903340(Context, IdxT x)
{
    Context self;
    IdxT y = Links_1409015C0(self, x)->m_Right;
    auto& nodes = g_Nodes_142327DE8;
    nodes[x].m_Right = Links_1409015C0(self, y)->m_Left;
    if (Links_1409015C0(self, y)->m_Left != IdxT(-1))
        nodes[Links_1409015C0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_1409015C0(self, x)->m_Parent;
    if (IdxT(g_Root_142327E00) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142327E00) = y;
    else if (Links_1409015C0(self, Links_1409015C0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_1409015C0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_1409015C0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140903490(Context, IdxT x)
{
    Context self;
    IdxT y = Links_1409015C0(self, x)->m_Left;
    auto& nodes = g_Nodes_142327DE8;
    nodes[x].m_Left = Links_1409015C0(self, y)->m_Right;
    if (Links_1409015C0(self, y)->m_Right != IdxT(-1))
        nodes[Links_1409015C0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_1409015C0(self, x)->m_Parent;
    if (IdxT(g_Root_142327E00) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142327E00) = y;
    else if (Links_1409015C0(self, Links_1409015C0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_1409015C0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_1409015C0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140902ab0 symbol=BalanceTree_140902AB0 status=cleaned name=BalanceTree subsys=client_entities
extern "C" DECOMP_NOINLINE void BalanceTree_140902AB0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_142327E00) && Links_1409015C0(self, Links_1409015C0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_1409015C0(self, elem)->m_Parent;
        IdxT grandparent = Links_1409015C0(self, parent)->m_Parent;
        IdxT gpLeft = Links_1409015C0(self, Links_1409015C0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_1409015C0(self, grandparent)->m_Right;
            if (Links_1409015C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[uncle].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1409015C0(self, Links_1409015C0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140903340(self, elem);
                    parent = Links_1409015C0(self, elem)->m_Parent;
                    grandparent = Links_1409015C0(self, parent)->m_Parent;
                }
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                RotateRight_140903490(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_1409015C0(self, grandparent)->m_Left;
            if (Links_1409015C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[uncle].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1409015C0(self, Links_1409015C0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140903490(self, elem);
                    parent = Links_1409015C0(self, elem)->m_Parent;
                    grandparent = Links_1409015C0(self, parent)->m_Parent;
                }
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                RotateLeft_140903340(self, grandparent);
            }
        }
    }
    g_Nodes_142327DE8[IdxT(g_Root_142327E00)].m_Tag = 1;
}
