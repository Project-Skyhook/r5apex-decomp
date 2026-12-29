// Particles: red-black tree rebalance helper after node insertion.
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 48>;
extern "C" NodeT* g_Nodes_1427BF0D8;
extern "C" u64 g_Root_1427BF0F0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140F40580(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_1427BF0D8[index];
}

static DECOMP_NOINLINE void RotateLeft_140F429B0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140F40580(self, x)->m_Right;
    auto& nodes = g_Nodes_1427BF0D8;
    nodes[x].m_Right = Links_140F40580(self, y)->m_Left;
    if (Links_140F40580(self, y)->m_Left != IdxT(-1))
        nodes[Links_140F40580(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140F40580(self, x)->m_Parent;
    if (IdxT(g_Root_1427BF0F0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1427BF0F0) = y;
    else if (Links_140F40580(self, Links_140F40580(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140F40580(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140F40580(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140F42B00(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140F40580(self, x)->m_Left;
    auto& nodes = g_Nodes_1427BF0D8;
    nodes[x].m_Left = Links_140F40580(self, y)->m_Right;
    if (Links_140F40580(self, y)->m_Right != IdxT(-1))
        nodes[Links_140F40580(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140F40580(self, x)->m_Parent;
    if (IdxT(g_Root_1427BF0F0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1427BF0F0) = y;
    else if (Links_140F40580(self, Links_140F40580(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140F40580(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140F40580(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140f41f30 symbol=BalanceTree_140F41F30 status=cleaned name=BalanceTree subsys=particles
extern "C" DECOMP_NOINLINE void BalanceTree_140F41F30(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_1427BF0F0) && Links_140F40580(self, Links_140F40580(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140F40580(self, elem)->m_Parent;
        IdxT grandparent = Links_140F40580(self, parent)->m_Parent;
        IdxT gpLeft = Links_140F40580(self, Links_140F40580(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140F40580(self, grandparent)->m_Right;
            if (Links_140F40580(self, uncle)->m_Tag == 0)
            {
                g_Nodes_1427BF0D8[parent].m_Tag = 1;
                g_Nodes_1427BF0D8[uncle].m_Tag = 1;
                g_Nodes_1427BF0D8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140F40580(self, Links_140F40580(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140F429B0(self, elem);
                    parent = Links_140F40580(self, elem)->m_Parent;
                    grandparent = Links_140F40580(self, parent)->m_Parent;
                }
                g_Nodes_1427BF0D8[parent].m_Tag = 1;
                g_Nodes_1427BF0D8[grandparent].m_Tag = 0;
                RotateRight_140F42B00(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140F40580(self, grandparent)->m_Left;
            if (Links_140F40580(self, uncle)->m_Tag == 0)
            {
                g_Nodes_1427BF0D8[parent].m_Tag = 1;
                g_Nodes_1427BF0D8[uncle].m_Tag = 1;
                g_Nodes_1427BF0D8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140F40580(self, Links_140F40580(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140F42B00(self, elem);
                    parent = Links_140F40580(self, elem)->m_Parent;
                    grandparent = Links_140F40580(self, parent)->m_Parent;
                }
                g_Nodes_1427BF0D8[parent].m_Tag = 1;
                g_Nodes_1427BF0D8[grandparent].m_Tag = 0;
                RotateLeft_140F429B0(self, grandparent);
            }
        }
    }
    g_Nodes_1427BF0D8[IdxT(g_Root_1427BF0F0)].m_Tag = 1;
}
