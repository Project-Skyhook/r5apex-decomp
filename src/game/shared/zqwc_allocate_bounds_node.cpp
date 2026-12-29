// Weapons and combat: allocates and initializes a bounds tree node, growing pool storage when empty.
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

extern "C" void* ResizeStorage_140461330(void*, size_t);
struct Vector
{
    float x, y, z;
};
extern "C" const Vector g_EmptyBounds_141F06DE0;

struct Node
{
    u16 left, right, parent, color;
    u64 data[8];
    Vector bound;
    float scale[5];
    bool active;

};
static_assert(sizeof(Node) == 0x70, "Tree node layout");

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
            memory = static_cast<Node*>(allocator->Allocate(bytes));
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

// @decomp va=0x1409c5290 symbol=AllocateBoundsNode_1409C5290 status=cleaned name=AllocateBoundsNode subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 AllocateBoundsNode_1409C5290(Tree* tree)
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
    node.data[4] = 0;
    node.data[5] = 0;
    node.data[6] = 0;
    node.data[7] = 0;
    node.bound = g_EmptyBounds_141F06DE0;
    node.scale[0] = 1.0f;
    node.scale[1] = 1.0f;
    node.scale[2] = 1.0f;
    node.scale[3] = 1.0f;
    node.scale[4] = 1.0f;
    node.active = false;
    tree->nodes = tree->memory;
    return index;
}


