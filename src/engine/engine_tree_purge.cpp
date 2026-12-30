// @decomp-flags /favor:INTEL64
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include "tier1/utl_tree_clear.h"
#include "tier0/memalloc.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 72>;
extern "C" UtlTree::RBNode<u16, 72>* Links_14026BF70(Tree*, u16);
extern "C" void Release_140269150(void*);
}

// @decomp va=0x14026a100 symbol=EngineTree_PurgeValues status=cleaned name=EngineTree_PurgeValues subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineTree_PurgeValues(Tree* tree)
{
    UtlTree::ClearTreeValues<72, 0>(tree, Links_14026BF70, Release_140269150);
    tree->m_FirstFree = 0xffff;

    s64 growSize;
    std::memcpy(&growSize, tree->m_pad14 + 4, sizeof(growSize));
    if (growSize >= 0)
    {
        u64 treeValue;
        _addcarry_u64(0, reinterpret_cast<u64>(tree), 0, &treeValue);
        tree = reinterpret_cast<Tree*>(treeValue);
        if (tree->m_pElements)
        {
            MemAlloc_Get()->FreeImpl(tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        const s64 zero = 0;
        std::memcpy(&tree->m_nNumAllocated, &zero, sizeof(zero));
    }
    tree->m_LastAlloc = 0xffff;
}
