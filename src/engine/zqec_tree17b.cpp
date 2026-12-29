// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.
#include <intrin.h>

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    long long value[4];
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
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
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
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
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
        long long size = capacity;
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
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x14026b290 symbol=NewTreeNode_14026B290 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_14026B290(Tree* tree)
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
    long long pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)index)) * 3;
    long long* nodes = reinterpret_cast<long long*>(tree->memory);
    nodes[pos * 2 + 2] = 0;
    nodes[pos * 2 + 3] = 0;
    nodes[pos * 2 + 4] = 0;
    nodes[pos * 2 + 5] = 0;
    tree->elements = tree->memory;
    return index;
}
