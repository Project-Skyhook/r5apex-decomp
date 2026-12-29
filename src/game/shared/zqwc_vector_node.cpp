// Weapons and combat: allocates and initializes a vector tree node, growing pool storage when empty.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

extern "C" void* ResizeStorage_140461330(void*, size_t);
extern "C" const void* g_Vector2DTable_141491C58[];

struct VectorBuffer
{
    const void** table;
    void* memory;
    s64 capacity;
    s64 growth;
    s32 size;

    FORCEINLINE void Initialize()
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
        table = g_Vector2DTable_141491C58;
    }
};

struct Node
{
    u16 left, right, parent, color;
    u64 data[4];
    VectorBuffer buffers[4];

};
struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 1;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        Node* old = memory;
        size_t bytes = count * sizeof(Node);
        capacity = count;
        if (old)
            memory = static_cast<Node*>(ResizeStorage_140461330(old, bytes));
        else
        {
            Allocator* allocator = g_MemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                g_MemAlloc_14D40B538 = allocator;
            }
            s64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(allocator)));
            auto* dispatch = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
            memory = static_cast<Node*>(dispatch->methods->Allocate(allocator, bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x1409c4fa0 symbol=AllocateVectorNode_1409C4FA0 status=cleaned name=AllocateVectorNode subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 AllocateVectorNode_1409C4FA0(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    const size_t offset = size_t(index) * sizeof(Node);
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = tree->memory[index];
    *reinterpret_cast<u64*>(storage + offset + 8) = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    node.buffers[0].Initialize();
    node.buffers[1].Initialize();
    node.buffers[2].Initialize();
    node.buffers[3].Initialize();
    tree->nodes = tree->memory;
    return index;
}


