// Animation: tears down an animation object and releases its allocation.
#include "tier0/platform.h"

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct AnimObjectList
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* g_AnimObjectTable_1414487B8[];
extern "C" void* g_Table_141448640[];
extern "C" void* g_Table_14144A730[];
extern "C" void* g_Table_141445B78[];
extern "C" void* g_Table_14144BED0[];
extern "C" AnimObjectList g_AnimObjects_1422E9FD8;
extern "C" void BaseEnt_DestroyVPhysics(byte*);
extern "C" void DestroyBase_1405EB920(byte*);
extern "C" void FreeSized_1401B3280(byte*, size_t);

static FORCEINLINE void Unlink(AnimObjectList& list, u16 index)
{
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
}

// @decomp va=0x1407ecd50 symbol=DestroyAnimObject_1407ECD50 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE byte* DestroyAnimObject_1407ECD50(byte* self, int flags)
{
    *reinterpret_cast<void***>(self) = g_AnimObjectTable_1414487B8;
    *reinterpret_cast<void***>(self + 0x10) = g_Table_141448640;
    *reinterpret_cast<void***>(self + 0x18) = g_Table_14144A730;
    *reinterpret_cast<void***>(self + 0x20) = g_Table_141445B78;
    *reinterpret_cast<void***>(self + 0x28) = g_Table_14144BED0;
    BaseEnt_DestroyVPhysics(self);
    AnimObjectList& list = g_AnimObjects_1422E9FD8;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        Unlink(list, index);
        list.nodes[index].next = list.freeHead;
        list.freeHead = index;
    }
    DestroyBase_1405EB920(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->methods->Free(g_pMemAlloc, self);
        }
        else
            FreeSized_1401B3280(self, 0x1340);
    }
    return self;
}
