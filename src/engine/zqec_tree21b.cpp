// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.
#include <intrin.h>

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[4];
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
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    Node* resized;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        resized = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        resized = allocator->Allocate(size);
    }
    list.memory = resized;
}

// @decomp va=0x1402262f0 symbol=NewTreeNode_1402262F0 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" Index NewTreeNode_1402262F0(Tree* __restrict tree)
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
        Index next = tree->memory[index].right;
        tree->firstFree = next;
    }
    tree->elements = *(Node* volatile*)&tree->memory;
    return index;
}
