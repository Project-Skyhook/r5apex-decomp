// @decomp-flags /fp:precise
// Server temporary-entity recipient filter and particle dispatch.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace ParticleRecipients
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
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ParticleRecipients;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_141544DD0[];


inline ParticleRecipients::Filter::~Filter()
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

static FORCEINLINE Vector& SetPoint(u8* self, int offset, const Vector& v)
{
    Vector& point = *reinterpret_cast<Vector*>(self + offset);
    if (v.x != point.x || v.y != point.y || v.z != point.z)
    {
        point.x = v.x;
        point.y = v.y;
        point.z = v.z;
    }
    return point;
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
extern "C" void Warn_1408DDB70(const char*, ...);
struct ParticleTable
{
    struct Methods
    {
        void* pad[4];
        int (*Count)(ParticleTable*);
    }* methods;
};
extern "C" ParticleTable* g_ParticleTable_14D4EC378;
extern "C" u8 g_ParticleEvent_14236F3A0[];

// @decomp va=0x140b80e30 symbol=DispatchParticle_140B80E30 status=matched name=DispatchParticle subsys=particles
extern "C" DECOMP_NOINLINE void DispatchParticle_140B80E30(int index, const Vector& origin, const Vector& angles)
{
    if (index < 0 || index > g_ParticleTable_14D4EC378->methods->Count(g_ParticleTable_14D4EC378))
    {
        Warn_1408DDB70("Invalid particle system index %d", index);
        return;
    }

    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        Set(g_ParticleEvent_14236F3A0, 0x18, index);
        SetPoint(g_ParticleEvent_14236F3A0, 0x1c, origin);
        SetPoint(g_ParticleEvent_14236F3A0, 0x28, Vector{angles.x, angles.y, angles.z});
        SetPoint(g_ParticleEvent_14236F3A0, 0x34, Vector{0.0f, 0.0f, 0.0f});
        Dispatch_140D0C790(g_ParticleEvent_14236F3A0, &filter);
    }
}

// @decomp va=0x140b81190 symbol=DispatchParticleAtPoint_140B81190 status=matched name=DispatchParticleAtPoint subsys=particles
extern "C" DECOMP_NOINLINE void DispatchParticleAtPoint_140B81190(int index, const Vector& origin, const Vector& angles, const Vector& point)
{
    if (index < 0 || index > g_ParticleTable_14D4EC378->methods->Count(g_ParticleTable_14D4EC378))
    {
        Warn_1408DDB70("Invalid particle system index %d", index);
        return;
    }

    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        Set(g_ParticleEvent_14236F3A0, 0x18, index);
        SetPoint(g_ParticleEvent_14236F3A0, 0x1c, origin);
        SetPoint(g_ParticleEvent_14236F3A0, 0x28, Vector{angles.x, angles.y, angles.z});
        SetPoint(g_ParticleEvent_14236F3A0, 0x34, point);
        Dispatch_140D0C790(g_ParticleEvent_14236F3A0, &filter);
    }
}
