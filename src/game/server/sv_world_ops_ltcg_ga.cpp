// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utl_tree_free_values.h"

// --- Merged from sv_world_ops_ltcg_ga.cpp ---
namespace ag_u0 {
// Server and world: 16-bit CUtlRBTree node rotations (strides 0x30 and 0x18).

namespace AgW2iSrvRbTree16
{
struct Node48
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x28];
}; // size 0x30

struct Tree48
{
    u8      m_pad00[0x08];
    Node48* m_pElements; // +0x08 (0x14238f198)
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20 (0x14238f1b0)
};

struct Node24
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x10];
}; // size 0x18

struct Tree24
{
    u8      m_pad00[0x08];
    Node24* m_pElements; // +0x08 (0x142391238)
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20 (0x142391250)
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW2iSrvRbTree16

using namespace AgW2iSrvRbTree16;

extern "C"
{
    extern Tree48 g_Tree_14238f190; // 0x14238f198
    extern Tree24 g_Tree_142391230; // 0x142391238
}

namespace AgW2iSrvRbTree16
{
static DECOMP_NOINLINE Node48* TreeLinks_140c8e730(Tree48*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node48*>(&nil) : &g_Tree_14238f190.m_pElements[index];
}

static DECOMP_NOINLINE Node24* TreeLinks_140c915a0(Tree24*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node24*>(&nil) : &g_Tree_142391230.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree48(u16 elem)
{
    u16 right = TreeLinks_140c8e730(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140c8e730(nullptr, right)->m_Left;
    g_Tree_14238f190.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140c8e730(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140c8e730(nullptr, right)->m_Left;
        reinterpret_cast<Node48*>(child * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140c8e730(nullptr, elem)->m_Parent;
        reinterpret_cast<Node48*>(right * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_14238f190.m_Root)
    {
        if (TreeLinks_140c8e730(nullptr, TreeLinks_140c8e730(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_14238f190.m_pElements[TreeLinks_140c8e730(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_14238f190.m_pElements[TreeLinks_140c8e730(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_14238f190.m_Root = right;

    static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node48* base = static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node48) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree48(u16 elem)
{
    u16 left = TreeLinks_140c8e730(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140c8e730(nullptr, left)->m_Right;
    g_Tree_14238f190.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140c8e730(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140c8e730(nullptr, left)->m_Right;
        reinterpret_cast<Node48*>(child * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140c8e730(nullptr, elem)->m_Parent;
        reinterpret_cast<Node48*>(left * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_14238f190.m_Root)
    {
        if (TreeLinks_140c8e730(nullptr, TreeLinks_140c8e730(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_14238f190.m_pElements[TreeLinks_140c8e730(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_14238f190.m_pElements[TreeLinks_140c8e730(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_14238f190.m_Root = left;

    static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node48* base = static_cast<volatile Tree48&>(g_Tree_14238f190).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node48) + reinterpret_cast<u64>(base) + 4) = left;
    }
}

static FORCEINLINE void RotateLeft_Tree24(u16 elem)
{
    u16 right = TreeLinks_140c915a0(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140c915a0(nullptr, right)->m_Left;
    g_Tree_142391230.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140c915a0(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140c915a0(nullptr, right)->m_Left;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140c915a0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(right * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142391230.m_Root)
    {
        if (TreeLinks_140c915a0(nullptr, TreeLinks_140c915a0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142391230.m_pElements[TreeLinks_140c915a0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142391230.m_pElements[TreeLinks_140c915a0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142391230.m_Root = right;

    static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree24(u16 elem)
{
    u16 left = TreeLinks_140c915a0(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140c915a0(nullptr, left)->m_Right;
    g_Tree_142391230.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140c915a0(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140c915a0(nullptr, left)->m_Right;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140c915a0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(left * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142391230.m_Root)
    {
        if (TreeLinks_140c915a0(nullptr, TreeLinks_140c915a0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_142391230.m_pElements[TreeLinks_140c915a0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_142391230.m_pElements[TreeLinks_140c915a0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_142391230.m_Root = left;

    static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree24&>(g_Tree_142391230).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW2iSrvRbTree16

extern "C" {

// @decomp va=0x140c91640 size=329 status=cleaned symbol=RbRotateLeft_140C91640
DECOMP_NOINLINE void RbRotateLeft_140C91640(Tree48*, u16 elem)
{
    RotateLeft_Tree48(elem);
}

// @decomp va=0x140c91790 size=330 status=cleaned symbol=RbRotateRight_140C91790
DECOMP_NOINLINE void RbRotateRight_140C91790(Tree48*, u16 elem)
{
    RotateRight_Tree48(elem);
}

// @decomp va=0x140c92710 size=321 status=cleaned symbol=RbRotateLeft_140C92710
DECOMP_NOINLINE void RbRotateLeft_140C92710(Tree24*, u16 elem)
{
    RotateLeft_Tree24(elem);
}

// @decomp va=0x140c92860 size=321 status=cleaned symbol=RbRotateRight_140C92860
DECOMP_NOINLINE void RbRotateRight_140C92860(Tree24*, u16 elem)
{
    RotateRight_Tree24(elem);
}

} // extern "C"
} // namespace ag_u0

// --- Merged from sv_world_ops_ltcg_ga_2.cpp ---
namespace ag_u1 {
// Server and world: 32-bit CUtlRBTree (stride 0x20) purge, clear, and rotations.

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
} // namespace ag_u1

// --- Merged from sv_world_ops_ltcg_ga_3.cpp ---
namespace ag_u2 {
// Server and world: 16-bit CUtlRBTree (stride 0x20) rotations.

namespace AgW2iSrvRbTree32_16
{
struct Node32
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x18];
}; // size 0x20

struct Tree16
{
    u8      m_pad00[0x08];
    Node32* m_pElements; // +0x08 (0x1423a3748)
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20 (0x1423a3760)
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW2iSrvRbTree32_16

using namespace AgW2iSrvRbTree32_16;

extern "C" Tree16 g_Tree_1423a3740; // m_pElements at 0x1423a3748

namespace AgW2iSrvRbTree32_16
{
static DECOMP_NOINLINE Node32* TreeLinks_140d28390(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node32*>(&nil) : &g_Tree_1423a3740.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree32_16(u16 elem)
{
    u16 right = TreeLinks_140d28390(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140d28390(nullptr, right)->m_Left;
    g_Tree_1423a3740.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140d28390(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140d28390(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140d28390(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_1423a3740.m_Root)
    {
        if (TreeLinks_140d28390(nullptr, TreeLinks_140d28390(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_1423a3740.m_pElements[TreeLinks_140d28390(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_1423a3740.m_pElements[TreeLinks_140d28390(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_1423a3740.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node32* base = static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree32_16(u16 elem)
{
    u16 left = TreeLinks_140d28390(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140d28390(nullptr, left)->m_Right;
    g_Tree_1423a3740.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140d28390(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140d28390(nullptr, left)->m_Right;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140d28390(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(left * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_1423a3740.m_Root)
    {
        if (TreeLinks_140d28390(nullptr, TreeLinks_140d28390(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_1423a3740.m_pElements[TreeLinks_140d28390(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_1423a3740.m_pElements[TreeLinks_140d28390(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_1423a3740.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node32* base = static_cast<volatile Tree16&>(g_Tree_1423a3740).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW2iSrvRbTree32_16

extern "C" {

// @decomp va=0x140d29230 size=315 status=cleaned symbol=RbRotateLeft_140D29230
DECOMP_NOINLINE void RbRotateLeft_140D29230(Tree16*, u16 elem)
{
    RotateLeft_Tree32_16(elem);
}

// @decomp va=0x140d29370 size=317 status=cleaned symbol=RbRotateRight_140D29370
DECOMP_NOINLINE void RbRotateRight_140D29370(Tree16*, u16 elem)
{
    RotateRight_Tree32_16(elem);
}

} // extern "C"
} // namespace ag_u2

// --- Merged from sv_world_ops_ltcg_ga_4.cpp ---
namespace ag_u3 {
// Server and world: 32-bit CUtlRBTree (stride 0x28) purge and clear routines.

namespace AgW2iSrvRbTree40
{
using namespace TreeValueCleanup;
using Node = UtlTree::RBNode<s32, 40>;
using TreeType = UtlTree::CUtlRBTree<s32, 40>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct RawTree40
{
    Node* m_pElements; // +0x00 (0x1427ba0d8)
    u32   m_nAlloc;    // +0x08 (0x1427ba0e0)
    u8    m_pad0C[0x0C];
    s32   m_Root;      // +0x18 (0x1427ba0f0)
    s32   m_Count;     // +0x1C (0x1427ba0f4)
    s32   m_FreeHead;  // +0x20 (0x1427ba0f8)
    s32   m_MaxAlloc;  // +0x24 (0x1427ba0fc)
};
} // namespace AgW2iSrvRbTree40

using namespace AgW2iSrvRbTree40;

extern "C"
{
    extern TreeType g_Tree_1427ba0d0; // m_pElements at 0x1427ba0d8
    extern void TreeClear_140E7CEC0();
}

namespace AgW2iSrvRbTree40
{
static DECOMP_NOINLINE Node* TreeLinks_140e7fad0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1427ba0d0.m_pElements[index];
}

static FORCEINLINE void FreeTree_1427ba0d0()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_1427ba0d0.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (TreeLinks_140e7fad0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140e7fad0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_1427ba0d0.m_pElements[i].m_pad));
        if (TreeLinks_140e7fad0(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_140e7fad0(nullptr, i)->m_Right;
            while (TreeLinks_140e7fad0(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_140e7fad0(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140e7fad0(nullptr, i)->m_Parent;
            while (TreeLinks_140e7fad0(nullptr, TreeLinks_140e7fad0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140e7fad0(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    TreeClear_140E7CEC0();
}
} // namespace AgW2iSrvRbTree40

extern "C" {

// @decomp va=0x140e5cb70 size=375 status=cleaned symbol=PurgeAndDeleteTree_140E5CB70
DECOMP_NOINLINE void PurgeAndDeleteTree_140E5CB70()
{
    FreeTree_1427ba0d0();
}

// @decomp va=0x140e7cec0 size=179 status=cleaned symbol=TreeClear_140E7CEC0
DECOMP_NOINLINE void TreeClear_140E7CEC0()
{
    RawTree40& t = *reinterpret_cast<RawTree40*>(&g_Tree_1427ba0d0.m_pElements);
    if (t.m_MaxAlloc == -1)
        return;

    s32 i = (t.m_nAlloc > 0) ? 0 : -1;
    while (i != -1)
    {
        if (static_cast<u32>(i) < t.m_nAlloc && i <= t.m_MaxAlloc)
        {
            Node* n = TreeLinks_140e7fad0(nullptr, i);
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

} // extern "C"
} // namespace ag_u3
