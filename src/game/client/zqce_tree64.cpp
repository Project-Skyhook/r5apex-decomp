// Source Engine client: NewTreeNode implementation.
#include <intrin.h>

namespace
{
using Index = unsigned short;

struct Node
{
    Index left, right, parent, tag;
    long long key;
    void* data;
    const void* vtable;
    void* memory;
    long long capacity, growth;
    int count;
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

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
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
        if (!(Index)capacity && requested <= 0xffff)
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

    Node* memory = list.memory;
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (memory)
    {
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            memory = list.memory;
            capacity = list.capacity;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, capacity * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" const void* g_Table_14147A830[];

// @decomp va=0x140911AC0 symbol=NewTreeNode_140911AC0 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" __declspec(noinline) Index NewTreeNode_140911AC0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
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
    long long pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)index));
    auto* nodes = tree->memory;
    nodes[pos].data = nullptr;
    nodes[pos].memory = nullptr;
    nodes[pos].capacity = 0;
    nodes[pos].growth = 0;
    nodes[pos].count = 0;
    nodes[pos].vtable = g_Table_14147A830;
    tree->elements = tree->memory;
    return index;
}
