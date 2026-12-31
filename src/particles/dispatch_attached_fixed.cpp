// Server temporary-entity recipient filter and particle dispatch with position and angles.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ParticleRecipients_B81DE0
{
struct Vector { float x, y, z; };
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" bool g_eraseRecipients_1423A2C38;
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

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
    s64 n = filter->count;
    for (size_t i = 0; i < size_t(n); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_141544DD0[];

inline Filter::~Filter()
{
    Destroy_140E012D0(this);
}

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

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
        field = value;
}

static FORCEINLINE void SetPoint(u8* self, int offset, const Vector& v)
{
    Vector& field = *reinterpret_cast<Vector*>(self + offset);
    if (v.x != field.x || v.y != field.y || v.z != field.z)
    {
        field.x = v.x;
        field.y = v.y;
        field.z = v.z;
    }
}

struct Effects
{
    struct Methods
    {
        void* reserved;
        bool (*Blocked)(Effects*, Filter*);
    }* methods;
};

extern "C" Effects g_effects_1427B2890;
extern "C" void Dispatch_140D0C790(u8*, Filter*);

struct EntitySlot
{
    u8* entity;
    unsigned serial;
    u8 data[36];
};
extern "C" EntitySlot g_Slots_14241F1A8[];
extern "C" u8 CClientMgr_CheckAndSend(void*, int, int, int);
extern "C" u8 g_Event_14234BF00[];

static FORCEINLINE u8* Lookup(const unsigned& handle)
{
    if (handle != ~0u)
    {
        EntitySlot& slot = g_Slots_14241F1A8[u16(handle)];
        if (slot.serial == reinterpret_cast<const volatile u16*>(&handle)[1])
            return slot.entity;
    }
    return nullptr;
}
}
using namespace ParticleRecipients_B81DE0;

// @decomp va=0x140b81de0 symbol=DispatchAttachedFixed_140B81DE0 status=cleaned name=DispatchAttachedFixed subsys=particles
extern "C" DECOMP_NOINLINE void DispatchAttachedFixed_140B81DE0(u8* self, int index, int type, int attachment,
    const Vector& origin, const Vector& angles)
{
    if (!CClientMgr_CheckAndSend(self, index, type, attachment))
        return;
    u64 mask = *reinterpret_cast<u64*>(self + 0xae8);
    Filter filter;
    filter.methods = g_methods_141544DD0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            if (*reinterpret_cast<u64*>(player + 0xae8) & mask)
                AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        u8* event = g_Event_14234BF00;
        Set(event, 0x18, index);
        _ReadWriteBarrier();
        unsigned& handle = *reinterpret_cast<unsigned*>(event + 0x1c);
        if (Lookup(handle) != self)
            handle = *reinterpret_cast<unsigned*>(self + 8);
        Set(event, 0x20, type);
        Set(event, 0x24, attachment);
        SetPoint(event, 0x30, origin);
        SetPoint(event, 0x3c, Vector{angles.x, angles.y, angles.z});
        Set(event, 0x28, 11);
        *reinterpret_cast<int*>(event + 0x2c) = 0;
        Dispatch_140D0C790(event, &filter);
    }
}
