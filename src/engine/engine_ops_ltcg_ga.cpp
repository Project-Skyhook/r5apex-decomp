// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_free_values.h"
#include <intrin.h>

// --- Merged from engine_ops_ltcg_ga.cpp ---
namespace ag_u0 {
// Engine core: CUtlRBTree value-cleanup and clear routine.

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

extern "C" TreeType g_Tree_14173CB90;
extern "C" void TreeClear_14026B600();
static DECOMP_NOINLINE Node* TreeLinks_14026E7C0(TreeType*, s32 index);

static FORCEINLINE void FreeTree_14173CB90()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_14173CB90.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (TreeLinks_14026E7C0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_14026E7C0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_14173CB90.m_pElements[i].m_pad));
        if (TreeLinks_14026E7C0(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_14026E7C0(nullptr, i)->m_Right;
            while (TreeLinks_14026E7C0(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_14026E7C0(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_14026E7C0(nullptr, i)->m_Parent;
            while (TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_14026E7C0(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    TreeClear_14026B600();
}

static DECOMP_NOINLINE Node* TreeLinks_14026E7C0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_14173CB90.m_pElements[index];
}
}

// Frees all values stored in the engine RB-tree and clears tree links.
// @decomp va=0x14026a6f0 symbol=PurgeAndDeleteTree_14026A6F0 status=cleaned name=sub_14026a6f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14026A6F0()
{
    FreeTree_14173CB90();
}
} // namespace ag_u0
