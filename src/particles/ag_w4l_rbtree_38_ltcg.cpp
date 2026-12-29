// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine particles: 16-bit CUtlRBTree node rotations (stride 0x38).
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4lRbTree38
{
struct Node56
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x30];
};

struct Tree16
{
    u8      m_pad00[0x08];
    Node56* m_pElements; // +0x08
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20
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
} // namespace AgW4lRbTree38

using namespace AgW4lRbTree38;

extern "C" Tree16 g_Tree_14234c0b0;

namespace AgW4lRbTree38
{
static DECOMP_NOINLINE Node56* TreeLinks_140BCAAE0(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node56*>(&nil) : &g_Tree_14234c0b0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_140BCAAE0(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140BCAAE0(nullptr, right)->m_Left;
    g_Tree_14234c0b0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140BCAAE0(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCAAE0(nullptr, right)->m_Left;
        reinterpret_cast<Node56*>(child * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCAAE0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node56*>(right * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_14234c0b0.m_Root)
    {
        if (TreeLinks_140BCAAE0(nullptr, TreeLinks_140BCAAE0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_14234c0b0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node56* base = static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node56) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_140BCAAE0(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140BCAAE0(nullptr, left)->m_Right;
    g_Tree_14234c0b0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140BCAAE0(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCAAE0(nullptr, left)->m_Right;
        reinterpret_cast<Node56*>(child * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCAAE0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node56*>(left * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_14234c0b0.m_Root)
    {
        if (TreeLinks_140BCAAE0(nullptr, TreeLinks_140BCAAE0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_14234c0b0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node56* base = static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node56) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW4lRbTree38

// @decomp va=0x140bcb630 symbol=RbRotateLeft_140BCB630 status=cleaned name=sub_140bcb630 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateLeft_140BCB630(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140bcb770 symbol=RbRotateRight_140BCB770 status=cleaned name=sub_140bcb770 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateRight_140BCB770(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
