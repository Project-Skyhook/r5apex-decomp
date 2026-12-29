// Engine core: allocates and initializes a linked-list node, growing backing memory when needed.
#include <intrin.h>

namespace
{
using Index = unsigned;
struct Node
{
    long long value[3];
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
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

static __forceinline void Grow(List& list)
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
        if (!(Index)capacity && requested <= (Index)-1)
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

    Allocator* allocator = g_Allocator_14D40B538;
    Node* resized;
    if (list.memory)
    {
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
        resized = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        resized = allocator->Allocate(size);
    }
    list.memory = resized;
}

extern "C" int g_FailedGrowth_1696A9C74;
extern "C" int g_InvalidNode_1696A9C78;

// @decomp va=0x14026b730 symbol=NewListNode_14026B730 status=cleaned name=NewListNode subsys=engine_core
extern "C" Index NewListNode_14026B730(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696A9C74 < 10)
                    ++g_FailedGrowth_1696A9C74;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696A9C78 < 10)
                ++g_InvalidNode_1696A9C78;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}
