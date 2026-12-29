// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine particles: 16-bit CUtlRBTree node rotations.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4lRbTreeLtcg
{
struct Node24
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x10];
}; // 0x18

struct Tree16
{
    u8      m_pad00[0x08];
    Node24* m_pElements; // +0x08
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
} // namespace AgW4lRbTreeLtcg

using namespace AgW4lRbTreeLtcg;

extern "C"
{
    extern Tree16 g_Tree_142384ba0;
}

namespace AgW4lRbTreeLtcg
{
static DECOMP_NOINLINE Node24* TreeLinks_140BCA810(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node24*>(&nil) : &g_Tree_142384ba0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_140BCA810(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140BCA810(nullptr, right)->m_Left;
    g_Tree_142384ba0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140BCA810(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCA810(nullptr, right)->m_Left;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCA810(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(right * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142384ba0.m_Root)
    {
        if (TreeLinks_140BCA810(nullptr, TreeLinks_140BCA810(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142384ba0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_140BCA810(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140BCA810(nullptr, left)->m_Right;
    g_Tree_142384ba0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140BCA810(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCA810(nullptr, left)->m_Right;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCA810(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(left * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142384ba0.m_Root)
    {
        if (TreeLinks_140BCA810(nullptr, TreeLinks_140BCA810(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_142384ba0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW4lRbTreeLtcg

// @decomp va=0x140bcb390 symbol=RbRotateLeft_140BCB390 status=cleaned name=sub_140bcb390 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateLeft_140BCB390(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140bcb4e0 symbol=RbRotateRight_140BCB4E0 status=cleaned name=sub_140bcb4e0 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateRight_140BCB4E0(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
