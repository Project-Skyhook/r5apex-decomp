// @decomp-flags /fp:precise
// Source Engine: Filters entity sounds by team and observer target.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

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
