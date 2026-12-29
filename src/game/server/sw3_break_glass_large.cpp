// Server break glass.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace CombatRecipients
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
struct SoundFilter : Filter
{
    bool missing;
    u64 hash;
    float duration;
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
using namespace CombatRecipients;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1415B3F68[];


inline CombatRecipients::Filter::~Filter()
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

struct EventData;
extern "C" EventData* LookupEvent_14103E210(const char*, u64*, float*);
extern "C" void BuildFilter_14103E3D0(SoundFilter*, const Vector*, EventData*);

struct EventSystem
{
    virtual void Dispatch(bool, int, u64, int, int, const Vector*, float, bool, Filter*) = 0;
};
extern "C" EventSystem* g_events_14D4EC4C0;
extern "C" u8* g_state_1427D6EE8;

static DECOMP_NOINLINE float DispatchToPhase_14103E640(void*, const Vector* origin, const char* name, u64 phase)
{
    alignas(16) SoundFilter filter;
    filter.methods = g_methods_1415B3F68;
    filter.growSize = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    filter.duration = 0.f;
    EventData* event = LookupEvent_14103E210(name, &filter.hash, &filter.duration);
    BuildFilter_14103E3D0(&filter, origin, event);
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        u8* player = GetPlayer(g_globals_14D4EC368, i);
        if (player && (*reinterpret_cast<u64*>(player + 0xae8) & phase))
            AddRecipient(&filter, player);
    }
    if (filter.missing)
        return 0.f;
    if (!*reinterpret_cast<int*>(g_state_1427D6EE8 + 0x6c))
        g_events_14D4EC4C0->Dispatch(true, 0, filter.hash, 0, 0, origin, 0.f, filter.duration <= 0.f || filter.duration >= 5.f, &filter);
    return filter.duration;
}


__declspec(dllexport) float EmitGlassEvent(const Vector* origin, const char* name, u64 phase)
{
    return DispatchToPhase_14103E640(nullptr, origin, name, phase);
}

namespace GlassEffects
{
struct Glass
{
    char pad[0xae8];
    u64 phase;
    char gap[0xc48 - 0xaf0];
    int material;
};
struct Effects
{
    struct Methods
    {
        void* pad[12];
        void (*Break)(Effects*, Filter*, const Vector*, const Vector*, const Vector*, const Vector*, float, float, float, int);
    };
    Methods* methods;
};
extern Effects g_Effects_1427B2890;
extern void* g_methods_1414DC080[];
}
using namespace GlassEffects;

// @decomp va=0x140d514d0 symbol=BreakGlass status=cleaned name=BreakGlass subsys=server_and_world
extern "C" void BreakGlass(Glass* self, const Vector& origin, const Vector& angles,
    const Vector& velocity, const Vector& force, float width, float height, int)
{
    Vector position = origin;
    Vector speed = velocity;
    Filter filter;
    filter.methods = g_methods_1414DC080;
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
    filter.delay = true;
    g_Effects_1427B2890.methods->Break(&g_Effects_1427B2890, &filter, &position, &angles, &speed, &force,
        width, height, 4.0f, self->material);
    DispatchToPhase_14103E640(nullptr, &origin, "Breakable.MatGlass", self->phase);
}
