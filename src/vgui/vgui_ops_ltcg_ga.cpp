// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// VGUI RB-tree value cleanup and rotation routines.
#include "tier1/utl_tree_free_values.h"
#include <intrin.h>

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

extern "C"
{
    extern TreeType g_Tree_141F0B0D0;
    void GlobalListC_RemoveAll_vc();
}

static DECOMP_NOINLINE Node* Tree32_Links_53C220(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_141F0B0D0.m_pElements[index];
}

static FORCEINLINE void FreeTree_141F0B0D8()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_141F0B0D0.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (Tree32_Links_53C220(nullptr, i)->m_Left != invalid)
        i = Tree32_Links_53C220(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_141F0B0D0.m_pElements[i].m_pad));
        if (Tree32_Links_53C220(nullptr, i)->m_Right != invalid)
        {
            next.index = Tree32_Links_53C220(nullptr, i)->m_Right;
            while (Tree32_Links_53C220(nullptr, next.index)->m_Left != invalid)
                next.index = Tree32_Links_53C220(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = Tree32_Links_53C220(nullptr, i)->m_Parent;
            while (Tree32_Links_53C220(nullptr, Tree32_Links_53C220(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = Tree32_Links_53C220(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    GlobalListC_RemoveAll_vc();
}

static FORCEINLINE void RotateLeft_Tree(s32 elem)
{
    s32 right = Tree32_Links_53C220(nullptr, elem)->m_Right;
    g_Tree_141F0B0D0.m_pElements[elem].m_Right = Tree32_Links_53C220(nullptr, right)->m_Left;
    if (Tree32_Links_53C220(nullptr, right)->m_Left != -1)
    {
        s32 child = Tree32_Links_53C220(nullptr, right)->m_Left;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = Tree32_Links_53C220(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(right * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_Tree_141F0B0D0.m_Root)
    {
        if (Tree32_Links_53C220(nullptr, Tree32_Links_53C220(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_141F0B0D0.m_pElements[Tree32_Links_53C220(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_141F0B0D0.m_pElements[Tree32_Links_53C220(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_141F0B0D0.m_Root = right;

    static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static FORCEINLINE void RotateRight_Tree(s32 elem)
{
    s32 left = Tree32_Links_53C220(nullptr, elem)->m_Left;
    g_Tree_141F0B0D0.m_pElements[elem].m_Left = Tree32_Links_53C220(nullptr, left)->m_Right;
    if (Tree32_Links_53C220(nullptr, left)->m_Right != -1)
    {
        s32 child = Tree32_Links_53C220(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = Tree32_Links_53C220(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_141F0B0D0.m_Root)
    {
        if (Tree32_Links_53C220(nullptr, Tree32_Links_53C220(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_141F0B0D0.m_pElements[Tree32_Links_53C220(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_141F0B0D0.m_pElements[Tree32_Links_53C220(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_141F0B0D0.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_141F0B0D0).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}
} // namespace

// @decomp va=0x14053bda0 size=375 symbol=PurgeAndDeleteTree_14053BDA0 status=cleaned name=sub_14053bda0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14053BDA0()
{
    FreeTree_141F0B0D8();
}

// @decomp va=0x14053c490 size=280 symbol=RotateLeft_14053C490 status=cleaned name=sub_14053c490 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_14053C490(TreeType*, s32 elem)
{
    RotateLeft_Tree(elem);
}

// @decomp va=0x14053c5b0 size=287 symbol=RotateRight_14053C5B0 status=cleaned name=sub_14053c5b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_14053C5B0(TreeType*, s32 elem)
{
    RotateRight_Tree(elem);
}
