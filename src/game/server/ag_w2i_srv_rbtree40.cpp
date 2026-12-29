// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Server and world: 32-bit CUtlRBTree (stride 0x28) purge and clear routines.
#include "tier1/utl_tree_free_values.h"
#include <intrin.h>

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
