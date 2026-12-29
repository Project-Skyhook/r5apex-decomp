#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
struct Records
{
    void* entries;
    s64 capacity, grow;
    int count;
};
struct Key
{
    void* entity;
    Records* records;
};
struct Handler
{
    byte pad[0x40];
    Tree records;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" void** g_Handlers_14279F208;
extern "C" int g_HandlerCount_14279F220;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void* Move_14119E100(void*, const void*, size_t);
extern "C" Node* TreeLinks_140C8E7D0(Tree*, u16);
extern "C" void PurgeTree_140C7C550(Tree*);
constexpr u16 Invalid = 0xffff;

static FORCEINLINE u16 Leftmost(Tree* tree, u16 index)
{
    while (TreeLinks_140C8E7D0(tree, index)->m_Left != Invalid)
        index = TreeLinks_140C8E7D0(tree, index)->m_Left;
    return index;
}

static FORCEINLINE u16 Next(Tree* tree, u16 index)
{
    if (TreeLinks_140C8E7D0(tree, index)->m_Right != Invalid)
        return Leftmost(tree, TreeLinks_140C8E7D0(tree, index)->m_Right);
    u16 parent = TreeLinks_140C8E7D0(tree, index)->m_Parent;
    while (TreeLinks_140C8E7D0(tree, TreeLinks_140C8E7D0(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == Invalid)
            break;
        parent = TreeLinks_140C8E7D0(tree, index)->m_Parent;
    }
    return parent;
}

static FORCEINLINE void Purge(Records* records)
{
    auto* entries = records->entries;
    if (entries)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            entries = records->entries;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, entries);
        records->entries = nullptr;
    }
    records->capacity = 0;
}
}

// @decomp va=0x140bd4aa0 symbol=ClearPhysicsRestore_140BD4AA0 status=cleaned name=ClearPhysicsRestore::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE void ClearPhysicsRestore_140BD4AA0(Handler* self)
{
    Tree* tree = &self->records;
    for (u16 index = Leftmost(tree, tree->m_Root); index != Invalid; index = Next(tree, index))
    {
        Records* records = reinterpret_cast<Key*>(tree->m_pElements[index].m_pad)->records;
        if (records)
        {
            records->count = 0;
            if (records->grow >= 0)
            {
                Purge(records);
                _ReadBarrier();
                if (records->grow >= 0)
                    Purge(records);
            }
            Delete_14117FCF0(records, sizeof(Records));
        }
    }
    PurgeTree_140C7C550(tree);
    void* own = self ? reinterpret_cast<byte*>(self) + 0x10 : nullptr;
    int count = g_HandlerCount_14279F220;
    if (count <= 0)
        return;
    int index = 0;
    void** handlers = g_Handlers_14279F208;
    u64 offset = 0;
    do
    {
        if (*reinterpret_cast<void**>(offset + reinterpret_cast<byte*>(handlers)) == own)
            goto found;
        ++index;
        offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset + 8));
    } while (index < count);
    return;
found:
    if (index == -1)
        return;
    const s64 remaining = count - index - 1;
    if (remaining > 0)
    {
        s64 next = s64(index + 1);
        Move_14119E100(handlers + index, handlers + next, sizeof(void*) * remaining);
    }
    --g_HandlerCount_14279F220;
}
