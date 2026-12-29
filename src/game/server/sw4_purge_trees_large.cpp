// Server purge server tree.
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
extern RBNode<u16, 12>* Links_140E7E3D0(CUtlRBTree<u16, 12>*, u16);
extern RBNode<u16, 24>* Links_140E7DD00(CUtlRBTree<u16, 24>*, u16);
}
extern UtlTree::CUtlRBTree<u16, 24> tree_1427BCB20;

// @decomp va=0x140e5ba90 symbol=PurgeServerTree_140E5BA90 status=cleaned name=PurgeServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeServerTree_140E5BA90()
{
    auto tree = &tree_1427BCB20;
    RemoveAll<u16, u16, 24, Links_140E7DD00>(tree);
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

// @decomp va=0x140e5bc70 symbol=PurgeServerTree_140E5BC70 status=cleaned name=PurgeServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeServerTree_140E5BC70(CUtlRBTree<u16, 12>* tree)
{
    RemoveAll<u16, u16, 12, Links_140E7E3D0>(tree);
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
