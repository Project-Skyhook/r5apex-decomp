// Source Engine networksystem: clears network binding red-black tree entries.
#include "tier1/utl_tree_clear.h"

namespace NetworkBindings
{
using namespace UtlTree;
using Tree = CUtlRBTree<u16, 24>;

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

struct Target
{
    void (**vtable)(Target*, u16);
};

struct Binding
{
    Target* target;
    u16 index;
};

extern "C" RBNode<u16, 24>* TreeLinks_1402CE040(Tree*, u16);
}
using namespace NetworkBindings;

// @decomp va=0x1402c3f20 symbol=NetworkBindings_Clear_1402C3F20 status=cleaned name=NetworkBindings_Clear subsys=network
extern "C" DECOMP_NOINLINE void NetworkBindings_Clear_1402C3F20(Tree* tree)
{
    for (unsigned i = 0; i < tree->m_NumElements; ++i)
    {
        auto& binding = *reinterpret_cast<Binding*>(tree->m_pElements[u16(i)].m_pad);
        binding.target->vtable[115](binding.target, binding.index);
    }

    RemoveAll<u16, u16, 24, TreeLinks_1402CE040>(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
    storage->Purge();
}
