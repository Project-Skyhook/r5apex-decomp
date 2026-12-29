// @decomp-flags /fp:precise
// Plays a sound at a world position for one recipient.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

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
