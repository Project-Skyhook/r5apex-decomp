// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from zq2e_delayed_sound.cpp ---
namespace src_m0 {
// Dispatches a sound to recipients sharing the source phase.

namespace DelayedSoundRecipients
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
    u8 pad2[6];
    bool missing;
    u64 hash;
    float duration;
    ~Filter();
};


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
using namespace DelayedSoundRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1415B3F68[];

inline DelayedSoundRecipients::Filter::~Filter()
{
    DestroyVectorOwner_140E012D0(this);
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

struct EventData
{
    u64 hash;
    u32 next;
    u32 pad;
    f32 val;
    u32 pad2;
}; // 24 bytes

struct EventTable
{
    u8 pad[0x410];
    EventData entries[100000];
    u32 buckets[0x2000]; // at +0x24a310
};
extern "C" EventTable g_EventTable_165E58260;

static FORCEINLINE u64 EventKey(const char* s)
{
    u64 h = 0xcbf29ce484222325ull;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s)
    {
        if ((u8)(c - 'A') <= 25u)
            c += 32u;
        else if (c == '.')
            c = '_';
        h = (h * 0x100000001b3ull) ^ (u64)c;
    }
    return h;
}

static FORCEINLINE EventData* FindEvent(u64 h)
{
    u32 idx = g_EventTable_165E58260.buckets[h & 0x1fffu];
    EventData* e = &g_EventTable_165E58260.entries[idx];
    while (e->hash != h)
    {
        u32 next = e->next;
        if (next == 0)
            return nullptr;
        e = &g_EventTable_165E58260.entries[next];
    }
    return e;
}

static DECOMP_NOINLINE EventData* LookupEvent_14103E210(const char* name, u64* outHash, f32* outVal)
{
    u64 h = EventKey(name);
    EventData* e = FindEvent(h);
    if (outVal)
        *outVal = e ? e->val : -1.0f;
    if (outHash)
        *outHash = h;
    return e;
}

extern "C" void ScriptError_1408DDB70(const char*);
extern "C" void BuildFilter_14103E3D0(Filter*, const Vector*, EventData*);

struct EntityEntry
{
    u8* entity;
    u32 serial;
    u8 pad[36];
};
extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" void Dispatch_14103D4A0(u64, u8*, float, float, Filter*);

static FORCEINLINE u8* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x141040660 symbol=EmitSoundOnEntityAfterDelay_141040660 status=cleaned name=EmitSoundOnEntityAfterDelay subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitSoundOnEntityAfterDelay_141040660(u8* self, const char* name, float delay)
{
    if (!self)
    {
        ScriptError_1408DDB70("EmitSoundOnEntityAfterDelay - null entity");
        return 0.f;
    }
    if (delay < 0.f)
    {
        ScriptError_1408DDB70("EmitSoundOnEntityAfterDelay - negative delay");
        return 0.f;
    }
    u8* source = self;
    using OwnerFn = u8*(*)(u8*);
    if (u8* owner = (*reinterpret_cast<OwnerFn**>(self))[0x250 / 8](self))
    {
        if (u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0x11f0)))
            source = entity;
    }
    Vector origin;
    using OriginFn = Vector*(*)(u8*, Vector*);
    (*reinterpret_cast<OriginFn**>(source))[0x560 / 8](source, &origin);
    alignas(16) Filter filter;
    filter.methods = g_methods_1415B3F68;
    filter.growSize = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.duration = 0.f;
    EventData* event = LookupEvent_14103E210(name, &filter.hash, &filter.duration);
    BuildFilter_14103E3D0(&filter, &origin, event);
    u64 phase = *reinterpret_cast<u64*>(self + 0xae8);
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (player && !(*reinterpret_cast<u64*>(player + 0xae8) & phase))
        {
            short slot = *reinterpret_cast<short*>(player + 0x58);
            EraseRecipient(&filter, slot != -1 ? slot : 0);
        }
    }
    if (filter.missing)
        return 0.f;
    Dispatch_14103D4A0(filter.hash, self, -delay, filter.duration, &filter);
    return filter.duration;
}
} // namespace src_m0

// --- Merged from zqfr_sound_entity.cpp ---
namespace src_m1 {
// Dispatches a sound to recipients sharing the source phase.

namespace PhaseSoundRecipients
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
    u8 pad2[6];
    bool missing;
    u64 hash;
    float duration;
    ~Filter();
};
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
using namespace PhaseSoundRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1415B3F68[];


inline PhaseSoundRecipients::Filter::~Filter()
{
    DestroyVectorOwner_140E012D0(this);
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


struct EventData
{
    u64 hash;
    u32 next;
    u32 pad;
    f32 val;
    u32 pad2;
}; // 24 bytes

struct EventTable
{
    u8 pad[0x410];
    EventData entries[100000];
    u32 buckets[0x2000]; // at +0x24a310
};
extern "C" EventTable g_EventTable_165E58260;


static FORCEINLINE u64 EventKey(const char* s)
{
    u64 h = 0xcbf29ce484222325ull;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s)
    {
        if ((u8)(c - 'A') <= 25u)
            c += 32u;
        else if (c == '.')
            c = '_';
        h = (h * 0x100000001b3ull) ^ (u64)c;
    }
    return h;
}

static FORCEINLINE EventData* FindEvent(u64 h)
{
    u32 idx = g_EventTable_165E58260.buckets[h & 0x1fffu];
    EventData* e = &g_EventTable_165E58260.entries[idx];
    while (e->hash != h)
    {
        u32 next = e->next;
        if (next == 0)
            return nullptr;
        e = &g_EventTable_165E58260.entries[next];
    }
    return e;
}

static DECOMP_NOINLINE EventData* LookupEvent_14103E210(const char* name, u64* outHash, f32* outVal)
{
    u64 h = EventKey(name);
    EventData* e = FindEvent(h);
    if (outVal)
        *outVal = e ? e->val : -1.0f;
    if (outHash)
        *outHash = h;
    return e;
}


extern "C" void ScriptError_1408DDB70(const char*);
extern "C" void BuildFilter_14103E3D0(Filter*, const Vector*, EventData*);

struct EntityEntry
{
    u8* entity;
    u32 serial;
    u8 pad[36];
};
extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" void Dispatch_14103D4A0(u64, u8*, float, float, Filter*);

static FORCEINLINE u8* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x141040420 symbol=EmitSoundOnEntity_141040420 status=cleaned name=EmitSoundOnEntity subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitSoundOnEntity_141040420(u8* self, const char* name)
{
    if (!self)
    {
        ScriptError_1408DDB70("EmitSoundOnEntity - null entity");
        return 0.f;
    }
    u8* source = self;
    using OwnerFn = u8*(*)(u8*);
    if (u8* owner = (*reinterpret_cast<OwnerFn**>(self))[0x250 / 8](self))
    {
        if (u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0x11f0)))
            source = entity;
    }
    Vector origin;
    using OriginFn = Vector*(*)(u8*, Vector*);
    (*reinterpret_cast<OriginFn**>(source))[0x560 / 8](source, &origin);
    alignas(16) Filter filter;
    filter.methods = g_methods_1415B3F68;
    filter.growSize = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.duration = 0.f;
    EventData* event = LookupEvent_14103E210(name, &filter.hash, &filter.duration);
    BuildFilter_14103E3D0(&filter, &origin, event);
    u64 phase = *reinterpret_cast<u64*>(self + 0xae8);
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (player && !(*reinterpret_cast<u64*>(player + 0xae8) & phase))
        {
            short slot = *reinterpret_cast<short*>(player + 0x58);
            EraseRecipient(&filter, slot != -1 ? slot : 0);
        }
    }
    if (filter.missing)
        return 0.f;
    Dispatch_14103D4A0(filter.hash, self, 0.f, filter.duration, &filter);
    return filter.duration;
}
} // namespace src_m1

// --- Merged from zqfr_sound_except_position.cpp ---
namespace src_m2 {
// Dispatches a sound to recipients sharing the source phase.

namespace SpatialSoundRecipients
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
    u8 pad2[6];
    bool missing;
    u64 hash;
    float duration;
    ~Filter();
};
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
using namespace SpatialSoundRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1415B3F68[];


inline SpatialSoundRecipients::Filter::~Filter()
{
    DestroyVectorOwner_140E012D0(this);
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


struct EventData
{
    u64 hash;
    u32 next;
    u32 pad;
    f32 val;
    u32 pad2;
}; // 24 bytes

struct EventTable
{
    u8 pad[0x410];
    EventData entries[100000];
    u32 buckets[0x2000]; // at +0x24a310
};
extern "C" EventTable g_EventTable_165E58260;


static FORCEINLINE u64 EventKey(const char* s)
{
    u64 h = 0xcbf29ce484222325ull;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s)
    {
        if ((u8)(c - 'A') <= 25u)
            c += 32u;
        else if (c == '.')
            c = '_';
        h = (h * 0x100000001b3ull) ^ (u64)c;
    }
    return h;
}

static FORCEINLINE EventData* FindEvent(u64 h)
{
    u32 idx = g_EventTable_165E58260.buckets[h & 0x1fffu];
    EventData* e = &g_EventTable_165E58260.entries[idx];
    while (e->hash != h)
    {
        u32 next = e->next;
        if (next == 0)
            return nullptr;
        e = &g_EventTable_165E58260.entries[next];
    }
    return e;
}

static DECOMP_NOINLINE EventData* LookupEvent_14103E210(const char* name, u64* outHash, f32* outVal)
{
    u64 h = EventKey(name);
    EventData* e = FindEvent(h);
    if (outVal)
        *outVal = e ? e->val : -1.0f;
    if (outHash)
        *outHash = h;
    return e;
}


extern "C" void ScriptError_1408DDB70(const char*);
extern "C" void BuildFilter_14103E3D0(Filter*, const Vector*, EventData*);

struct PlayerMethods
{
    void* slots[93];
    bool (*IsPlayer)(u8*);
};

struct EventSystem
{
    virtual void Dispatch(bool, int, u64, int, int, const Vector*, float, bool, Filter*) = 0;
};
extern "C" EventSystem* g_events_14D4EC4C0;
extern "C" u8* g_state_1427D6EE8;

// @decomp va=0x141041bf0 symbol=EmitPositionSoundExceptPlayer_141041BF0 status=cleaned name=EmitPositionSoundExceptPlayer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitPositionSoundExceptPlayer_141041BF0(int channel, const Vector* origin, u8* excluded, const char* name)
{
    if (!excluded || !(*reinterpret_cast<PlayerMethods**>(excluded))->IsPlayer(excluded))
    {
        ScriptError_1408DDB70("ScriptEmitSoundAtPositionExceptToPlayer - null player");
        return 0.f;
    }
    alignas(16) Filter filter;
    filter.growSize = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.methods = g_methods_1415B3F68;
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.duration = 0.f;
    EventData* event = LookupEvent_14103E210(name, &filter.hash, &filter.duration);
    BuildFilter_14103E3D0(&filter, origin, event);
    if (filter.missing)
        return 0.f;
    u64 phase = *reinterpret_cast<u64*>(excluded + 0xae8);
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (player && !(*reinterpret_cast<u64*>(player + 0xae8) & phase))
        {
            short slot = *reinterpret_cast<short*>(player + 0x58);
            EraseRecipient(&filter, slot != -1 ? slot : 0);
        }
    }
    RemoveRecipient(&filter, excluded);
    if (!*reinterpret_cast<int*>(g_state_1427D6EE8 + 0x6c))
    {
        bool reliable;
        if (filter.duration <= 0.f || filter.duration >= 5.f)
            reliable = true;
        else
            reliable = false;
        g_events_14D4EC4C0->Dispatch(true, 0, filter.hash, 0, channel, origin, 0.f, reliable, &filter);
    }
    return filter.duration;
}
} // namespace src_m2

// --- Merged from zqfr_sound_except_seek.cpp ---
namespace src_m3 {
// Plays an entity sound at an offset while excluding one player.

namespace ExceptSoundRecipients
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
    u8 pad2[6];
    bool missing;
    u64 hash;
    float duration;
    ~Filter();
};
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
using namespace ExceptSoundRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1415B3F68[];


inline ExceptSoundRecipients::Filter::~Filter()
{
    DestroyVectorOwner_140E012D0(this);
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


struct EventData
{
    u64 hash;
    u32 next;
    u32 pad;
    f32 val;
    u32 pad2;
}; // 24 bytes

struct EventTable
{
    u8 pad[0x410];
    EventData entries[100000];
    u32 buckets[0x2000]; // at +0x24a310
};
extern "C" EventTable g_EventTable_165E58260;


static FORCEINLINE u64 EventKey(const char* s)
{
    u64 h = 0xcbf29ce484222325ull;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s)
    {
        if ((u8)(c - 'A') <= 25u)
            c += 32u;
        else if (c == '.')
            c = '_';
        h = (h * 0x100000001b3ull) ^ (u64)c;
    }
    return h;
}

static FORCEINLINE EventData* FindEvent(u64 h)
{
    u32 idx = g_EventTable_165E58260.buckets[h & 0x1fffu];
    EventData* e = &g_EventTable_165E58260.entries[idx];
    while (e->hash != h)
    {
        u32 next = e->next;
        if (next == 0)
            return nullptr;
        e = &g_EventTable_165E58260.entries[next];
    }
    return e;
}

static DECOMP_NOINLINE EventData* LookupEvent_14103E210(const char* name, u64* outHash, f32* outVal)
{
    u64 h = EventKey(name);
    EventData* e = FindEvent(h);
    if (outVal)
        *outVal = e ? e->val : -1.0f;
    if (outHash)
        *outHash = h;
    return e;
}


extern "C" void ScriptError_1408DDB70(const char*);
extern "C" void BuildFilter_14103E3D0(Filter*, const Vector*, EventData*);

struct EntityEntry
{
    u8* entity;
    u32 serial;
    u8 pad[36];
};
extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" void Dispatch_14103D4A0(u64, u8*, float, float, Filter*);

static FORCEINLINE u8* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct PlayerMethods
{
    void* slots[93];
    bool (*IsPlayer)(u8*);
};

// @decomp va=0x141040b80 symbol=EmitSoundExceptPlayerWithSeek_141040B80 status=cleaned name=EmitSoundExceptPlayerWithSeek subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitSoundExceptPlayerWithSeek_141040B80(u8* self, u8* player, const char* name, float seek)
{
    if (!player || !(*reinterpret_cast<PlayerMethods**>(player))->IsPlayer(player))
        player = nullptr;
    if (!self)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityExceptToPlayerWithSeek - null entity");
        return 0.0f;
    }
    if (!player)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityExceptToPlayerWithSeek - null player");
        return 0.0f;
    }
    if (seek < 0.0f)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityExceptToPlayerWithSeek - negative seek");
        return 0.0f;
    }
    u8* source = self;
    using OwnerFn = u8*(*)(u8*);
    if (u8* owner = (*reinterpret_cast<OwnerFn**>(self))[0x250 / 8](self))
    {
        if (u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0x11f0)))
            source = entity;
    }
    Vector origin;
    using OriginFn = Vector*(*)(u8*, Vector*);
    (*reinterpret_cast<OriginFn**>(source))[0x560 / 8](source, &origin);
    alignas(16) Filter filter;
    filter.growSize = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.methods = g_methods_1415B3F68;
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.duration = 0.f;
    EventData* event = LookupEvent_14103E210(name, &filter.hash, &filter.duration);
    BuildFilter_14103E3D0(&filter, &origin, event);
    if (filter.missing)
        return 0.f;
    RemoveRecipient(&filter, player);
    Dispatch_14103D4A0(filter.hash, self, seek, filter.duration, &filter);
    return filter.duration;
}
} // namespace src_m3
