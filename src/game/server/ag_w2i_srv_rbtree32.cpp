// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Server and world: 32-bit CUtlRBTree (stride 0x20) purge, clear, and rotations.
#include "tier1/utl_tree_free_values.h"
#include <intrin.h>

namespace AgW2iSrvRbTree32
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
    Node* m_pElements; // +0x00 (0x14238cdd8)
    u32   m_nAlloc;    // +0x08 (0x14238cde0)
    u8    m_pad0C[0x0C];
    s32   m_Root;      // +0x18 (0x14238cdf0)
    s32   m_Count;     // +0x1C (0x14238cdf4)
    s32   m_FreeHead;  // +0x20 (0x14238cdf8)
    s32   m_MaxAlloc;  // +0x24 (0x14238cdfc)
};
} // namespace AgW2iSrvRbTree32

using namespace AgW2iSrvRbTree32;

extern "C"
{
    extern TreeType g_Tree_14238cdd0; // base 0x14238cdd0, m_pElements at 0x14238cdd8
    extern void TreeClear_140C8DC60();
}

namespace AgW2iSrvRbTree32
{
static DECOMP_NOINLINE Node* TreeLinks_140c91320(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_14238cdd0.m_pElements[index];
}

static FORCEINLINE void RemoveAll_Tree32()
{
    RawTree32& t = *reinterpret_cast<RawTree32*>(&g_Tree_14238cdd0.m_pElements);
    if (t.m_MaxAlloc == -1)
        return;

    s32 i = (t.m_nAlloc > 0) ? 0 : -1;
    while (i != -1)
    {
        if (static_cast<u32>(i) < t.m_nAlloc && i <= t.m_MaxAlloc)
        {
            Node* n = TreeLinks_140c91320(nullptr, i);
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

static FORCEINLINE void FreeTree_14238cdd0()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_14238cdd0.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (TreeLinks_140c91320(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140c91320(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_14238cdd0.m_pElements[i].m_pad));
        if (TreeLinks_140c91320(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_140c91320(nullptr, i)->m_Right;
            while (TreeLinks_140c91320(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_140c91320(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140c91320(nullptr, i)->m_Parent;
            while (TreeLinks_140c91320(nullptr, TreeLinks_140c91320(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140c91320(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    TreeClear_140C8DC60();
}

static FORCEINLINE void RotateLeft_Tree32(s32 elem)
{
    s32 right = TreeLinks_140c91320(nullptr, elem)->m_Right;
    g_Tree_14238cdd0.m_pElements[elem].m_Right = TreeLinks_140c91320(nullptr, right)->m_Left;
    if (TreeLinks_140c91320(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeLinks_140c91320(nullptr, right)->m_Left;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeLinks_140c91320(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(right * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_Tree_14238cdd0.m_Root)
    {
        if (TreeLinks_140c91320(nullptr, TreeLinks_140c91320(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_14238cdd0.m_pElements[TreeLinks_140c91320(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_14238cdd0.m_pElements[TreeLinks_140c91320(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_14238cdd0.m_Root = right;

    static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static FORCEINLINE void RotateRight_Tree32(s32 elem)
{
    s32 left = TreeLinks_140c91320(nullptr, elem)->m_Left;
    g_Tree_14238cdd0.m_pElements[elem].m_Left = TreeLinks_140c91320(nullptr, left)->m_Right;
    if (TreeLinks_140c91320(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_140c91320(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_140c91320(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_14238cdd0.m_Root)
    {
        if (TreeLinks_140c91320(nullptr, TreeLinks_140c91320(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_14238cdd0.m_pElements[TreeLinks_140c91320(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_14238cdd0.m_pElements[TreeLinks_140c91320(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_14238cdd0.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_14238cdd0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}
} // namespace AgW2iSrvRbTree32

extern "C" {

// @decomp va=0x140c7cf20 size=375 status=cleaned symbol=PurgeAndDeleteTree_140C7CF20
DECOMP_NOINLINE void PurgeAndDeleteTree_140C7CF20()
{
    FreeTree_14238cdd0();
}

// @decomp va=0x140c8dc60 size=171 status=cleaned symbol=TreeClear_140C8DC60
DECOMP_NOINLINE void TreeClear_140C8DC60()
{
    RemoveAll_Tree32();
}

// @decomp va=0x140c924d0 size=280 status=cleaned symbol=RotateLeft_140C924D0
DECOMP_NOINLINE void RotateLeft_140C924D0(TreeType*, s32 elem)
{
    RotateLeft_Tree32(elem);
}

// @decomp va=0x140c925f0 size=287 status=cleaned symbol=RotateRight_140C925F0
DECOMP_NOINLINE void RotateRight_140C925F0(TreeType*, s32 elem)
{
    RotateRight_Tree32(elem);
}

} // extern "C"
