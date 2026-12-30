// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "entity_tree_clear.h"
#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
using TreeType = UtlTree::CUtlRBTree<u16, 48>;
using Node = UtlTree::RBNode<u16, 48>;
extern "C" TreeType g_Tree_14238F190;

struct Contents
{
    void* data;
    s64 capacity;
    s64 grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (data)
        {
            IMemAlloc* alloc = g_pMemAlloc_14D40B538;
            void* storage = data;
            if (!alloc)
            {
                alloc = CreateGlobalMemAlloc_140462930();
                storage = data;
                g_pMemAlloc_14D40B538 = alloc;
            }
            alloc->FreeImpl(storage);
            data = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Clear()
    {
        count = 0;
        if (grow >= 0)
        {
            Purge();
            _ReadWriteBarrier();
            if (grow >= 0)
                Purge();
        }
    }
};


struct DestroyContents
{
    FORCEINLINE void operator()(TreeType* tree, u16 index) const
    {
        auto* contents = reinterpret_cast<Contents*>(reinterpret_cast<byte*>(&tree->m_pElements[index]) + 0x10);
        contents->Clear();
    }
};

static DECOMP_NOINLINE Node* TreeLinks_140C8E730(TreeType*, u16 index)
{
    static ServerTree::InvalidLinks nil;
    if (index != 0xffff)
        return &g_Tree_14238F190.m_pElements[index];
    return reinterpret_cast<Node*>(&nil);
}

}

// @decomp va=0x140c7c290 size=385 symbol=TreeClear_140C7C290 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeClear_140C7C290()
{
    ServerTree::Clear<48, g_Tree_14238F190>(
        [](TreeType* tree, u16 i) { return TreeLinks_140C8E730(tree, i); },
        DestroyContents());
}
