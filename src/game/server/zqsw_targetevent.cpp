// @decomp-flags /fp:precise
// Builds a recipient filter and dispatches a server target event with optional reliability.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace OwnerEvent
{
struct Recipient { int index; bool removed; };
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

extern "C" void* g_methods_141544DD0[];
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    s64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (players)
            {
                Allocator* allocator = g_allocator_14D40B538;
                void* allocation = players;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    allocation = players;
                    g_allocator_14D40B538 = allocator;
                }
                allocator->Free(allocation);
                players = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE ~Filter()
    {
        methods = g_methods_141544DD0;
        count = 0;
        Purge();
        Purge();
    }
};
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;


static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace OwnerEvent;

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}


static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

struct Entry
{
    u8* entity;
    u32 serial;
    u8 pad[36];
};
extern "C" Entry entries_14241F1A8[];
struct Owner
{
    u8 pad[0x11f8];
    u32 handles[4];
    unsigned count;
};

// Preserve the serial comparison register when extracting the handle bits.
static FORCEINLINE u32 HandleValue(u32 n)
{
    u32 result;
    _addcarry_u32(0, 0, n, &result);
    return result;
}
static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& item = (entries_14241F1A8)[u16(handle)];
    return item.serial == (HandleValue(handle) >> 16) ? item.entity : nullptr;
}

extern "C" void Event_140B81690(Owner*, int, int, int, Filter*);

// @decomp va=0x140e3e080 symbol=Dispatch_140e3e080 status=cleaned name=ServerEvent_DispatchToTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void Dispatch_140e3e080(Owner* owner, int a, int b, int c, bool reliable)
{
    Filter filter;
    filter.methods = g_methods_141544DD0;

    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.init = filter.reliable = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    if (reliable)
        filter.reliable = true;
    // The original loop assumes that every selected handle is live.
    for (unsigned i = 0; i < owner->count; ++i)
        AddRecipient(&filter, Resolve(owner->handles[int(i)]));
    Event_140B81690(owner, a, b, c, &filter);
}
