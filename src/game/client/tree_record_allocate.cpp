// @decomp-flags /Ob1 /GA
// @decomp-ltcg

#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"

namespace
{
struct Node
{
    u16 left, right, parent, color;
    u64 key;
    void* value;
    int id;
    bool active;
    byte reserved[43];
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
        capacity = count;
        if (memory)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_pMemAlloc_14D40B538->ReallocImpl(memory, capacity * sizeof(Node)));
        }
        else
        {
            size_t bytes = count * sizeof(Node);
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_pMemAlloc_14D40B538->AllocImpl(bytes));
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

// @decomp va=0x1406ba8f0 symbol=AllocateTreeRecord_1406BA8F0 status=cleaned name=AllocateTreeRecord subsys=client_entities
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_1406BA8F0(Tree* tree)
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
        auto* memory = PointerOps::ThroughSimd(tree)->memory;
        const auto freeIndex = _mm_cvtsi128_si32(_mm_cvtsi32_si128(tree->firstFree));
        tree->firstFree = memory[freeIndex].right;
    }
    _ReadWriteBarrier();
    auto& record = tree->memory[index];
    record.active = false;
    record.value = nullptr;
    record.id = -1;
    tree->nodes = tree->memory;
    return index;
}
