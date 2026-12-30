// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "entity_tree_clear.h"
#include <intrin.h>
#include "tier1/utl_tree_free_values.h"

// --- Merged from sw1_balance_24_large.cpp ---
namespace src_u0 {
// Server red-black tree rebalancing helper (24-byte nodes).

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 24>;
extern "C" NodeT* g_Nodes_142391238;
extern "C" u64 g_Root_142391250;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140C915A0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_142391238[index];
}

static DECOMP_NOINLINE void RotateLeft_140C92710(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140C915A0(self, x)->m_Right;
    auto& nodes = g_Nodes_142391238;
    nodes[x].m_Right = Links_140C915A0(self, y)->m_Left;
    if (Links_140C915A0(self, y)->m_Left != IdxT(-1))
        nodes[Links_140C915A0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140C915A0(self, x)->m_Parent;
    if (IdxT(g_Root_142391250) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142391250) = y;
    else if (Links_140C915A0(self, Links_140C915A0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140C915A0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140C915A0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140C92860(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140C915A0(self, x)->m_Left;
    auto& nodes = g_Nodes_142391238;
    nodes[x].m_Left = Links_140C915A0(self, y)->m_Right;
    if (Links_140C915A0(self, y)->m_Right != IdxT(-1))
        nodes[Links_140C915A0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140C915A0(self, x)->m_Parent;
    if (IdxT(g_Root_142391250) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142391250) = y;
    else if (Links_140C915A0(self, Links_140C915A0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140C915A0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140C915A0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140c922b0 symbol=BalanceTree_140C922B0 status=cleaned name=BalanceTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void BalanceTree_140C922B0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_142391250) && Links_140C915A0(self, Links_140C915A0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140C915A0(self, elem)->m_Parent;
        IdxT grandparent = Links_140C915A0(self, parent)->m_Parent;
        IdxT gpLeft = Links_140C915A0(self, Links_140C915A0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140C915A0(self, grandparent)->m_Right;
            if (Links_140C915A0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142391238[parent].m_Tag = 1;
                g_Nodes_142391238[uncle].m_Tag = 1;
                g_Nodes_142391238[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140C915A0(self, Links_140C915A0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140C92710(self, elem);
                    parent = Links_140C915A0(self, elem)->m_Parent;
                    grandparent = Links_140C915A0(self, parent)->m_Parent;
                }
                g_Nodes_142391238[parent].m_Tag = 1;
                g_Nodes_142391238[grandparent].m_Tag = 0;
                RotateRight_140C92860(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140C915A0(self, grandparent)->m_Left;
            if (Links_140C915A0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142391238[parent].m_Tag = 1;
                g_Nodes_142391238[uncle].m_Tag = 1;
                g_Nodes_142391238[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140C915A0(self, Links_140C915A0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140C92860(self, elem);
                    parent = Links_140C915A0(self, elem)->m_Parent;
                    grandparent = Links_140C915A0(self, parent)->m_Parent;
                }
                g_Nodes_142391238[parent].m_Tag = 1;
                g_Nodes_142391238[grandparent].m_Tag = 0;
                RotateLeft_140C92710(self, grandparent);
            }
        }
    }
    g_Nodes_142391238[IdxT(g_Root_142391250)].m_Tag = 1;
}
} // namespace src_u0

// --- Merged from sw1_balance_32_large.cpp ---
namespace src_u1 {
// Server red-black tree rebalancing helper (32-byte nodes).

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_14238CDD8;
extern "C" u64 g_Root_14238CDF0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140C91320(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_14238CDD8[index];
}

static DECOMP_NOINLINE void RotateLeft_140C924D0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140C91320(self, x)->m_Right;
    auto& nodes = g_Nodes_14238CDD8;
    nodes[x].m_Right = Links_140C91320(self, y)->m_Left;
    if (Links_140C91320(self, y)->m_Left != IdxT(-1))
        nodes[Links_140C91320(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140C91320(self, x)->m_Parent;
    if (IdxT(g_Root_14238CDF0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14238CDF0) = y;
    else if (Links_140C91320(self, Links_140C91320(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140C91320(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140C91320(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140C925F0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140C91320(self, x)->m_Left;
    auto& nodes = g_Nodes_14238CDD8;
    nodes[x].m_Left = Links_140C91320(self, y)->m_Right;
    if (Links_140C91320(self, y)->m_Right != IdxT(-1))
        nodes[Links_140C91320(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140C91320(self, x)->m_Parent;
    if (IdxT(g_Root_14238CDF0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14238CDF0) = y;
    else if (Links_140C91320(self, Links_140C91320(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140C91320(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140C91320(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140c920c0 symbol=BalanceTree_140C920C0 status=cleaned name=BalanceTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void BalanceTree_140C920C0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_14238CDF0) && Links_140C91320(self, Links_140C91320(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140C91320(self, elem)->m_Parent;
        IdxT grandparent = Links_140C91320(self, parent)->m_Parent;
        IdxT gpLeft = Links_140C91320(self, Links_140C91320(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140C91320(self, grandparent)->m_Right;
            if (Links_140C91320(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14238CDD8[parent].m_Tag = 1;
                g_Nodes_14238CDD8[uncle].m_Tag = 1;
                g_Nodes_14238CDD8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140C91320(self, Links_140C91320(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140C924D0(self, elem);
                    parent = Links_140C91320(self, elem)->m_Parent;
                    grandparent = Links_140C91320(self, parent)->m_Parent;
                }
                g_Nodes_14238CDD8[parent].m_Tag = 1;
                g_Nodes_14238CDD8[grandparent].m_Tag = 0;
                RotateRight_140C925F0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140C91320(self, grandparent)->m_Left;
            if (Links_140C91320(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14238CDD8[parent].m_Tag = 1;
                g_Nodes_14238CDD8[uncle].m_Tag = 1;
                g_Nodes_14238CDD8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140C91320(self, Links_140C91320(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140C925F0(self, elem);
                    parent = Links_140C91320(self, elem)->m_Parent;
                    grandparent = Links_140C91320(self, parent)->m_Parent;
                }
                g_Nodes_14238CDD8[parent].m_Tag = 1;
                g_Nodes_14238CDD8[grandparent].m_Tag = 0;
                RotateLeft_140C924D0(self, grandparent);
            }
        }
    }
    g_Nodes_14238CDD8[IdxT(g_Root_14238CDF0)].m_Tag = 1;
}
} // namespace src_u1

// --- Merged from sw1_balance_48_large.cpp ---
namespace src_u2 {
// Server red-black tree rebalancing helper (48-byte nodes).

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 48>;
extern "C" NodeT* g_Nodes_14238F198;
extern "C" u64 g_Root_14238F1B0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_140C8E730(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_14238F198[index];
}

static DECOMP_NOINLINE void RotateLeft_140C91640(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140C8E730(self, x)->m_Right;
    auto& nodes = g_Nodes_14238F198;
    nodes[x].m_Right = Links_140C8E730(self, y)->m_Left;
    if (Links_140C8E730(self, y)->m_Left != IdxT(-1))
        nodes[Links_140C8E730(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140C8E730(self, x)->m_Parent;
    if (IdxT(g_Root_14238F1B0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14238F1B0) = y;
    else if (Links_140C8E730(self, Links_140C8E730(self, x)->m_Parent)->m_Left == x)
        nodes[Links_140C8E730(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_140C8E730(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140C91790(Context, IdxT x)
{
    Context self;
    IdxT y = Links_140C8E730(self, x)->m_Left;
    auto& nodes = g_Nodes_14238F198;
    nodes[x].m_Left = Links_140C8E730(self, y)->m_Right;
    if (Links_140C8E730(self, y)->m_Right != IdxT(-1))
        nodes[Links_140C8E730(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_140C8E730(self, x)->m_Parent;
    if (IdxT(g_Root_14238F1B0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14238F1B0) = y;
    else if (Links_140C8E730(self, Links_140C8E730(self, x)->m_Parent)->m_Right == x)
        nodes[Links_140C8E730(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_140C8E730(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140c8fbb0 symbol=BalanceTree_140C8FBB0 status=cleaned name=BalanceTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void BalanceTree_140C8FBB0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_14238F1B0) && Links_140C8E730(self, Links_140C8E730(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_140C8E730(self, elem)->m_Parent;
        IdxT grandparent = Links_140C8E730(self, parent)->m_Parent;
        IdxT gpLeft = Links_140C8E730(self, Links_140C8E730(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_140C8E730(self, grandparent)->m_Right;
            if (Links_140C8E730(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14238F198[parent].m_Tag = 1;
                g_Nodes_14238F198[uncle].m_Tag = 1;
                g_Nodes_14238F198[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140C8E730(self, Links_140C8E730(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140C91640(self, elem);
                    parent = Links_140C8E730(self, elem)->m_Parent;
                    grandparent = Links_140C8E730(self, parent)->m_Parent;
                }
                g_Nodes_14238F198[parent].m_Tag = 1;
                g_Nodes_14238F198[grandparent].m_Tag = 0;
                RotateRight_140C91790(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_140C8E730(self, grandparent)->m_Left;
            if (Links_140C8E730(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14238F198[parent].m_Tag = 1;
                g_Nodes_14238F198[uncle].m_Tag = 1;
                g_Nodes_14238F198[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140C8E730(self, Links_140C8E730(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140C91790(self, elem);
                    parent = Links_140C8E730(self, elem)->m_Parent;
                    grandparent = Links_140C8E730(self, parent)->m_Parent;
                }
                g_Nodes_14238F198[parent].m_Tag = 1;
                g_Nodes_14238F198[grandparent].m_Tag = 0;
                RotateLeft_140C91640(self, grandparent);
            }
        }
    }
    g_Nodes_14238F198[IdxT(g_Root_14238F1B0)].m_Tag = 1;
}
} // namespace src_u2

// --- Merged from sw1_purge_tree_large.cpp ---
namespace src_u3 {
// Server purge tree.

namespace
{
using namespace TreeValueCleanup;
using Index = u16;
using TreeType = UtlTree::CUtlRBTree<Index, 24>;
using Node = UtlTree::RBNode<Index, 24>;

static DECOMP_NOINLINE Node* TreeLinks_140C915A0(TreeType*, Index);
template<TreeType& tree, void (*Clear)()>
static FORCEINLINE void FreeGlobalValues()
{
    constexpr Index invalid = Index(-1);
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&tree.m_Root);
    Index i = u16(rootAndCount);
    while (TreeLinks_140C915A0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140C915A0(nullptr, i)->m_Left;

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
        if (TreeLinks_140C915A0(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_140C915A0(nullptr, i)->m_Right;
            while (TreeLinks_140C915A0(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_140C915A0(nullptr, next.index)->m_Left;
        }
        else
        {
            Index parent = TreeLinks_140C915A0(nullptr, i)->m_Parent;
            while (TreeLinks_140C915A0(nullptr, TreeLinks_140C915A0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140C915A0(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    Clear();
}

extern "C" TreeType g_Tree_142391230;

static DECOMP_NOINLINE Node* TreeLinks_140C915A0(TreeType*, Index index)
{
    static ServerTree::InvalidLinks nil;
    if (index != 0xffff)
        return &g_Tree_142391230.m_pElements[index];
    return reinterpret_cast<Node*>(&nil);
}

}

// @decomp va=0x140c72f60 size=197 symbol=FindWeaponInfo_140C72F60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* FindWeaponInfo_140C72F60(const char* name)
{
    if (name != nullptr)
    {
        TreeType& tree = g_Tree_142391230;
        struct Key
        {
            const char* name;
            void* info;
        } key;
        key.name = name;

        u16 index = tree.m_Root;
        while (index != 0xffff)
        {
            if (tree.m_LessFunc(&key, tree.m_pElements[index].m_pad))
                index = TreeLinks_140C915A0(&tree, index)->m_Left;
            else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &key))
                index = TreeLinks_140C915A0(&tree, index)->m_Right;
            else
                break;
        }
        if (index != 0xffff)
            return *reinterpret_cast<void**>(tree.m_pElements[index].m_pad + 8);
    }
    return nullptr;
}

// @decomp va=0x140c8fad0 size=201 symbol=TreeClear_140C8FAD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeClear_140C8FAD0()
{
    ServerTree::Clear<24, g_Tree_142391230>(
        [](TreeType* tree, u16 i) { return TreeLinks_140C915A0(tree, i); },
        [](TreeType*, u16) {});
}

// @decomp va=0x140c8dd10 symbol=PurgeTree_140C8DD10 status=cleaned name=PurgeTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeTree_140C8DD10()
{
    FreeGlobalValues<g_Tree_142391230, TreeClear_140C8FAD0>();
}
} // namespace src_u3
