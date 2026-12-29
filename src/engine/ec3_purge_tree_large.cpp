// Source Engine engine: PurgeTree implementation.
#include "tier1/utl_tree_clear.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

using namespace UtlTree;
extern "C" RBNode<u16, 76>* Links_1402A6900(CUtlRBTree<u16, 76>*, u16);
}

// @decomp va=0x1402a6630 symbol=PurgeTree_1402A6630 status=cleaned name=PurgeTree subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_1402A6630(CUtlRBTree<u16, 76>* tree)
{
    RemoveAll<u16, u16, 76, Links_1402A6900>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
