// Removes a network channel from active and queued lists, unlinks it, and optionally destroys it.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct Channel;
struct Packet
{
    Channel* owner;
    byte pad[8];
    void* data;
    s64 capacity, grow;
    byte rest[88];
    u16 prev, next;
    unsigned spare;
};
struct Queue
{
    Packet* packets;
    byte pad[16];
    u16 head, tail, free;
};
struct List
{
    Channel** items;
    s64 capacity, grow;
    int count;

    FORCEINLINE int Find(Channel* channel)
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == channel)
                return i;
        return -1;
    }
    FORCEINLINE void Remove(Channel* channel)
    {
        int i = Find(channel);
        if (i != -1)
        {
            s64 remain = count - i - 1;
            if (remain > 0)
                memmove(items + i, items + (i + 1), remain * sizeof(Channel*));
            --count;
        }
    }
};
extern "C" List g_Channels_160697C40;
extern "C" Queue g_Queue_14173B538;
extern "C" byte g_ChannelLock_160697C60[];
extern "C" byte g_QueueLock_14173B568[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void Unlink_14026C820(Queue*, u16);
extern "C" void Destroy_14025F5D0(Channel*);
extern "C" void Delete_14117FCF0(void*, size_t);

// @decomp va=0x140264ed0 symbol=Close_140264ED0 status=cleaned name=NET_CloseNetChannel subsys=engine_core
extern "C" void Close_140264ED0(Channel* channel, bool destroy)
{
    if (!channel)
        return;
    EnterCriticalSection(g_ChannelLock_160697C60);
    if (g_Channels_160697C40.Find(channel) != -1)
    {
        g_Channels_160697C40.Remove(reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)channel))));
        EnterCriticalSection(g_QueueLock_14173B568);
        Queue& queue = g_Queue_14173B538;
        for (u16 i = queue.head; i != 0xffff; )
        {
            u16 next = queue.packets[i].next;
            if (queue.packets[i].owner == channel)
            {
                Unlink_14026C820(&queue, i);
                Packet& packet = queue.packets[i];
                if (packet.grow >= 0)
                {
                    if (packet.data)
                    {
                        GetMemAlloc()->Free(packet.data);
                        packet.data = nullptr;
                    }
                    packet.capacity = 0;
                }
                packet.next = queue.free;
                queue.free = i;
            }
            i = next;
        }
        LeaveCriticalSection(g_QueueLock_14173B568);
        if (destroy)
        {
            Destroy_14025F5D0(channel);
            Delete_14117FCF0(channel, 0x1ac8);
        }
    }
    LeaveCriticalSection(g_ChannelLock_160697C60);
}
