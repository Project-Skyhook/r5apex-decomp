// Source Engine networksystem: NetworkTree_Purge implementation.
#include "tier1/utl_tree_clear.h"

namespace NetworkTreeStorage
{
using namespace UtlTree;
using Tree = CUtlRBTree<u16, 32>;

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct TreeOwner
{
    void* owner;
    Tree tree;
};

extern "C" RBNode<u16, 32>* TreeLinks_1402CE2B0(Tree*, u16);
}
using namespace NetworkTreeStorage;

// @decomp va=0x1402ce9d0 symbol=NetworkTree_Purge_1402CE9D0 status=cleaned name=NetworkTree_Purge subsys=network
extern "C" DECOMP_NOINLINE TreeOwner* NetworkTree_Purge_1402CE9D0(TreeOwner* self)
{
    Tree* tree = &self->tree;
    RemoveAll<u16, u16, 32, TreeLinks_1402CE2B0>(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
    storage->Purge();
    return self;
}
