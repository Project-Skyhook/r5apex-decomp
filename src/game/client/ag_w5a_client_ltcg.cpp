// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine client entities: RB-tree left rotations and tree node/size
// traversal compiled with LTCG (214-280 B).
#include "tier1/utl_tree_rotation32.h"
#include <intrin.h>

namespace AgW5aLtcg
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

struct TreeSub98
{
    u8 m_pad00[0x1D9];
    u8 m_bFlag1D9; // +0x1D9
};

struct TreeNode
{
    u8         m_pad00[0x5C];
    s32        m_nSize5C;     // +0x5C
    u8         m_pad60[0x38];
    TreeSub98* m_pSub98;      // +0x98
    u8         m_padA0[0xC8];
    TreeNode*  m_pSibling168; // +0x168
    u8         m_pad170[0x28];
    TreeNode*  m_pParent198;  // +0x198
    TreeNode*  m_pChild1A0;   // +0x1A0
    u8         m_pad1A8[0x08];
    u16        m_wIdx1B0;     // +0x1B0
};

struct SizeTableEntry
{
    s32 m_nSize;
    s32 m_pad04;
};

struct SizeTableMgr
{
    u8              m_pad00[0x88];
    SizeTableEntry* m_pEntries88; // +0x88
};
} // namespace AgW5aLtcg

using namespace AgW5aLtcg;

extern "C"
{
    extern TreeType32    g_TreeA_1422d3b38;
    extern TreeType32    g_TreeB_1422c8cf8;
    extern SizeTableMgr* g_SizeTableMgr_14d4e6d50;
}

static DECOMP_NOINLINE Node32* TreeALinks_140711E40(TreeType32*, s32 index);
static DECOMP_NOINLINE Node32* TreeBLinks_1407121A0(TreeType32*, s32 index);

static FORCEINLINE void RotateLeft_TreeA(s32 elem)
{
    s32 right = TreeALinks_140711E40(nullptr, elem)->m_Right;
    g_TreeA_1422d3b38.m_pElements[elem].m_Right = TreeALinks_140711E40(nullptr, right)->m_Left;
    if (TreeALinks_140711E40(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeALinks_140711E40(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeA_1422d3b38).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeALinks_140711E40(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeA_1422d3b38).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_TreeA_1422d3b38.m_Root)
    {
        if (TreeALinks_140711E40(nullptr, TreeALinks_140711E40(nullptr, elem)->m_Parent)->m_Left == elem)
            g_TreeA_1422d3b38.m_pElements[TreeALinks_140711E40(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_TreeA_1422d3b38.m_pElements[TreeALinks_140711E40(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_TreeA_1422d3b38.m_Root = right;

    static_cast<volatile TreeType32&>(g_TreeA_1422d3b38).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node32* base = static_cast<volatile TreeType32&>(g_TreeA_1422d3b38).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static DECOMP_NOINLINE Node32* TreeALinks_140711E40(TreeType32*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node32*>(&nil) : &g_TreeA_1422d3b38.m_pElements[index];
}

static FORCEINLINE void RotateLeft_TreeB(s32 elem)
{
    s32 right = TreeBLinks_1407121A0(nullptr, elem)->m_Right;
    g_TreeB_1422c8cf8.m_pElements[elem].m_Right = TreeBLinks_1407121A0(nullptr, right)->m_Left;
    if (TreeBLinks_1407121A0(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeBLinks_1407121A0(nullptr, right)->m_Left;
        reinterpret_cast<Node32*>(child * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeB_1422c8cf8).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeBLinks_1407121A0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node32*>(right * sizeof(Node32) +
            reinterpret_cast<u64>(static_cast<volatile TreeType32&>(g_TreeB_1422c8cf8).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_TreeB_1422c8cf8.m_Root)
    {
        if (TreeBLinks_1407121A0(nullptr, TreeBLinks_1407121A0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_TreeB_1422c8cf8.m_pElements[TreeBLinks_1407121A0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_TreeB_1422c8cf8.m_pElements[TreeBLinks_1407121A0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_TreeB_1422c8cf8.m_Root = right;

    static_cast<volatile TreeType32&>(g_TreeB_1422c8cf8).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node32* base = static_cast<volatile TreeType32&>(g_TreeB_1422c8cf8).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node32) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static DECOMP_NOINLINE Node32* TreeBLinks_1407121A0(TreeType32*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node32*>(&nil) : &g_TreeB_1422c8cf8.m_pElements[index];
}

// @decomp va=0x140714780 symbol=RotateLeft_140714780 status=cleaned name=sub_140714780 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140714780(TreeType32*, s32 elem)
{
    RotateLeft_TreeA(elem);
}

// @decomp va=0x140714e40 symbol=RotateLeft_140714E40 status=cleaned name=sub_140714e40 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140714E40(TreeType32*, s32 elem)
{
    RotateLeft_TreeB(elem);
}

// @decomp va=0x14072fc60 symbol=Tree_CountNodesAndSize_14072FC60 status=cleaned name=sub_14072fc60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_CountNodesAndSize_14072FC60(TreeNode* root, s32* outCount, s32* outSize)
{
    *outCount = 0;
    *outSize = 0;
    TreeNode* cur = root;
    while (cur)
    {
        ++(*outCount);
        s32 sz;
        if (cur->m_pSub98 && cur->m_pSub98->m_bFlag1D9)
            sz = (cur->m_wIdx1B0 != 0xFFFFu) ? g_SizeTableMgr_14d4e6d50->m_pEntries88[cur->m_wIdx1B0].m_nSize : 0;
        else
            sz = cur->m_nSize5C;
        *outSize += sz;
        TreeNode* child = cur->m_pChild1A0;
        s32 numKids = 0;
        for (TreeNode* k = child; k; k = k->m_pSibling168)
            ++numKids;
        if (numKids != 0)
        {
            cur = child;
            continue;
        }
        while (cur)
        {
            if (cur->m_pSibling168)
            {
                cur = cur->m_pSibling168;
                break;
            }
            cur = cur->m_pParent198;
        }
    }
}
