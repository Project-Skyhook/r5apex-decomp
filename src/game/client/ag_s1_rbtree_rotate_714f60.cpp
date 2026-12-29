// Client entities: CUtlRBTree right-rotation routine.
// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier1/utl_tree_rotation32.h"
#include <intrin.h>

namespace
{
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

extern "C" TreeType g_Tree_1422C8CF0;
static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index);

static FORCEINLINE void RotateRight_Tree(s32 elem)
{
    s32 left = TreeLinks_1407121A0(nullptr, elem)->m_Left;
    g_Tree_1422C8CF0.m_pElements[elem].m_Left = TreeLinks_1407121A0(nullptr, left)->m_Right;
    if (TreeLinks_1407121A0(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_1407121A0(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_1407121A0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_1422C8CF0.m_Root)
    {
        if (TreeLinks_1407121A0(nullptr, TreeLinks_1407121A0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_1422C8CF0.m_pElements[TreeLinks_1407121A0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_1422C8CF0.m_pElements[TreeLinks_1407121A0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_1422C8CF0.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_1422C8CF0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}

static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422C8CF0.m_pElements[index];
}
}

// @decomp va=0x140714f60 symbol=RotateRight_140714F60 status=cleaned name=CUtlRBTree::RotateRight_140714F60 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140714F60(TreeType*, s32 elem)
{
    RotateRight_Tree(elem);
}
