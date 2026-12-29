// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier1/utl_tree_free_values.h"
#include "tier1/utl_tree_ops.h"

// --- Merged from zq2c_models.cpp ---
namespace src_m0 {
// Release the ModelFX groups and reset the global model tree.

namespace
{
using Node = UtlTree::RBNode<int, 32>;
using GroupTree = ContainerPurge::Tree<int>;

struct Group
{
    void* name;
    GroupTree entries;
    void* owner;
    void* context;
};

extern "C" Node* g_Nodes_1422C8CF8;
extern "C" int g_Root_1422C8D10;
struct Context {};

struct Nil
{
    int left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = int(-1); tag = 1; }
};

static DECOMP_NOINLINE Node* Links_1407121A0(Context, int index)
{
    static Nil invalid;
    if (index == int(-1))
        return reinterpret_cast<Node*>(&invalid);
    return &g_Nodes_1422C8CF8[index];
}

extern "C" void TreeClear_14070D820();
extern "C" void FreeEntries_14070F4F0(GroupTree*);
extern "C" void ClearEntries_14070F690(GroupTree*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

struct GroupPayload
{
    static FORCEINLINE void Reset(GroupTree& tree)
    {
        ClearEntries_14070F690(&tree);
        tree.freeHead = -1;
        BufferCleanup::Purge(tree.memory);
        tree.lastAllocated = -1;
    }

    static FORCEINLINE void Release(u8* fields)
    {
        auto* group = reinterpret_cast<Group**>(fields)[1];
        if (group)
        {
            FreeEntries_14070F4F0(&group->entries);
            Reset(group->entries);
            Reset(group->entries);
            BufferCleanup::Purge(group->entries.memory);
            SizedDelete_14117FCF0(group, sizeof(Group));
        }
    }
};
}

// @decomp va=0x14070a870 symbol=ClearModels_14070A870 status=cleaned name=ModelFX_ClearModels subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearModels_14070A870()
{
    using namespace TreeValueCleanup;
    constexpr int invalid = int(-1);
    int i = g_Root_1422C8D10;
    while (Links_1407121A0(Context{}, i)->m_Left != invalid)
        i = Links_1407121A0(Context{}, i)->m_Left;

    // Free values in order, keeping the links intact until the final clear.
    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        s64 index = i;
        alloc->Free(*reinterpret_cast<void**>(g_Nodes_1422C8CF8[index].m_pad));
        GroupPayload::Release(g_Nodes_1422C8CF8[index].m_pad);
        int right = Links_1407121A0(Context{}, index)->m_Right;
        if (right != invalid)
        {
            i = Links_1407121A0(Context{}, i)->m_Right;
            while (Links_1407121A0(Context{}, i)->m_Left != invalid)
                i = Links_1407121A0(Context{}, i)->m_Left;
        }
        else
        {
            int parent = Links_1407121A0(Context{}, i)->m_Parent;
            while (Links_1407121A0(Context{}, Links_1407121A0(Context{}, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = Links_1407121A0(Context{}, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070D820();
}
} // namespace src_m0

// --- Merged from zqce_balance_tree_712ee0.cpp ---
namespace src_m1 {
// Client entities: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_1422D3B38;
extern "C" u64 g_Root_1422D3B50;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140711E40(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_1422D3B38[index];
}

static DECOMP_NOINLINE void RotateLeft_140714780(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140711E40(self, x)->m_Right;
    auto& nodes = g_Nodes_1422D3B38;
    nodes[x].m_Right = Links_140711E40(self, y)->m_Left;
    if (Links_140711E40(self, y)->m_Left != IdxT(-1))
        nodes[Links_140711E40(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140711E40(self, x)->m_Parent;
    if (IdxT(g_Root_1422D3B50) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1422D3B50) = y;
    else if (Links_140711E40(self, Links_140711E40(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140711E40(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140711E40(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_1407148A0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140711E40(self, x)->m_Left;
    auto& nodes = g_Nodes_1422D3B38;
    nodes[x].m_Left = Links_140711E40(self, y)->m_Right;
    if (Links_140711E40(self, y)->m_Right != IdxT(-1))
        nodes[Links_140711E40(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140711E40(self, x)->m_Parent;
    if (IdxT(g_Root_1422D3B50) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1422D3B50) = y;
    else if (Links_140711E40(self, Links_140711E40(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140711E40(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140711E40(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140712ee0 symbol=BalanceTree_140712EE0 status=cleaned name=BalanceTree subsys=client_entities
extern "C" DECOMP_NOINLINE void BalanceTree_140712EE0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_1422D3B50) && Links_140711E40(self, Links_140711E40(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140711E40(self, elem)->m_Parent;
        IdxT grandparent = Links_140711E40(self, parent)->m_Parent;
        IdxT gpLeft = Links_140711E40(self, Links_140711E40(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140711E40(self, grandparent)->m_Right;
            if (Links_140711E40(self, uncle)->m_Tag == 0)
            {
                g_Nodes_1422D3B38[parent].m_Tag = 1;
                g_Nodes_1422D3B38[uncle].m_Tag = 1;
                g_Nodes_1422D3B38[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140711E40(self, Links_140711E40(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140714780(self, elem);
                    parent = Links_140711E40(self, elem)->m_Parent;
                    grandparent = Links_140711E40(self, parent)->m_Parent;
                }
                g_Nodes_1422D3B38[parent].m_Tag = 1;
                g_Nodes_1422D3B38[grandparent].m_Tag = 0;
                RotateRight_1407148A0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140711E40(self, grandparent)->m_Left;
            if (Links_140711E40(self, uncle)->m_Tag == 0)
            {
                g_Nodes_1422D3B38[parent].m_Tag = 1;
                g_Nodes_1422D3B38[uncle].m_Tag = 1;
                g_Nodes_1422D3B38[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140711E40(self, Links_140711E40(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_1407148A0(self, elem);
                    parent = Links_140711E40(self, elem)->m_Parent;
                    grandparent = Links_140711E40(self, parent)->m_Parent;
                }
                g_Nodes_1422D3B38[parent].m_Tag = 1;
                g_Nodes_1422D3B38[grandparent].m_Tag = 0;
                RotateLeft_140714780(self, grandparent);
            }
        }
    }
    g_Nodes_1422D3B38[IdxT(g_Root_1422D3B50)].m_Tag = 1;
}
} // namespace src_m1

// --- Merged from zqce_balance_tree_713510.cpp ---
namespace src_m2 {
// Client entities: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_1422C8CF8;
extern "C" u64 g_Root_1422C8D10;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_1407121A0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_1422C8CF8[index];
}

static DECOMP_NOINLINE void RotateLeft_140714E40(Context, IdxT x)
{
    Context self;
    IdxT y = Links_1407121A0(self, x)->m_Right;
    auto& nodes = g_Nodes_1422C8CF8;
    nodes[x].m_Right = Links_1407121A0(self, y)->m_Left;
    if (Links_1407121A0(self, y)->m_Left != IdxT(-1))
        nodes[Links_1407121A0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_1407121A0(self, x)->m_Parent;
    if (IdxT(g_Root_1422C8D10) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1422C8D10) = y;
    else if (Links_1407121A0(self, Links_1407121A0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_1407121A0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_1407121A0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140714F60(Context, IdxT x)
{
    Context self;
    IdxT y = Links_1407121A0(self, x)->m_Left;
    auto& nodes = g_Nodes_1422C8CF8;
    nodes[x].m_Left = Links_1407121A0(self, y)->m_Right;
    if (Links_1407121A0(self, y)->m_Right != IdxT(-1))
        nodes[Links_1407121A0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_1407121A0(self, x)->m_Parent;
    if (IdxT(g_Root_1422C8D10) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1422C8D10) = y;
    else if (Links_1407121A0(self, Links_1407121A0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_1407121A0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_1407121A0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140713510 symbol=BalanceTree_140713510 status=cleaned name=BalanceTree subsys=client_entities
extern "C" DECOMP_NOINLINE void BalanceTree_140713510(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_1422C8D10) && Links_1407121A0(self, Links_1407121A0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_1407121A0(self, elem)->m_Parent;
        IdxT grandparent = Links_1407121A0(self, parent)->m_Parent;
        IdxT gpLeft = Links_1407121A0(self, Links_1407121A0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_1407121A0(self, grandparent)->m_Right;
            if (Links_1407121A0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_1422C8CF8[parent].m_Tag = 1;
                g_Nodes_1422C8CF8[uncle].m_Tag = 1;
                g_Nodes_1422C8CF8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1407121A0(self, Links_1407121A0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140714E40(self, elem);
                    parent = Links_1407121A0(self, elem)->m_Parent;
                    grandparent = Links_1407121A0(self, parent)->m_Parent;
                }
                g_Nodes_1422C8CF8[parent].m_Tag = 1;
                g_Nodes_1422C8CF8[grandparent].m_Tag = 0;
                RotateRight_140714F60(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_1407121A0(self, grandparent)->m_Left;
            if (Links_1407121A0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_1422C8CF8[parent].m_Tag = 1;
                g_Nodes_1422C8CF8[uncle].m_Tag = 1;
                g_Nodes_1422C8CF8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1407121A0(self, Links_1407121A0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140714F60(self, elem);
                    parent = Links_1407121A0(self, elem)->m_Parent;
                    grandparent = Links_1407121A0(self, parent)->m_Parent;
                }
                g_Nodes_1422C8CF8[parent].m_Tag = 1;
                g_Nodes_1422C8CF8[grandparent].m_Tag = 0;
                RotateLeft_140714E40(self, grandparent);
            }
        }
    }
    g_Nodes_1422C8CF8[IdxT(g_Root_1422C8D10)].m_Tag = 1;
}
} // namespace src_m2

// --- Merged from zqce_balance_tree_9028c0.cpp ---
namespace src_m3 {
// Client entities: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_142323388;
extern "C" u64 g_Root_1423233A0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140901340(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_142323388[index];
}

static DECOMP_NOINLINE void RotateLeft_140903100(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140901340(self, x)->m_Right;
    auto& nodes = g_Nodes_142323388;
    nodes[x].m_Right = Links_140901340(self, y)->m_Left;
    if (Links_140901340(self, y)->m_Left != IdxT(-1))
        nodes[Links_140901340(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140901340(self, x)->m_Parent;
    if (IdxT(g_Root_1423233A0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1423233A0) = y;
    else if (Links_140901340(self, Links_140901340(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140901340(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140901340(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140903220(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140901340(self, x)->m_Left;
    auto& nodes = g_Nodes_142323388;
    nodes[x].m_Left = Links_140901340(self, y)->m_Right;
    if (Links_140901340(self, y)->m_Right != IdxT(-1))
        nodes[Links_140901340(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140901340(self, x)->m_Parent;
    if (IdxT(g_Root_1423233A0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_1423233A0) = y;
    else if (Links_140901340(self, Links_140901340(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140901340(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140901340(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x1409028c0 symbol=BalanceTree_1409028C0 status=cleaned name=BalanceTree subsys=client_entities
extern "C" DECOMP_NOINLINE void BalanceTree_1409028C0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_1423233A0) && Links_140901340(self, Links_140901340(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140901340(self, elem)->m_Parent;
        IdxT grandparent = Links_140901340(self, parent)->m_Parent;
        IdxT gpLeft = Links_140901340(self, Links_140901340(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140901340(self, grandparent)->m_Right;
            if (Links_140901340(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142323388[parent].m_Tag = 1;
                g_Nodes_142323388[uncle].m_Tag = 1;
                g_Nodes_142323388[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140901340(self, Links_140901340(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140903100(self, elem);
                    parent = Links_140901340(self, elem)->m_Parent;
                    grandparent = Links_140901340(self, parent)->m_Parent;
                }
                g_Nodes_142323388[parent].m_Tag = 1;
                g_Nodes_142323388[grandparent].m_Tag = 0;
                RotateRight_140903220(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140901340(self, grandparent)->m_Left;
            if (Links_140901340(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142323388[parent].m_Tag = 1;
                g_Nodes_142323388[uncle].m_Tag = 1;
                g_Nodes_142323388[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140901340(self, Links_140901340(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140903220(self, elem);
                    parent = Links_140901340(self, elem)->m_Parent;
                    grandparent = Links_140901340(self, parent)->m_Parent;
                }
                g_Nodes_142323388[parent].m_Tag = 1;
                g_Nodes_142323388[grandparent].m_Tag = 0;
                RotateLeft_140903100(self, grandparent);
            }
        }
    }
    g_Nodes_142323388[IdxT(g_Root_1423233A0)].m_Tag = 1;
}
} // namespace src_m3
