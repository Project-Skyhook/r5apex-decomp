// Server CNPC_Drone helper: drone target changed.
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
    u8 pad2[6];
    bool missing;
    u64 hash;
    float duration;
    ~Filter();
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
extern "C" void BuildFilter_14103E3D0(Filter*, const Vector*, EventData*);

struct EventSystem
{
    virtual void Dispatch(bool, int, u64, int, int, const Vector*, float, bool, Filter*) = 0;
};
extern "C" EventSystem* g_events_14D4EC4C0;
extern "C" u8* g_state_1427D6EE8;

static DECOMP_NOINLINE float DispatchToPhase_14103E640(void*, const Vector* origin, const char* name, u64 phase)
{
    alignas(16) Filter filter;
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


__declspec(dllexport) float EmitDroneEvent(const Vector* origin, const char* name, u64 phase)
{
    return DispatchToPhase_14103E640(nullptr, origin, name, phase);
}

namespace DroneSounds
{
struct Entity { void* methods; unsigned handle; };
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Settings
{
    char pad[0x1b7c];
    char start[80], stop[80], activated[80], depleted[80], deactivated[80];
    char gap[0x1dfc - 0x1d0c];
    float duration, target;
    char tail[12];
};
extern Settings* g_Settings_165E4B850;
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Drone
{
    char pad[0x58];
    short index;
    char gap[0x5b40 - 0x5a];
    int profile;
    char gap2[0x69f0 - 0x5b44];
    bool enabled;
    float level;
    Handle target;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&reinterpret_cast<Edicts*>(g_globals_14D4EC368->data)->flags[index], 0x200);
    }
};
extern const Vector* Origin_140B38600(Drone*);
extern void Stop_14103F630(Drone*, const char*);
extern void Start_14103EAB0(Drone*, const char*);
extern void Base_140EA4490(Drone*, Entity*, Entity*);
inline void Emit(Drone* self, const char* name)
{
    const Vector* pos = Origin_140B38600(self);
    if (*name)
        DispatchToPhase_14103E640(nullptr, pos, name, ~0ull);
}
}
using namespace DroneSounds;

// @decomp va=0x140d6f280 symbol=DroneTargetChanged status=cleaned name=CNPC_Drone::vfunc_425 subsys=server_and_world
extern "C" void DroneTargetChanged(Drone* self, Entity* previous, Entity* current)
{
    if (!self->enabled)
        return;
    if (self->target.Get() != current)
    {
        self->Changed();
        if (current)
            self->target.value = current->handle;
        else
            self->target.value = ~0u;
    }
    Settings& settings = g_Settings_165E4B850[self->profile];
    if (!previous && current)
    {
        if (*settings.start)
            Stop_14103F630(self, settings.start);
        if (self->enabled)
        {
            if (self->level > 0)
                Emit(self, settings.activated);
            if (*settings.stop)
                Start_14103EAB0(self, settings.stop);
        }
    }
    else if (!current)
    {
        if (*settings.stop)
            Stop_14103F630(self, settings.stop);
        if (self->enabled)
        {
            Emit(self, settings.deactivated);
            if (*settings.start)
                Start_14103EAB0(self, settings.start);
        }
    }
    Base_140EA4490(self, previous, current);
}
