// Engine core: red-black tree rebalance helper after node insertion.
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_14173CB98;
extern "C" u64 g_Root_14173CBB0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_14026E7C0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_14173CB98[index];
}

static DECOMP_NOINLINE void RotateLeft_14026FE90(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14026E7C0(self, x)->m_Right;
    auto& nodes = g_Nodes_14173CB98;
    nodes[x].m_Right = Links_14026E7C0(self, y)->m_Left;
    if (Links_14026E7C0(self, y)->m_Left != IdxT(-1))
        nodes[Links_14026E7C0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14026E7C0(self, x)->m_Parent;
    if (IdxT(g_Root_14173CBB0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14173CBB0) = y;
    else if (Links_14026E7C0(self, Links_14026E7C0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_14026FFB0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14026E7C0(self, x)->m_Left;
    auto& nodes = g_Nodes_14173CB98;
    nodes[x].m_Left = Links_14026E7C0(self, y)->m_Right;
    if (Links_14026E7C0(self, y)->m_Right != IdxT(-1))
        nodes[Links_14026E7C0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14026E7C0(self, x)->m_Parent;
    if (IdxT(g_Root_14173CBB0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14173CBB0) = y;
    else if (Links_14026E7C0(self, Links_14026E7C0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x14026f560 symbol=BalanceTree_14026F560 status=cleaned name=BalanceEngineTree subsys=engine_core
extern "C" DECOMP_NOINLINE void BalanceTree_14026F560(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_14173CBB0) && Links_14026E7C0(self, Links_14026E7C0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_14026E7C0(self, elem)->m_Parent;
        IdxT grandparent = Links_14026E7C0(self, parent)->m_Parent;
        IdxT gpLeft = Links_14026E7C0(self, Links_14026E7C0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_14026E7C0(self, grandparent)->m_Right;
            if (Links_14026E7C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[uncle].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14026E7C0(self, Links_14026E7C0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_14026FE90(self, elem);
                    parent = Links_14026E7C0(self, elem)->m_Parent;
                    grandparent = Links_14026E7C0(self, parent)->m_Parent;
                }
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                RotateRight_14026FFB0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_14026E7C0(self, grandparent)->m_Left;
            if (Links_14026E7C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[uncle].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14026E7C0(self, Links_14026E7C0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_14026FFB0(self, elem);
                    parent = Links_14026E7C0(self, elem)->m_Parent;
                    grandparent = Links_14026E7C0(self, parent)->m_Parent;
                }
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                RotateLeft_14026FE90(self, grandparent);
            }
        }
    }
    g_Nodes_14173CB98[IdxT(g_Root_14173CBB0)].m_Tag = 1;
}
