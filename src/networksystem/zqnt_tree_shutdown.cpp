// Network: purges and shuts down cached network trees.
#include "tier1/utl_buffer_purge.h"

namespace
{
using Tree = ContainerPurge::Tree<u32>;
using LargeTree = ContainerPurge::Tree<u64>;

extern "C" void TreePurge_1403629A0(LargeTree*);
extern "C" void TreeFreeValues_140362D00(Tree*);
extern "C" void TreeFreeValues_140362AF0(Tree*);
extern "C" void TreeRemoveAll_140362FA0(Tree*);
extern "C" void TreeRemoveAll_140362F10(Tree*);

struct TreeEntry
{
    Tree tree;
    void* elements;
};

struct TreeCache
{
    TreeEntry first[192];
    TreeEntry second[40];
    LargeTree index;
};

extern "C" TreeCache g_TreeCache_1635942F0;

template<void (*Clear)(Tree*)>
static FORCEINLINE void PurgeTree(Tree& tree)
{
    Clear(&tree);
    tree.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree.memory);
    tree.lastAllocated = static_cast<u32>(-1);
}

template<void (*FreeValues)(Tree*), void (*Clear)(Tree*), size_t N>
static FORCEINLINE void DestroyTrees(TreeEntry (&entries)[N])
{
    TreeEntry* end = entries + N;
    for (size_t remaining = N; remaining;)
    {
        Tree& tree = (--end)->tree;
        --remaining;
        FreeValues(&tree);
        PurgeTree<Clear>(tree);
        PurgeTree<Clear>(tree);
        BufferCleanup::Purge(tree.memory);
    }
}
}

// @decomp va=0x14035fde0 symbol=ShutdownTreeCache_14035FDE0 status=cleaned name=ShutdownTreeCache subsys=network
extern "C" DECOMP_NOINLINE void ShutdownTreeCache_14035FDE0()
{
    auto& cache = g_TreeCache_1635942F0;
    TreePurge_1403629A0(&cache.index);
    BufferCleanup::Purge(cache.index.memory);
    DestroyTrees<TreeFreeValues_140362D00, TreeRemoveAll_140362FA0>(cache.second);
    DestroyTrees<TreeFreeValues_140362AF0, TreeRemoveAll_140362F10>(cache.first);
}

