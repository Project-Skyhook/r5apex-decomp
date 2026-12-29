// Client entities: CUtlRBTree value-cleanup and clear routine.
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

extern "C" TreeType g_Tree_1422C8CF0;
extern "C" void TreeClear_14070F8A0();
static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index);

static FORCEINLINE void FreeTree_1422C8CF0()
{
    constexpr s32 invalid = -1;
    s32 i = g_Tree_1422C8CF0.m_Root;
    while (TreeLinks_1407121A0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_1407121A0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_1422C8CF0.m_pElements[i].m_pad));
        if (TreeLinks_1407121A0(nullptr, i)->m_Right != invalid)
        {
            i = TreeLinks_1407121A0(nullptr, i)->m_Right;
            while (TreeLinks_1407121A0(nullptr, i)->m_Left != invalid)
                i = TreeLinks_1407121A0(nullptr, i)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_1407121A0(nullptr, i)->m_Parent;
            while (TreeLinks_1407121A0(nullptr, TreeLinks_1407121A0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_1407121A0(nullptr, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070F8A0();
}

static DECOMP_NOINLINE Node* TreeLinks_1407121A0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_1422C8CF0.m_pElements[index];
}
}

// @decomp va=0x14070f720 symbol=PurgeAndDeleteTree_14070F720 status=cleaned name=CUtlRBTree::PurgeAndDeleteElements_14070F720 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_14070F720()
{
    FreeTree_1422C8CF0();
}
