// Particles: initializes a particle object and unlinks prior list state.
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
    u16 head, tail, freeHead, count, allocated, last;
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
namespace ParticleObjectInit
{
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void*, unsigned long);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" byte g_ObjectTable_1414DB380[];
extern "C" byte g_MutexTable_1413AA328[];
// Allocates an entry in g_ParticleList_14236F1B0.
extern "C" u16 UtlLinkedList16_AllocGlobal_140bcab80();

struct Mutex
{
    void* methods;
    int depth;
    int reserved;
    byte section[40];

    FORCEINLINE void Init()
    {
        methods = g_MutexTable_1413AA328;
        InitializeCriticalSectionAndSpinCount(section, 4000);
        EnterCriticalSection(section);
        depth = 0;
        LeaveCriticalSection(section);
    }
};

struct TimedList
{
    float time, duration;
    void* volatile entries;
    volatile u64 capacity;
    volatile s64 growSize;
    u16 head, tail, freeHead, count, allocated, last;
    void* base;

    FORCEINLINE void Init()
    {
        duration = 10.0f;
        entries = nullptr;
        capacity = 0;
        growSize = 0;
        base = entries;
        allocated = 0;
        last = 0xffff;
        head = 0xffff;
        tail = 0xffff;
        freeHead = 0xffff;
        count = 0;
        time = -3.402823466e+38f;
    }
};

extern "C" byte g_OutputMethods_1414DA970[];
struct Output
{
    void* volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init()
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = g_OutputMethods_1414DA970;
    }
};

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

static FORCEINLINE void Attach(ParticleObject* self)
{
    auto& list = g_ParticleList_14236F1B0;
    u16 index = UtlLinkedList16_AllocGlobal_140bcab80();
    if (index == 0xffff)
        return;
    ParticleList_Unlink_140BCB2E0(&list, index);
    Node& node = list.nodes[index];
    node.next = 0xffff;
    u16 prev = list.tail;
    node.prev = prev;
    list.tail = index;
    if (prev == 0xffff)
        list.head = index;
    else
        list.nodes[prev].next = index;
    ++list.count;
    list.nodes[index].object = self;
}

// @decomp va=0x140b87100 symbol=InitParticleObject_140B87100 status=cleaned name=InitParticleObject subsys=particles
extern "C" DECOMP_NOINLINE ParticleObject* InitParticleObject_140B87100(ParticleObject* self)
{
    self->flags = 0;
    self->values[2] = self->values[1] = self->values[0] = 0;
    self->methods = g_ObjectTable_1414DB380;
    self->link = nullptr;
    self->status = 0;
    self->count = 0;
    self->firstOutput.Init();
    self->secondOutput.Init();
    self->first.Init();
    self->second.Init();
    self->active.Init();
    self->pending.Init();
    Attach(self);
    return self;
}
}
