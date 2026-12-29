// Source Engine game/shared: CTurret::DestroyTurret implementation.
#include "tier0/platform.h"

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct TurretList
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

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* g_TurretTable_1415A4978[];
extern "C" void* g_BaseTable_14150EED8[];
extern "C" TurretList g_Turrets_1427CFF18;
extern "C" void Cleanup_140CD4580(byte*);
extern "C" void DestroyBase_140CC5120(byte*);
extern "C" void FreeSized_1401B3280(byte*, size_t);

static FORCEINLINE void Unlink(TurretList& list, u16 index)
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

// @decomp va=0x140fbcb00 symbol=DestroyTurret_140FBCB00 status=cleaned name=CTurret::DestroyTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* DestroyTurret_140FBCB00(byte* self, int flags)
{
    *reinterpret_cast<void***>(self) = g_TurretTable_1415A4978;
    TurretList& list = g_Turrets_1427CFF18;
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
    *reinterpret_cast<void***>(self) = g_BaseTable_14150EED8;
    Cleanup_140CD4580(self);
    *reinterpret_cast<u64*>(self + 0x5900) = 0;
    DestroyBase_140CC5120(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self);
        }
        else
            FreeSized_1401B3280(self, 0x59c0);
    }
    return self;
}
