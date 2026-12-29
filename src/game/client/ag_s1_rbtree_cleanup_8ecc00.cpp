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

extern "C" TreeType g_Tree_142323380;
extern "C" void TreeClear_1408FE960();
static DECOMP_NOINLINE Node* TreeLinks_140901340(TreeType*, s32 index);

static FORCEINLINE void FreeTree_142323380()
{
    constexpr s32 invalid = -1;
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&g_Tree_142323380.m_Root);
    s32 i = static_cast<s32>(rootAndCount);
    while (TreeLinks_140901340(nullptr, i)->m_Left != invalid)
        i = TreeLinks_140901340(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { s32 index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(g_Tree_142323380.m_pElements[i].m_pad));
        if (TreeLinks_140901340(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_140901340(nullptr, i)->m_Right;
            while (TreeLinks_140901340(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_140901340(nullptr, next.index)->m_Left;
        }
        else
        {
            s32 parent = TreeLinks_140901340(nullptr, i)->m_Parent;
            while (TreeLinks_140901340(nullptr, TreeLinks_140901340(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140901340(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    TreeClear_1408FE960();
}

static DECOMP_NOINLINE Node* TreeLinks_140901340(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    return (index == -1) ? reinterpret_cast<Node*>(&nil) : &g_Tree_142323380.m_pElements[index];
}
}

// @decomp va=0x1408ecc00 symbol=PurgeAndDeleteTree_1408ECC00 status=cleaned name=CUtlRBTree::PurgeAndDeleteElements_1408ECC00 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeAndDeleteTree_1408ECC00()
{
    FreeTree_142323380();
}
