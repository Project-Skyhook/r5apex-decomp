// Client entities: CUtlRBTree value-cleanup and clear routines.
// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier1/utl_tree_free_values.h"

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

extern "C" TreeType g_Tree_1422D3B30;
extern "C" void TreeClear_14070F210();
static DECOMP_NOINLINE Node* TreeLinks_140711E40(TreeType*, s32 index);

template<bool LoadRootPair>
static FORCEINLINE void FreeTree_1422D3B30()
{
    constexpr s32 invalid = -1;
    s32 i = LoadRootPair
        ? static_cast<s32>(*reinterpret_cast<volatile u64*>(&g_Tree_1422D3B30.m_Root))
        : g_Tree_1422D3B30.m_Root;
    while (TreeLinks_140711E40(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140711E40(nullptr, i)->m_Left;

    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_1422D3B30.m_pElements[i].m_pad));
        if (TreeLinks_140711E40(nullptr, i)->m_Right != invalid)
        {
            i = TreeLinks_140711E40(nullptr, i)->m_Right;
            while (TreeLinks_140711E40(nullptr, i)->m_Left != invalid)
                i = TreeLinks_140711E40(nullptr, i)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140711E40(nullptr, i)->m_Parent;
            while (TreeLinks_140711E40(nullptr, TreeLinks_140711E40(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140711E40(nullptr, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070F210();
}

static DECOMP_NOINLINE Node* TreeLinks_140711E40(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422D3B30.m_pElements[index];
}
}

// @decomp va=0x14070d540 symbol=PurgeAndDeleteTree_14070D540 status=cleaned name=CUtlRBTree::PurgeAndDeleteElements_14070D540 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14070D540()
{
    FreeTree_1422D3B30<false>();
}
