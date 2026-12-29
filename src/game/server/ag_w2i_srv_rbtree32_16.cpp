// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Server and world: 16-bit CUtlRBTree (stride 0x20) rotations.
#include "tier0/platform.h"
#include <intrin.h>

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
