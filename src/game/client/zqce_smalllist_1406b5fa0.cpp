// Client entities: allocates and initializes a linked-list node, growing backing memory when needed.
#include <intrin.h>

namespace
{
using Index = unsigned;
struct Node
{
    int value[2];
    unsigned short previous, next;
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
            capacity = 3;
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

extern "C" int g_FailedGrowth_1696D2100;
extern "C" int g_InvalidNode_1696CDE30;

// @decomp va=0x1406b5fa0 symbol=NewListNode_1406B5FA0 status=cleaned name=NewListNode subsys=client_entities
extern "C" Index NewListNode_1406B5FA0(List* list)
{
    Index index;
    if (list->firstFree == 0xffff)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696D2100 < 10)
                    ++g_FailedGrowth_1696D2100;
                return 0xffff;
            }
        }
        unsigned shortIndex = (unsigned short)it.index;
        if (shortIndex != it.index || (unsigned short)shortIndex == 0xffff)
        {
            if (g_InvalidNode_1696CDE30 < 10)
                ++g_InvalidNode_1696CDE30;
            return 0xffff;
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
    node.next = 0xffff;
    node.previous = 0xffff;
    return index;
}
