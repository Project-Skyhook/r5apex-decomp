// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine client entities: CUtlRBTree 32-bit left rotation routine (280 B).
#include "tier1/utl_tree_rotation32.h"
#include <intrin.h>

namespace
{
using TreeType32 = UtlTree::CUtlRBTree<s32, 32>;
using Node32 = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

extern "C" TreeType32 g_Tree_142323380;

static DECOMP_NOINLINE Node32* TreeLinks_140901340(TreeType32*, s32 index);

static FORCEINLINE void RotateLeft_Tree32(s32 elem)
{
    s32 right = TreeLinks_140901340(nullptr, elem)->m_Right;
    g_Tree_142323380.m_pElements[elem].m_Right = TreeLinks_140901340(nullptr, right)->m_Left;
    if (TreeLinks_140901340(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeLinks_140901340(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeLinks_140901340(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_Tree_142323380.m_Root)
    {
        if (TreeLinks_140901340(nullptr, TreeLinks_140901340(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142323380.m_pElements[TreeLinks_140901340(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142323380.m_pElements[TreeLinks_140901340(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142323380.m_Root = right;

    static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node32* base = static_cast<volatile TreeType32&>(g_Tree_142323380).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static DECOMP_NOINLINE Node32* TreeLinks_140901340(TreeType32*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node32*>(&nil) : &g_Tree_142323380.m_pElements[index];
}
} // namespace

// @decomp va=0x140903100 symbol=RotateLeft_140903100 status=cleaned name=CUtlRBTree::RotateLeft_140903100 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140903100(TreeType32*, s32 elem)
{
    RotateLeft_Tree32(elem);
}
