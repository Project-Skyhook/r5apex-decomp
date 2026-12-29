// Client entities: unlinks a client object from its list and frees its storage.
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ClientList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, reserved1C, count, allocated, last;
};
}
extern "C" ClientList g_ClientList_142315370;

static DECOMP_NOINLINE void ClientList_Unlink_14084B7A0(void*, u16 index)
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
namespace ClientObjectCleanup
{
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" byte g_ObjectTable_141445B48[];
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
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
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
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_Allocator_14D40B538->Free(entries);
            entries = nullptr;
        }
        capacity = 0;
    }
};
struct ClientObject
{
    void* methods;
    byte data[0x90];
    Mutex first, second;
    TimedList active, pending;
};

extern "C" u16 g_FreeHead_14231538C;
static FORCEINLINE void Detach(ClientObject* self)
{
    auto& list = g_ClientList_142315370;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        ClientList_Unlink_14084B7A0(&list, index);
        list.nodes[index].next = g_FreeHead_14231538C;
        g_FreeHead_14231538C = index;
    }
}

// @decomp va=0x140802180 symbol=DestroyClientObject_140802180 status=cleaned name=DestroyClientObject subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientObject_140802180(ClientObject* self)
{
    self->methods = g_ObjectTable_141445B48;
    Detach(self);
    self->pending.Destroy();
    self->active.Destroy();
    self->second.Destroy();
    self->first.Destroy();
}
}
