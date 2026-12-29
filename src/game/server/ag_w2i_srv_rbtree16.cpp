// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Server and world: 16-bit CUtlRBTree node rotations (strides 0x30 and 0x18).
#include "tier0/platform.h"
#include <intrin.h>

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
