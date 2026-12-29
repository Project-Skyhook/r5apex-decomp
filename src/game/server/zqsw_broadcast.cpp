// Server world: dispatches an effect message to eligible recipients.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace PlayerBroadcast
{
struct Vector { float x, y, z; };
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


struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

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
using namespace PlayerBroadcast;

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

static FORCEINLINE u64 Address(u64 v)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(v));
}

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& item = entries_14241F1A8[Address(u16(handle))];
    return item.serial == (handle >> 16) ? item.entity : nullptr;
}

extern "C" void Effect_14103F550(void*, float, void*, Filter*);

// @decomp va=0x140e3dd30 symbol=Dispatch_140E3DD30 status=cleaned name=Dispatch subsys=server_and_world
extern "C" DECOMP_NOINLINE void Dispatch_140E3DD30(Owner* owner, void* effect, void* params)
{
    Filter filter;
    filter.methods = g_methods_141544DD0;

    filter.players = nullptr;
    filter.capacity = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    for (unsigned i = 0; i < owner->count; ++i)
    {
        if (u8* player = Resolve(owner->handles[int(i)]))
        {
            short slot = *reinterpret_cast<short*>(player + 0x58);
            EraseRecipient(&filter, slot != -1 ? slot : 0);
        }
    }
    Effect_14103F550(effect, 0.0f, params, &filter);
}
