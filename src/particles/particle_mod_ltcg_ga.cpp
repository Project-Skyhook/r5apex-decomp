// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

// --- Merged from zqpt_balance_24.cpp ---
namespace src_m0 {
// Particles: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 24>;
extern "C" NodeT* g_Nodes_142384BA8;
extern "C" u64 g_Root_142384BC0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140BCA810(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_142384BA8[index];
}

static DECOMP_NOINLINE void RotateLeft_140BCB390(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140BCA810(self, x)->m_Right;
    auto& nodes = g_Nodes_142384BA8;
    nodes[x].m_Right = Links_140BCA810(self, y)->m_Left;
    if (Links_140BCA810(self, y)->m_Left != IdxT(-1))
        nodes[Links_140BCA810(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140BCA810(self, x)->m_Parent;
    if (IdxT(g_Root_142384BC0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142384BC0) = y;
    else if (Links_140BCA810(self, Links_140BCA810(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140BCA810(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140BCA810(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140BCB4E0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140BCA810(self, x)->m_Left;
    auto& nodes = g_Nodes_142384BA8;
    nodes[x].m_Left = Links_140BCA810(self, y)->m_Right;
    if (Links_140BCA810(self, y)->m_Right != IdxT(-1))
        nodes[Links_140BCA810(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140BCA810(self, x)->m_Parent;
    if (IdxT(g_Root_142384BC0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142384BC0) = y;
    else if (Links_140BCA810(self, Links_140BCA810(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140BCA810(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140BCA810(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140bcaea0 symbol=BalanceTree_140BCAEA0 status=cleaned name=BalanceTree subsys=particles
extern "C" DECOMP_NOINLINE void BalanceTree_140BCAEA0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_142384BC0) && Links_140BCA810(self, Links_140BCA810(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140BCA810(self, elem)->m_Parent;
        IdxT grandparent = Links_140BCA810(self, parent)->m_Parent;
        IdxT gpLeft = Links_140BCA810(self, Links_140BCA810(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140BCA810(self, grandparent)->m_Right;
            if (Links_140BCA810(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142384BA8[parent].m_Tag = 1;
                g_Nodes_142384BA8[uncle].m_Tag = 1;
                g_Nodes_142384BA8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140BCA810(self, Links_140BCA810(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140BCB390(self, elem);
                    parent = Links_140BCA810(self, elem)->m_Parent;
                    grandparent = Links_140BCA810(self, parent)->m_Parent;
                }
                g_Nodes_142384BA8[parent].m_Tag = 1;
                g_Nodes_142384BA8[grandparent].m_Tag = 0;
                RotateRight_140BCB4E0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140BCA810(self, grandparent)->m_Left;
            if (Links_140BCA810(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142384BA8[parent].m_Tag = 1;
                g_Nodes_142384BA8[uncle].m_Tag = 1;
                g_Nodes_142384BA8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140BCA810(self, Links_140BCA810(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140BCB4E0(self, elem);
                    parent = Links_140BCA810(self, elem)->m_Parent;
                    grandparent = Links_140BCA810(self, parent)->m_Parent;
                }
                g_Nodes_142384BA8[parent].m_Tag = 1;
                g_Nodes_142384BA8[grandparent].m_Tag = 0;
                RotateLeft_140BCB390(self, grandparent);
            }
        }
    }
    g_Nodes_142384BA8[IdxT(g_Root_142384BC0)].m_Tag = 1;
}
} // namespace src_m0

// --- Merged from zqpt_balance_48.cpp ---
namespace src_m1 {
// Particles: red-black tree rebalance helper after node insertion.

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
} // namespace src_m1

// --- Merged from zqpt_balance_56.cpp ---
namespace src_m2 {
// Particles: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 56>;
extern "C" NodeT* g_Nodes_14234C0B8;
extern "C" u64 g_Root_14234C0D0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140BCAAE0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_14234C0B8[index];
}

static DECOMP_NOINLINE void RotateLeft_140BCB630(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140BCAAE0(self, x)->m_Right;
    auto& nodes = g_Nodes_14234C0B8;
    nodes[x].m_Right = Links_140BCAAE0(self, y)->m_Left;
    if (Links_140BCAAE0(self, y)->m_Left != IdxT(-1))
        nodes[Links_140BCAAE0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140BCAAE0(self, x)->m_Parent;
    if (IdxT(g_Root_14234C0D0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14234C0D0) = y;
    else if (Links_140BCAAE0(self, Links_140BCAAE0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140BCAAE0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140BCAAE0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140BCB770(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140BCAAE0(self, x)->m_Left;
    auto& nodes = g_Nodes_14234C0B8;
    nodes[x].m_Left = Links_140BCAAE0(self, y)->m_Right;
    if (Links_140BCAAE0(self, y)->m_Right != IdxT(-1))
        nodes[Links_140BCAAE0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140BCAAE0(self, x)->m_Parent;
    if (IdxT(g_Root_14234C0D0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14234C0D0) = y;
    else if (Links_140BCAAE0(self, Links_140BCAAE0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140BCAAE0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140BCAAE0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140bcb0c0 symbol=BalanceTree_140BCB0C0 status=cleaned name=BalanceTree subsys=particles
extern "C" DECOMP_NOINLINE void BalanceTree_140BCB0C0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_14234C0D0) && Links_140BCAAE0(self, Links_140BCAAE0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140BCAAE0(self, elem)->m_Parent;
        IdxT grandparent = Links_140BCAAE0(self, parent)->m_Parent;
        IdxT gpLeft = Links_140BCAAE0(self, Links_140BCAAE0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140BCAAE0(self, grandparent)->m_Right;
            if (Links_140BCAAE0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14234C0B8[parent].m_Tag = 1;
                g_Nodes_14234C0B8[uncle].m_Tag = 1;
                g_Nodes_14234C0B8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140BCAAE0(self, Links_140BCAAE0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140BCB630(self, elem);
                    parent = Links_140BCAAE0(self, elem)->m_Parent;
                    grandparent = Links_140BCAAE0(self, parent)->m_Parent;
                }
                g_Nodes_14234C0B8[parent].m_Tag = 1;
                g_Nodes_14234C0B8[grandparent].m_Tag = 0;
                RotateRight_140BCB770(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140BCAAE0(self, grandparent)->m_Left;
            if (Links_140BCAAE0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14234C0B8[parent].m_Tag = 1;
                g_Nodes_14234C0B8[uncle].m_Tag = 1;
                g_Nodes_14234C0B8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140BCAAE0(self, Links_140BCAAE0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140BCB770(self, elem);
                    parent = Links_140BCAAE0(self, elem)->m_Parent;
                    grandparent = Links_140BCAAE0(self, parent)->m_Parent;
                }
                g_Nodes_14234C0B8[parent].m_Tag = 1;
                g_Nodes_14234C0B8[grandparent].m_Tag = 0;
                RotateLeft_140BCB630(self, grandparent);
            }
        }
    }
    g_Nodes_14234C0B8[IdxT(g_Root_14234C0D0)].m_Tag = 1;
}
} // namespace src_m2
