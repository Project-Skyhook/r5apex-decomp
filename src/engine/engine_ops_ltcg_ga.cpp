// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_free_values.h"
#include <intrin.h>

// --- Merged from engine_ops_ltcg_ga.cpp ---
namespace ag_u0 {
// Engine core: CUtlRBTree value-cleanup and clear routine.

namespace
{
using namespace TreeValueCleanup;
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType g_Tree_14173CB90;
extern "C" void TreeClear_14026B600();
static DECOMP_NOINLINE Node* TreeLinks_14026E7C0(TreeType*, s32 index);

static FORCEINLINE void FreeTree_14173CB90()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_14173CB90.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (TreeLinks_14026E7C0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_14026E7C0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_14173CB90.m_pElements[i].m_pad));
        if (TreeLinks_14026E7C0(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_14026E7C0(nullptr, i)->m_Right;
            while (TreeLinks_14026E7C0(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_14026E7C0(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_14026E7C0(nullptr, i)->m_Parent;
            while (TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_14026E7C0(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    TreeClear_14026B600();
}

static DECOMP_NOINLINE Node* TreeLinks_14026E7C0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_14173CB90.m_pElements[index];
}
}

// Frees all values stored in the engine RB-tree and clears tree links.
// @decomp va=0x14026a6f0 symbol=PurgeAndDeleteTree_14026A6F0 status=cleaned name=sub_14026a6f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14026A6F0()
{
    FreeTree_14173CB90();
}
} // namespace ag_u0

// --- Merged from engine_ops_ltcg_ga_2.cpp ---
namespace ag_u1 {
// Engine core: 32-bit CUtlRBTree clear and rotation routines.

namespace AgW2iEngRbTree
{
using namespace TreeValueCleanup;
using TreeType = UtlTree::CUtlRBTree<s32, 32>;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct RawTree32
{
    Node* m_pElements; // +0x00 (0x14173cb98)
    u32   m_nAlloc;    // +0x08 (0x14173cba0)
    u8    m_pad0C[0x0C];
    s32   m_Root;      // +0x18 (0x14173cbb0)
    s32   m_Count;     // +0x1C (0x14173cbb4)
    s32   m_FreeHead;  // +0x20 (0x14173cbb8)
    s32   m_MaxAlloc;  // +0x24 (0x14173cbbc)
};
} // namespace AgW2iEngRbTree

using namespace AgW2iEngRbTree;

extern "C"
{
    extern TreeType g_Tree_14173cb90; // base 0x14173cb90, m_pElements at 0x14173cb98
}

namespace AgW2iEngRbTree
{
static DECOMP_NOINLINE Node* TreeLinks_14026e7c0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_14173cb90.m_pElements[index];
}

static FORCEINLINE void RemoveAll_Tree32()
{
    RawTree32& t = *reinterpret_cast<RawTree32*>(&g_Tree_14173cb90.m_pElements);
    if (t.m_MaxAlloc == -1)
        return;

    s32 i = (t.m_nAlloc > 0) ? 0 : -1;
    while (i != -1)
    {
        if (static_cast<u32>(i) < t.m_nAlloc && i <= t.m_MaxAlloc)
        {
            Node* n = TreeLinks_14026e7c0(nullptr, i);
            if (n->m_Left != i)
            {
                t.m_pElements[i].m_Right = t.m_FreeHead;
                t.m_pElements[i].m_Left = i;
                t.m_FreeHead = i;
            }
        }
        if (i == t.m_MaxAlloc)
            break;
        s32 next = i + 1;
        i = (static_cast<u32>(next) < t.m_nAlloc) ? next : -1;
    }
    t.m_Root = -1;
    t.m_Count = 0;
}

static FORCEINLINE void RotateLeft_Tree32(s32 elem)
{
    s32 right = TreeLinks_14026e7c0(nullptr, elem)->m_Right;
    g_Tree_14173cb90.m_pElements[elem].m_Right = TreeLinks_14026e7c0(nullptr, right)->m_Left;
    if (TreeLinks_14026e7c0(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeLinks_14026e7c0(nullptr, right)->m_Left;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeLinks_14026e7c0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(right * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_Tree_14173cb90.m_Root)
    {
        if (TreeLinks_14026e7c0(nullptr, TreeLinks_14026e7c0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_14173cb90.m_pElements[TreeLinks_14026e7c0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_14173cb90.m_pElements[TreeLinks_14026e7c0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_14173cb90.m_Root = right;

    static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static FORCEINLINE void RotateRight_Tree32(s32 elem)
{
    s32 left = TreeLinks_14026e7c0(nullptr, elem)->m_Left;
    g_Tree_14173cb90.m_pElements[elem].m_Left = TreeLinks_14026e7c0(nullptr, left)->m_Right;
    if (TreeLinks_14026e7c0(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_14026e7c0(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_14026e7c0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_14173cb90.m_Root)
    {
        if (TreeLinks_14026e7c0(nullptr, TreeLinks_14026e7c0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_14173cb90.m_pElements[TreeLinks_14026e7c0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_14173cb90.m_pElements[TreeLinks_14026e7c0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_14173cb90.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_14173cb90).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}
} // namespace AgW2iEngRbTree

extern "C" {

// @decomp va=0x14026b600 size=171 status=cleaned symbol=TreeClear_14026B600
DECOMP_NOINLINE void TreeClear_14026B600()
{
    RemoveAll_Tree32();
}

// @decomp va=0x14026fe90 size=280 status=cleaned symbol=RotateLeft_14026FE90
DECOMP_NOINLINE void RotateLeft_14026FE90(TreeType*, s32 elem)
{
    RotateLeft_Tree32(elem);
}

// @decomp va=0x14026ffb0 size=287 status=cleaned symbol=RotateRight_14026FFB0
DECOMP_NOINLINE void RotateRight_14026FFB0(TreeType*, s32 elem)
{
    RotateRight_Tree32(elem);
}

} // extern "C"
} // namespace ag_u1
