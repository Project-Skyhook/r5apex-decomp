// Engine core: purges a 16-bit indexed engine tree.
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
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

using namespace UtlTree;
extern "C" RBNode<u16, 16>* Links_1402244B0(CUtlRBTree<u16, 16>*, u16);
}

// @decomp va=0x140223880 symbol=PurgeTree_140223880 status=cleaned name=PurgeEngineTree16 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_140223880(CUtlRBTree<u16, 16>* tree)
{
    RemoveAll<u16, u16, 16, Links_1402244B0>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            auto *allocator = g_pMemAlloc_14D40B538;
            auto *data = tree->m_pElements;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                data = tree->m_pElements;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
