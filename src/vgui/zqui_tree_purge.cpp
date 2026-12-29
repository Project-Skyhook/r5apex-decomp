// VGui: purges nodes and frees storage of a VGui CUtlRBTree.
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
extern "C" RBNode<u16, 12>* RBTree_Links_140481fc0(CUtlRBTree<u16, 12>*, u16);
}
// @decomp va=0x1404812b0 symbol=PurgeVGuiTree_1404812B0 status=cleaned name=PurgeVGuiTree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeVGuiTree_1404812B0(CUtlRBTree<u16, 12>* tree)
{
    RemoveAll<u16, u16, 12, RBTree_Links_140481fc0>(tree);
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
