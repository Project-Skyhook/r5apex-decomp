// Client entities: allocates and initializes a red-black tree node, growing pool storage when empty.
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

static __forceinline bool Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return false;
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
                return false;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        Allocator* allocator = g_Allocator_14D40B538;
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
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
    return true;
}

extern "C" Tree g_Tree_142323380;

// @decomp va=0x140901170 symbol=NewTreeNode_140901170 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" Index NewTreeNode_140901170()
{
    Tree* tree = &g_Tree_142323380;
    Index index;
    if (tree->firstFree == -1)
    {
        Index last = tree->last.index;
        unsigned limit = (unsigned)tree->capacity;
        auto next = [](unsigned i, unsigned n) -> Iterator {
            if (i < n)
            {
                Iterator r(-1);
                if (++i < n) r.index = i;
                return r;
            }
            return n ? Iterator(0) : Iterator(-1);
        };
        Iterator it = next(last, limit);
        if ((unsigned)it.index >= limit)
        {
            if (Grow(*tree))
            {
                limit = (unsigned)tree->capacity;
                last = tree->last.index;
            }
            it = next(last, limit);
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
