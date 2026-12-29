// Miles audio: purges nodes and frees storage for a CUtlRBTree.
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
extern "C" Allocator* CreateGlobalMemAlloc();

using namespace UtlTree;
extern "C" RBNode<u16, 24>* TreeLinks_14105B150(CUtlRBTree<u16, 24>*, u16);
}
// @decomp va=0x14105aeb0 symbol=Miles_PurgeTree_14105AEB0 status=cleaned name=Miles_PurgeTree subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_PurgeTree_14105AEB0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_14105B150>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
