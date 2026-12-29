// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InitClientObject.
// ---------------------------------------------------------------------------

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ClientList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}
extern "C" ClientList g_ClientList_142315370;

static DECOMP_NOINLINE void ClientList_Unlink_84b7a0(void*, u16 index)
{
    auto& list = g_ClientList_142315370;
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
namespace ClientObjectInit
{
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void*, unsigned long);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" byte g_ClientTable_141445B48[];
extern "C" byte g_MutexTable_1413AA328[];
// Allocates an entry in g_ClientList_142315370 (function 0x14084B140).
extern "C" u16 UtlLinkedList16_AllocGlobal_142315370();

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

struct ClientObject
{
    void* methods;
    byte data[0x90];
    Mutex first, second;
    TimedList active, pending;
};

static FORCEINLINE void Attach(ClientObject* self)
{
    auto& list = g_ClientList_142315370;
    u16 index = UtlLinkedList16_AllocGlobal_142315370();
    if (index == 0xffff)
        return;
    ClientList_Unlink_84b7a0(&list, index);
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

// @decomp va=0x140801f70 symbol=InitClientObject_140801F70 status=cleaned name=InitClientObject subsys=client_entities
extern "C" DECOMP_NOINLINE ClientObject* InitClientObject_140801F70(ClientObject* self)
{
    self->methods = g_ClientTable_141445B48;
    self->first.Init();
    self->second.Init();
    self->active.Init();
    self->pending.Init();
    Attach(self);
    return self;
}
}
