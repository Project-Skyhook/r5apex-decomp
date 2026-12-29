// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.
#include "tier0/platform.h"
#include <intrin.h>

namespace Sc3RBTree6BA540
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    s64 value[5];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    s64 capacity;
    s64 growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return u32(it.index) < u32(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, size_t size) = 0;
};
}
using namespace Sc3RBTree6BA540;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void Grow(Tree& list)
{
    s64 step = list.growSize;
    if (step < 0)
        return;
    s64 requested = list.capacity + 1;
    s64 capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                capacity = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) + requested) / 2;
            }
        }
    }

    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        s64 size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        size_t size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1406ba540 symbol=NewTreeNode_1406BA540 status=cleaned name=sub_1406ba540 subsys=client_entities
extern "C" DECOMP_NOINLINE Index NewTreeNode_1406BA540(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    s64 pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)index)) * 56;
    char* p = reinterpret_cast<char*>(tree->memory) + 0x18;
    *reinterpret_cast<s64*>(pos + p) = 0;
    *reinterpret_cast<s64*>(pos + p + 8) = 0;
    *reinterpret_cast<s64*>(pos + p + 16) = 0;
    *reinterpret_cast<int*>(pos + p + 24) = 0;
    tree->elements = tree->memory;
    return index;
}
