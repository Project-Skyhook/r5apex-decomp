// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from zqfr_sound_fade.cpp ---
namespace src_m0 {
// Source Engine: Fades a named entity sound for eligible recipients.

namespace FadeRecipients
{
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
using namespace FadeRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1414DC080[];

inline FadeRecipients::Filter::~Filter()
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

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity, Recipient& player)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        player.index = index;
        player.removed = false;
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}



extern "C" void FnvTable_LookupReq_14103e2f0(const char*, u64*, float*);
extern "C" void Apply_14103DA70(u64, void*, float, void*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x1410401b0 symbol=FadeOutEntitySound_1410401B0 status=cleaned name=FadeOutEntitySound subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void FadeOutEntitySound_1410401B0(void* self, const char* name, float fadeTime)
{
    if (!self)
    {
        ScriptError_1408DDB70("FadeOutSoundOnEntityForLocalPlayer - null entity");
        return;
    }
    if (fadeTime < 0.0f)
    {
        ScriptError_1408DDB70("FadeOutSoundOnEntityForLocalPlayer - fadeTime %d out of bounds (< 0.0)", fadeTime);
        return;
    }
    union { Recipient recipient; float value; };
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player, recipient);
    }

    u64 hash;

    FnvTable_LookupReq_14103e2f0(name, &hash, &value);
    Apply_14103DA70(hash, self, value, &filter);
}
} // namespace src_m0

// --- Merged from zqfr_sound_position.cpp ---
namespace src_m1 {
// Plays a sound at a world position for one recipient.

namespace PositionRecipients
{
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
using namespace PositionRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1414DB620[];

inline PositionRecipients::Filter::~Filter()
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



namespace PositionNameLookup
{
struct Entry
{
    u64 hash;
    u32 next;
    u32 pad;
    float value;
    u32 reserved;
};
struct Table
{
    u8 reserved[0x410];
    Entry entries[(0x24a310 - 0x410) / sizeof(Entry)];

    u32 buckets[8192];
};
extern Table g_Table_165E58260;
extern "C" void Apply_14103D4A0(u64, void*, float, float, void*);
}
using namespace PositionNameLookup;

static FORCEINLINE const Entry* Find(u64 hash)
{
    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
        {
            entry = nullptr;
            break;
        }
        entry = &table.entries[entry->next];
    }

    return entry;
}



extern "C" void ScriptError_1408DDB70(const char*);
struct PlayerMethods
{
    void* slots[93];
    bool (*IsPlayer)(u8*);
};

struct Vector { float x, y, z; };
struct EventSystem
{
    virtual void Dispatch(bool, int, u64, int, int, const Vector*, float, bool, Filter*) = 0;
};
extern "C" EventSystem* g_events_14D4EC4C0;
extern "C" u8* g_state_1427D6EE8;

// @decomp va=0x141041930 symbol=EmitPositionSoundForPlayer_141041930 status=cleaned name=EmitPositionSoundForPlayer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitPositionSoundForPlayer_141041930(int phase, const Vector* origin, u8* player, const char* name)
{
    _ReadWriteBarrier();
    if (!player || !(*reinterpret_cast<PlayerMethods**>(player))->IsPlayer(player))
    {
        ScriptError_1408DDB70("ScriptEmitSoundAtPositionOnlyToPlayer - null player");
        return 0.f;
    }
    u64 hash = 0xcbf29ce484222325ull;
    while (*name)
    {
        u8 c = *name;
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
        ++name;
    }

    const Entry* entry = Find(hash);
    float value = entry ? entry->value : -1.0f;

    Filter filter;
    filter.methods = g_methods_1414DB620;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    AddRecipient(&filter, player);

    if (!*reinterpret_cast<int*>(g_state_1427D6EE8 + 0x6c))
    {
        bool reliable;
        if (value <= 0.f || value >= 5.f)
            reliable = true;
        else
            reliable = false;
        g_events_14D4EC4C0->Dispatch(true, 0, hash, 0, phase, origin, 0.f, reliable, &filter);
    }
    return value;
}
} // namespace src_m1

// --- Merged from zqfr_sound_seek.cpp ---
namespace src_m2 {
// Source Engine: Starts an entity sound for a single player at a specified offset.

namespace SeekRecipients
{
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
using namespace SeekRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1414DB620[];

inline SeekRecipients::Filter::~Filter()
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



namespace SeekNameLookup
{
struct Entry
{
    u64 hash;
    u32 next;
    u32 pad;
    float value;
    u32 reserved;
};
struct Table
{
    u8 reserved[0x410];
    Entry entries[(0x24a310 - 0x410) / sizeof(Entry)];

    u32 buckets[8192];
};
extern Table g_Table_165E58260;
extern "C" void Apply_14103D4A0(u64, void*, float, float, void*);
}
using namespace SeekNameLookup;

static FORCEINLINE const Entry* Find(u64 hash)
{
    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
        {
            entry = nullptr;
            break;
        }
        entry = &table.entries[entry->next];
    }

    return entry;
}



extern "C" void ScriptError_1408DDB70(const char*);
struct PlayerMethods
{
    void* slots[93];
    bool (*IsPlayer)(u8*);
};

// @decomp va=0x1410408d0 symbol=EmitSoundToPlayerWithSeek_1410408D0 status=cleaned name=EmitSoundToPlayerWithSeek subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitSoundToPlayerWithSeek_1410408D0(u8* self, u8* player, const char* name, float seek)
{
    if (!player || !(*reinterpret_cast<PlayerMethods**>(player))->IsPlayer(player))
        player = nullptr;
    if (!self)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityOnlyToPlayerWithSeek - null entity");
        return 0.0f;
    }
    if (!player)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityOnlyToPlayerWithSeek - null player");
        return 0.0f;
    }
    if (seek < 0.0f)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityOnlyToPlayerWithSeek - negative seek");
        return 0.0f;
    }
    u64 address;
    _addcarry_u64(0, u64(name), 0, &address);
    name = reinterpret_cast<const char*>(address);
    u64 hash = 0xcbf29ce484222325ull;
    while (*name)
    {
        u8 c = *name;
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
        ++name;
    }

    const Entry* entry = Find(hash);
    float value = entry ? entry->value : -1.0f;

    Filter filter;
    filter.methods = g_methods_1414DB620;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    AddRecipient(&filter, player);

    Apply_14103D4A0(hash, self, seek, value, &filter);
    return value;
}
} // namespace src_m2

// --- Merged from zqfr_sound_team.cpp ---
namespace src_m3 {
// Source Engine: Filters entity sounds by team and observer target.

namespace SoundRecipients141040dc0
{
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
using namespace SoundRecipients141040dc0;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_141537F68[];

inline SoundRecipients141040dc0::Filter::~Filter()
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



namespace SoundNameLookup141040dc0
{
struct Entry
{
    u64 hash;
    u32 next;
    u32 pad;
    float value;
    u32 reserved;
};
struct Table
{
    u8 reserved[0x410];
    Entry entries[(0x24a310 - 0x410) / sizeof(Entry)];

    u32 buckets[8192];
};
extern Table g_Table_165E58260;
extern "C" void Apply_14103D4A0(u64, void*, float, float, void*);
}
using namespace SoundNameLookup141040dc0;

static FORCEINLINE const Entry* Find(u64 hash)
{
    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
        {
            entry = nullptr;
            break;
        }
        entry = &table.entries[entry->next];
    }

    return entry;
}



struct SoundEntityEntry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" SoundEntityEntry g_SoundEntities_14241F1A8[];
extern "C" void ScriptError_1408DDB70(const char*);


static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = g_SoundEntities_14241F1A8[handle == ~0u ? 65535 : (handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE int Team(u8* entity)
{
    return *reinterpret_cast<int*>(entity + 0x594);
}

// @decomp va=0x141040dc0 symbol=EmitSoundToTeam_141040DC0 status=cleaned name=EmitSoundToTeam subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitSoundToTeam_141040DC0(u8* self, const char* name, int team)
{
    if (!self)
    {
        ScriptError_1408DDB70("EmitSoundOnEntityToTeam - null entity");
        return 0.0f;
    }
    u64 hash = 0xcbf29ce484222325ull;
    while (*name)
    {
        u8 c = *name;
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
        ++name;
    }

    const Entry* entry = Find(hash);
    float value = entry ? entry->value : -1.0f;

    Filter filter;
    filter.methods = g_methods_141537F68;
    filter.players = nullptr;
    filter.capacity = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;

    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (!player)
            continue;

        if (Team(player) != team)
        {
            if (Team(player) != 1 || *reinterpret_cast<u32*>(player + 0x6280) - 5 > 1)
                continue;
            const u32& handle = *reinterpret_cast<u32*>(player + 0x6288);
            if (handle != ~0u && Resolve(handle) && Team(Resolve(handle)) != team)
                continue;
        }
        AddRecipient(&filter, player);
    }
    Apply_14103D4A0(hash, self, 0.0f, value, &filter);
    return value;
}
} // namespace src_m3

// --- Merged from zqfr_sound_team_filter.cpp ---
namespace src_m4 {
// Source Engine: Filters entity sounds by team and observer target.

namespace SoundRecipients141041160
{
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
using namespace SoundRecipients141041160;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1415415B0[];

inline SoundRecipients141041160::Filter::~Filter()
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



namespace SoundNameLookup141041160
{
struct Entry
{
    u64 hash;
    u32 next;
    u32 pad;
    float value;
    u32 reserved;
};
struct Table
{
    u8 reserved[0x410];
    Entry entries[(0x24a310 - 0x410) / sizeof(Entry)];

    u32 buckets[8192];
};
extern Table g_Table_165E58260;
extern "C" void Apply_14103D4A0(u64, void*, float, float, void*);
}
using namespace SoundNameLookup141041160;

static FORCEINLINE const Entry* Find(u64 hash)
{
    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
        {
            entry = nullptr;
            break;
        }
        entry = &table.entries[entry->next];
    }

    return entry;
}



struct SoundEntityEntry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" SoundEntityEntry g_SoundEntities_14241F1A8[];
extern "C" void ScriptError_1408DDB70(const char*);
extern "C" __declspec(noalias) bool MatchesSoundTeam_140BB6920(int, int);

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = g_SoundEntities_14241F1A8[handle == ~0u ? 65535 : (handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE int Team(u8* entity)
{
    return *reinterpret_cast<int*>(entity + 0x594);
}

// @decomp va=0x141041160 symbol=EmitSoundToTeam_141041160 status=cleaned name=EmitSoundToTeamFiltered subsys=audio_and_miles
extern "C" DECOMP_NOINLINE float EmitSoundToTeam_141041160(u8* self, const char* name, int team)
{
    if (!self)
    {
        ScriptError_1408DDB70("EmitSoundOnEntityToTeam - null entity");
        return 0.0f;
    }
    u64 hash = 0xcbf29ce484222325ull;
    while (*name)
    {
        u8 c = *name;
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
        ++name;
    }

    const Entry* entry = Find(hash);
    float value = entry ? entry->value : -1.0f;

    Filter filter;
    filter.methods = g_methods_1415415B0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;

    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (!player)
            continue;

        u8* target = player;
        if (Team(player) == 1 && *reinterpret_cast<u32*>(player + 0x6280) - 5 <= 1)
        {
            const u32& handle = *reinterpret_cast<u32*>(player + 0x6288);
            if (handle != ~0u)
            {
                if (u8* observer = Resolve(handle))
                    target = observer;
            }
        }
        if (!MatchesSoundTeam_140BB6920(team, Team(target)))
            continue;
        AddRecipient(&filter, player);
    }
    Apply_14103D4A0(hash, self, 0.0f, value, &filter);
    return value;
}
} // namespace src_m4

// --- Merged from zqsl_occlusion.cpp ---
namespace src_m5 {
namespace
{
using Id = unsigned short;
struct Vec { float x, y, z; };
struct Zone
{
    byte pad[0xacc];
    int adjustment, first, subsequent;
    byte unused[8];
    float floors[32];
    unsigned count;
    byte reserved[12];
    Id parent;
};
extern "C" Zone** g_Zones_16447CB48;
extern "C" int g_NumZones_16447CB60;
extern "C" Id g_ListenerZone_1655FC4E8;
extern "C" Id g_ListenerParent_1655FC4EA;
extern "C" Vec g_Listener_1655B9BB0;
extern "C" bool CrossesZone_140952840(const Vec*, Id);
extern "C" float CopySign_1411B2860(float, float);

static FORCEINLINE Zone* Find(Id id)
{
    return id != 0xffff && g_NumZones_16447CB60 ? g_Zones_16447CB48[id] : nullptr;
}
static FORCEINLINE int Adjustment(Id id)
{
    Zone* zone = Find(id);
    return zone ? zone->adjustment : 0;
}
static FORCEINLINE int Crossings(Id id, const Vec* position)
{
    Zone* zone = Find(id);
    if (!zone)
        return 0;
    int n = 0;
    for (unsigned i = 0; i < zone->count; ++i)
    {
        float floor = zone->floors[i];
        if (CopySign_1411B2860(1.0f, g_Listener_1655B9BB0.z - floor) !=
            CopySign_1411B2860(1.0f, position->z - floor))
            ++n;
    }
    return n;
}
}

// @decomp va=0x140952940 symbol=AdjustOcclusion_140952940 status=cleaned name=AdjustOcclusion subsys=hud_and_rui
extern "C" DECOMP_NOINLINE byte AdjustOcclusion_140952940(Id id, const Vec* position, byte value)
{
    if (!value)
        return 0;
    int amount = value;
    if (g_ListenerZone_1655FC4E8 != id)
        amount += Adjustment(g_ListenerZone_1655FC4E8) + Adjustment(id);
    Zone* listener = Find(g_ListenerParent_1655FC4EA);
    if (listener && (listener->first | listener->subsequent))
    {
        Zone* zone = Find(id);
        Id parent = zone ? zone->parent : 0xffff;
        bool crosses = CrossesZone_140952840(position, parent);
        if (crosses || parent == g_ListenerParent_1655FC4EA)
        {
            int count = Crossings(parent, position);
            if (crosses)
                ++count;
            if (count > 0)
                amount += listener->first + (count - 1) * listener->subsequent;
        }
    }
    amount = amount < 0 ? 0 : amount;
    return amount < 100 ? byte(amount) : 100;
}
} // namespace src_m5
