// VGUI: allocates and initializes a red-black tree record, growing pool storage when empty.
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Node
{
    u16 left, right, parent, color;
    int id, padding;
    u64 data[7];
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
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Reallocate(memory, capacity * sizeof(Node)));
        }
        else
        {
            size_t bytes = count * sizeof(Node);
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Allocate(bytes));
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

// @decomp va=0x14052ea30 symbol=AllocateTreeRecord_14052EA30 status=cleaned name=AllocateTreeRecord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_14052EA30(Tree* tree)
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

    const size_t offset = static_cast<size_t>(index) * sizeof(Node);
    _ReadWriteBarrier();
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = *reinterpret_cast<Node*>(storage + offset);
    node.id = 0;
    node.padding = 0;
    node.data[0] = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    node.data[4] = 0;
    node.data[5] = 0;
    node.data[6] = 0;
    tree->nodes = tree->memory;
    return index;
}

