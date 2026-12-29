// @decomp-ltcg
// VGUI: allocates and initializes a linked-list node, growing backing memory when needed.
#include <intrin.h>

namespace
{
using Index = int;
template<unsigned Size>
struct ListNode
{
    unsigned char value[Size - 8];
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
template<unsigned Size>
struct List
{
    using Node = ListNode<Size>;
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
    virtual void* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

template<unsigned Size>
static __forceinline void Grow(List<Size>& list)
{
    using Node = ListNode<Size>;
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
            capacity = (31 + Size) / Size;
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

    list.capacity = capacity;
    if (list.memory)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        list.memory = static_cast<Node*>(g_Allocator_14D40B538->Reallocate(list.memory, list.capacity * sizeof(Node)));
    }
    else
    {
        unsigned long long bytes = capacity * sizeof(Node);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        list.memory = static_cast<Node*>(g_Allocator_14D40B538->Allocate(bytes));
    }
}

extern "C" int g_FailedGrowth_1696CC9CC;
extern "C" int g_InvalidNode_1696CC9D0;
extern "C" int g_FailedGrowth_1696CCCA8;
extern "C" int g_InvalidNode_1696CCCB8;

// @decomp va=0x1404d7790 symbol=AllocatePanelListNode_1404D7790 status=cleaned name=AllocatePanelListNode subsys=vgui_and_input
extern "C" Index AllocatePanelListNode_1404D7790(List<24>* list)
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
                if (g_FailedGrowth_1696CC9CC < 10)
                    ++g_FailedGrowth_1696CC9CC;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CC9D0 < 10)
                ++g_InvalidNode_1696CC9D0;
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
    auto& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}

// @decomp va=0x14052e410 symbol=AllocateInputContextNode_14052E410 status=cleaned name=AllocateInputContextNode subsys=vgui_and_input
extern "C" Index AllocateInputContextNode_14052E410(List<0x5e0>* list)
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
                if (g_FailedGrowth_1696CCCA8 < 10)
                    ++g_FailedGrowth_1696CCCA8;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696CCCB8 < 10)
                ++g_InvalidNode_1696CCCB8;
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
    auto& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}
