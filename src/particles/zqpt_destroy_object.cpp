// Particles: unlinks and frees a particle object instance.
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ParticleList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, reserved1C, count, allocated, last;
};
}
extern "C" ParticleList g_ParticleList_14236F1B0;

static DECOMP_NOINLINE void ParticleList_Unlink_140BCB2E0(void*, u16 index)
{
    auto& list = g_ParticleList_14236F1B0;
    if (index >= list.capacity || index > list.last)
        return;
    if (list.nodes[index].prev == index)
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

extern "C" __declspec(selectany) int _fltused = 0x9875;
namespace ParticleObjectCleanup
{
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" byte g_ObjectTable_1414DB380[];
extern "C" byte g_MutexTable_1413AA328[];

struct Allocator
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
struct Mutex
{
    void* methods;
    int depth;
    int reserved;
    byte section[40];
    FORCEINLINE void Destroy()
    {
        methods = g_MutexTable_1413AA328;
        DeleteCriticalSection(section);
    }
};
struct TimedEntry
{
    int data[2];
    u16 prev, next;
};
struct TimedList
{
    float time, duration;
    TimedEntry* entries;
    u64 capacity;
    s64 growSize;
    u16 head, tail, freeHead, count, allocated, last;
    void* base;

    FORCEINLINE void Destroy()
    {
        if (last != 0xffff)
        {
            u16 i = head;
            while (i != 0xffff)
            {
                TimedEntry& item = entries[i];
                u16 next = item.next;
                _ReadBarrier();
                item.prev = i;
                item.next = next == 0xffff ? freeHead : next;
                i = next;
            }
            if (head != 0xffff)
                freeHead = head;
            head = tail = 0xffff;
            count = 0;
        }
        if (growSize < 0)
            return;
        if (entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(entries);
            entries = nullptr;
        }
        capacity = 0;
    }
};
struct Output { byte storage[40]; };
extern "C" void DestroyOutput_140D0D0C0(Output*);
struct ParticleObject
{
    void* methods;
    int flags;
    byte data[0x18];
    int values[3];
    int reserved;
    int status;
    void* link;
    byte pad40[0x34];
    int count;
    Output firstOutput, secondOutput;
    byte padC8[32];
    Mutex first, second;
    TimedList active, pending;
};

extern "C" u16 g_FreeHead_14236F1CC;
static FORCEINLINE void Detach(ParticleObject* self)
{
    auto& list = g_ParticleList_14236F1B0;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        ParticleList_Unlink_140BCB2E0(&list, index);
        list.nodes[index].next = g_FreeHead_14236F1CC;
        g_FreeHead_14236F1CC = index;
    }
}

// @decomp va=0x140b87360 symbol=DestroyParticleObject_140B87360 status=cleaned name=DestroyParticleObject subsys=particles
extern "C" DECOMP_NOINLINE void DestroyParticleObject_140B87360(ParticleObject* self)
{
    self->methods = g_ObjectTable_1414DB380;
    Detach(self);
    self->pending.Destroy();
    self->active.Destroy();
    self->second.Destroy();
    self->first.Destroy();
    DestroyOutput_140D0D0C0(&self->secondOutput);
    DestroyOutput_140D0D0C0(&self->firstOutput);
}
}


