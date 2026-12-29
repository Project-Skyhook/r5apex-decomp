// VGUI: allocates and initializes a linked-list node, growing backing memory when needed.
#include <intrin.h>

namespace
{
using Index = int;
struct Node
{
    long long value;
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
extern "C" Allocator* CreateGlobalMemAlloc();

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
            capacity = 2;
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
            allocator = CreateGlobalMemAlloc();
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
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        resized = allocator->Allocate(size);
    }
    list.memory = resized;
}

extern "C" int g_FailedGrowth_1696CC84C;
extern "C" int g_InvalidNode_1696CC81C;

// @decomp va=0x1404b7050 symbol=NewListNode_1404B7050 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1404B7050(List* list)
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
                if (g_FailedGrowth_1696CC84C < 10)
                    ++g_FailedGrowth_1696CC84C;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CC81C < 10)
                ++g_InvalidNode_1696CC81C;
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

extern "C" int g_FailedGrowth_1696CC86C;
extern "C" int g_InvalidNode_1696CC85C;

// @decomp va=0x1404ba580 symbol=NewListNode_1404BA580 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1404BA580(List* list)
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
                if (g_FailedGrowth_1696CC86C < 10)
                    ++g_FailedGrowth_1696CC86C;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CC85C < 10)
                ++g_InvalidNode_1696CC85C;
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

extern "C" int g_FailedGrowth_1696CCB84;
extern "C" int g_InvalidNode_1696CCB88;

// @decomp va=0x1404ec2d0 symbol=NewListNode_1404EC2D0 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1404EC2D0(List* list)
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
                if (g_FailedGrowth_1696CCB84 < 10)
                    ++g_FailedGrowth_1696CCB84;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCB88 < 10)
                ++g_InvalidNode_1696CCB88;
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

extern "C" int g_FailedGrowth_1696CCC0C;
extern "C" int g_InvalidNode_1696CCC14;

// @decomp va=0x14050a470 symbol=NewListNode_14050A470 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_14050A470(List* list)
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
                if (g_FailedGrowth_1696CCC0C < 10)
                    ++g_FailedGrowth_1696CCC0C;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCC14 < 10)
                ++g_InvalidNode_1696CCC14;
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

extern "C" int g_FailedGrowth_1696CCC94;
extern "C" int g_InvalidNode_1696CCC84;

// @decomp va=0x1405116f0 symbol=NewListNode_1405116F0 status=cleaned name=NewListNode subsys=vgui_and_input
extern "C" Index NewListNode_1405116F0(List* list)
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
                if (g_FailedGrowth_1696CCC94 < 10)
                    ++g_FailedGrowth_1696CCC94;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCC84 < 10)
                ++g_InvalidNode_1696CCC84;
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
