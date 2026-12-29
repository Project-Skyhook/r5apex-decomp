// @decomp-flags /d2SSAOptimizer-
// Source Engine rtech: MaterialTables_Destroy implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template <class Index>
struct Tree
{
    void* compare;
    void* nodes;
    size_t capacity;
    ptrdiff_t growth;
    Index root;
    Index count;
    Index freeHead;
    Index last;
};

struct MaterialTables
{
    Tree<u16> compact;
    byte pad28[8];
    Tree<int> full;
    byte pad60[8];
    byte mutex[0x30];
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void TreeRemoveAll_1403B2800(Tree<int>*);
extern "C" void TreeRemoveAll_1403B2740(Tree<u16>*);

template<class Index>
FORCEINLINE void Purge(Tree<Index>& tree)
{
    if (tree.growth >= 0)
    {
        void* nodes = tree.nodes;
        if (nodes)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                nodes = tree.nodes;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, nodes);
            tree.nodes = nullptr;
        }
        tree.capacity = 0;
    }
}
}

// @decomp va=0x1403bb310 symbol=MaterialTables_Destroy_1403BB310 status=cleaned name=MaterialTables_Destroy subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MaterialTables_Destroy_1403BB310(MaterialTables* tables)
{
    DeleteCriticalSection(tables->mutex);
    TreeRemoveAll_1403B2800(&tables->full);
    tables->full.freeHead = -1;
    Purge(tables->full);
    tables->full.last = -1;
    Purge(tables->full);

    TreeRemoveAll_1403B2740(&tables->compact);
    tables->compact.freeHead = 0xffff;
    Purge(tables->compact);
    tables->compact.last = 0xffff;
    Purge(tables->compact);
}
