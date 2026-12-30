// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <float.h>
#include "vscript/script_instance.h"

// --- Merged from sw2_break_and_remove_large.cpp ---
namespace src_u0 {
// Server break glass and remove.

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

namespace GlassEffects
{
struct Glass
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x3dc - 0x234];
    Vector velocity;
    byte gap2[0x450 - 0x3e8];
    Vector origin, angles;
};
extern void CalcPosition_140D00790(Glass*);
extern void CalcVelocity_140D00F10(Glass*);
extern void Remove_140E37010(void*);
static FORCEINLINE const Vector* Origin(Glass* glass)
{
    if (u8(glass->flags >> 11) & 1)
        CalcPosition_140D00790(glass);
    return &glass->origin;
}
static FORCEINLINE const Vector* Angles(Glass* glass)
{
    if (u8(glass->flags >> 11) & 1)
        CalcPosition_140D00790(glass);
    return &glass->angles;
}
static FORCEINLINE const Vector* Velocity(Glass* glass)
{
    if (u8(glass->flags >> 12) & 1)
        CalcVelocity_140D00F10(glass);
    return &glass->velocity;
}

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

// @decomp va=0x140d4db80 symbol=BreakGlassAndRemove_140D4DB80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakGlassAndRemove_140D4DB80(Glass* self)
{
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
    g_Effects_1427B2890.methods->Break(&g_Effects_1427B2890, &filter, Origin(self), Angles(self),
        Velocity(self), Origin(self), 12.0f, 12.0f, 4.0f, 0);
    Remove_140E37010(reinterpret_cast<byte*>(self) + 0x40);
}
} // namespace src_u0

// --- Merged from sw3_break_glass_large.cpp ---
namespace src_u1 {
// Server break glass.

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
} // namespace src_u1

// --- Merged from sw3_drone_level_large.cpp ---
namespace src_u2 {
// Server CNPC_Drone helper: update drone level.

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
    u8 reserved[0x10]; float time; u8 timePad[0x20];
    int maxPlayers;
    int clientCount;
    u8 reserved2[8]; float interval; u8 tickPad[0x30];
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


__declspec(dllexport) float EmitDroneLevelEvent(const Vector* origin, const char* name, u64 phase)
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
    struct Methods
    {
        void* pad[0x3f8/8];
        void* (*GetTarget)(Drone*);
        void* gap[(0xd50 - 0x400) / 8];
        void* (*GetBehavior)(Drone*);
    };
    Methods* methods;
    char pad[0x50];
    short index;
    char gap[0xdc0 - 0x5a];
    bool disabled;
    char gap1[0x5a34 - 0xdc1];
    unsigned flags;
    char gap1b[0x5b40 - 0x5a38];
    int profile;
    char gap2[0x5c54 - 0x5b44];
    float lastThink;
    char gap2b[0x69f0 - 0x5c58];
    bool enabled;
    float level;
    Handle target;
    void SetLevel(float value)
    {
        if (level != value)
        {
            Changed();
            level = value;
        }
    }
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&reinterpret_cast<Edicts*>(g_globals_14D4EC368->data)->flags[index], 0x200);
    }
};
extern const Vector* Origin_140B38600(Drone*);
extern void Update_140EC2E80(Drone*, float, void*);
extern void Base_140E8D480(Drone*);
inline void Emit(Drone* self, const char* name)
{
    const Vector* pos = Origin_140B38600(self);
    if (*name)
        DispatchToPhase_14103E640(nullptr, pos, name, ~0ull);
}
}
using namespace DroneSounds;


// @decomp va=0x140d6f5e0 symbol=UpdateDroneLevel status=cleaned name=CNPC_Drone::vfunc_395 subsys=server_and_world
extern "C" void UpdateDroneLevel(Drone* self)
{
    if (self->enabled && !self->disabled)
    {
        float dt = self->lastThink == FLT_MAX ? 0.1f : g_globals_14D4EC368->time - self->lastThink;
        float interval = g_globals_14D4EC368->interval;
        dt = int(dt / interval + 0.5f) * interval;
        Settings& settings = g_Settings_165E4B850[self->profile];
        float active = settings.target;
        float rate = 1.0f / settings.duration;
        float target = 1.0f;
        if (self->methods->GetTarget(self))
        {
            if (u8(self->flags >> 13) & 1)
                Update_140EC2E80(self, dt, self->methods->GetBehavior(self));
            target = (u8(self->flags >> 6) & 1) ? 0.0f : active;
        }
        float level = self->level;
        if (level > target)
        {
            level -= rate * dt;
            if (level < 0)
            {
                Emit(self, settings.depleted);
                level = 0;
            }
            _ReadWriteBarrier();
            self->SetLevel(level);
        }
        else if (level < target)
        {
            float next = level + rate * dt;
            self->SetLevel(target < next ? target : next);
        }
    }
    Base_140E8D480(self);
}
} // namespace src_u2

// --- Merged from sw3_drone_target_large.cpp ---
namespace src_u3 {
// Server CNPC_Drone helper: drone target changed.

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
} // namespace src_u3

// --- Merged from sw3_path_corner_large.cpp ---
namespace src_u4 {
// Server CPathCorner helper: draw path corner.

using namespace ScriptBinding;

namespace PathCorner
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
struct Globals
{
    u8 pad[0x34];
    int maxClients;
    u8 pad2[0x40];
    u8* entries;
};
extern Globals* globals_14D4EC368;
extern u8* FindPicker_140DC23C0(u8*, void*);

static FORCEINLINE u8* Player()
{
    if (globals_14D4EC368->maxClients < 1)
        return nullptr;
    u8* player = *reinterpret_cast<u8**>(globals_14D4EC368->entries + 0x3c048);
    if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
        return player;
    return nullptr;
}

static DECOMP_NOINLINE bool Match_140CE36B0(const char* pattern, const char* name)
{
    while (*name && *pattern)
    {
        char a = *name, b = *pattern;
        if (a != b)
        {
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b)
                break;
        }
        ++name;
        ++pattern;
    }
    if (!*pattern)
        return !*name;
    if (*pattern == '*')
    {
        while (*++pattern == '*') {}
        if (!*pattern)
            return true;
        while (*name)
        {
            if (Match_140CE36B0(pattern, name))
                return true;
            ++name;
        }
    }
    return false;
}

static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static DECOMP_NOINLINE u8* FindByName_140D37240(void*, u8* current, const char* name, u8* self, u8* activator, u8* caller, void*)
{
    if (!name || !*name)
        return nullptr;
    if (*name == '!')
    {
        if (current)
            return nullptr;
        if (!Compare_140466D30(name + 1, "player"))
            return Player();
        if (!Compare_140466D30(name + 1, "activator"))
            return activator;
        if (!Compare_140466D30(name + 1, "caller"))
            return caller;
        if (!Compare_140466D30(name + 1, "picker"))
        {
            u8* picked = nullptr;
            if (Player())
                picked = FindPicker_140DC23C0(Player(), nullptr);
            return picked;
        }
        return !Compare_140466D30(name + 1, "self") ? self : nullptr;
    }

    for (Entry* entry = Next(current); entry; entry = entry->next)
    {
        if (entry->entity && entry->name &&
            (entry->name == name || Match_140CE36B0(name, entry->name)))
            return entry->entity;
    }
    return nullptr;
}

__declspec(dllexport) u8* FindNamedEntity(u8* current, const char* name, u8* self, u8* activator, u8* caller)
{
    return FindByName_140D37240(g_entities_14241F1A8, current, name, self, activator, caller, nullptr);
}

struct Vector { float x, y, z; };
struct __declspec(align(16)) Matrix { float m[3][4]; };
struct Debug
{
    struct Methods
    {
        void* pad;
        void (*Box)(Debug*, const Matrix&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void* pad2[3];
        void (*Line)(Debug*, const Vector&, const Vector&, int, int, int, bool, float);
    };
    Methods* methods;
};
struct ConVar { char pad[0x6c]; int value; };
extern Debug* g_Debug_14D4ECC50;
extern ConVar* g_Box_14234A6C8;
extern ConVar* g_Line_1427C3E78;
extern Vector g_Zero_167215070;
extern void AngleMatrix_14042CFC0(const Vector&, Matrix&);
extern const Vector& GetOrigin_140B38600(u8*);
extern void Calculate_140D00790(u8*);
extern void DrawBase_140CE57B0(u8*);
inline void DrawBox(const Vector& pos, const Vector& mins, const Vector& maxs)
{
    Matrix mat;
    AngleMatrix_14042CFC0(g_Zero_167215070, mat);
    mat.m[0][3] = pos.x;
    mat.m[1][3] = pos.y;
    mat.m[2][3] = pos.z;
    if (g_Debug_14D4ECC50)
        g_Debug_14D4ECC50->methods->Box(g_Debug_14D4ECC50, mat, mins, maxs, 255, 100, 100, 0, !g_Box_14234A6C8->value, 0.0f);
}
inline void DrawLine(const Vector& start, const Vector& end, int depth, int green)
{
    if (g_Debug_14D4ECC50)
        g_Debug_14D4ECC50->methods->Line(g_Debug_14D4ECC50, start, end, 255, green, 100, !depth, 0.0f);
}
}
using namespace PathCorner;

// @decomp va=0x140d74b80 symbol=DrawPathCorner status=cleaned name=CPathCorner::vfunc_34 subsys=server_and_world
extern "C" void DrawPathCorner(u8* self)
{
    if (self[0x5e0] & 0x24)
    {
        Vector bounds[2];
        bounds[0].z = bounds[0].y = bounds[0].x = 10;
        _ReadWriteBarrier();
        bounds[1].z = bounds[1].y = bounds[1].x = -10;
        if (u8(*reinterpret_cast<unsigned*>(self + 0x230) >> 11) & 1)
            Calculate_140D00790(self);
        DrawBox(*reinterpret_cast<Vector*>(self + 0x450), bounds[1], bounds[0]);
        const char* name = *reinterpret_cast<const char**>(self + 0xd0);
        if (name)
        {
            u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
            if (entity)
                DrawLine(GetOrigin_140B38600(self), GetOrigin_140B38600(entity), g_Line_1427C3E78->value, 100);
        }
        name = *reinterpret_cast<const char**>(self + 0xb18);
        if (name)
        {
            u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
            if (entity)
                DrawLine(GetOrigin_140B38600(self), GetOrigin_140B38600(entity), g_Line_1427C3E78->value, 192);
        }
    }
    DrawBase_140CE57B0(self);
}
} // namespace src_u4

// --- Merged from sw3_player_take_damage_alive_large.cpp ---
namespace src_u5 {
// Server CPlayer player take damage alive.
namespace DamageTaken
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Player
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x234 - 0x5a];
    unsigned flags;
    char gap3[0x488 - 0x238];
    int maxHealth, health;
    char gap4[0x6004 - 0x490];
    float comboTime;
    int comboHealth;
    char gap5[0x6264 - 0x600c];
    unsigned damageBits;
    char gap6[0x69c8 - 0x6268];
    float hitByPlayer, hitByNPC, hitPlayer;
    template<class T>
    __forceinline void Set(T& field, const T& value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct Damage
{
    char pad[0x2c];
    Handle attacker;
    char gap[0x4c - 0x30];
    unsigned type;
};
extern int TakeDamage_140CDB260(Player*, const Damage&);
}
using namespace DamageTaken;

// @decomp va=0x140dbab50 symbol=PlayerTakeDamageAlive status=cleaned name=CPlayer::vfunc_352 subsys=server_and_world
extern "C" int PlayerTakeDamageAlive(Player* self, const Damage& info)
{
    self->damageBits |= info.type;
    int health = self->health;
    if (!TakeDamage_140CDB260(self, info))
        return 0;
    Player* attacker = info.attacker.Get();
    bool npc = attacker && (attacker->flags & 0x2000);
    if (attacker && (attacker->flags & 0x40) && attacker != self)
    {
        Player* player = attacker->methods->IsPlayer(attacker) ? attacker : nullptr;
        player->Set(player->hitPlayer, gpGlobals_14D4EC368->time);
        self->Set(self->hitByPlayer, gpGlobals_14D4EC368->time);
    }
    else if (npc)
        self->Set(self->hitByNPC, gpGlobals_14D4EC368->time);
    float time = gpGlobals_14D4EC368->time;
    if (time - self->comboTime > 1.0f || health == self->maxHealth)
        self->Set(self->comboHealth, health);
    self->Set(self->comboTime, time);
    return 1;
}
} // namespace src_u5

// --- Merged from sw3_search_path_large.cpp ---
namespace src_u6 {
// Server CSearchPath helper: draw search path.

using namespace ScriptBinding;

namespace SearchPath
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
struct Globals
{
    u8 pad[0x34];
    int maxClients;
    u8 pad2[0x40];
    u8* entries;
};
extern Globals* globals_14D4EC368;
extern u8* FindPicker_140DC23C0(u8*, void*);

static FORCEINLINE u8* Player()
{
    if (globals_14D4EC368->maxClients < 1)
        return nullptr;
    u8* player = *reinterpret_cast<u8**>(globals_14D4EC368->entries + 0x3c048);
    if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
        return player;
    return nullptr;
}

static DECOMP_NOINLINE bool Match_140CE36B0(const char* pattern, const char* name)
{
    while (*name && *pattern)
    {
        char a = *name, b = *pattern;
        if (a != b)
        {
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b)
                break;
        }
        ++name;
        ++pattern;
    }
    if (!*pattern)
        return !*name;
    if (*pattern == '*')
    {
        while (*++pattern == '*') {}
        if (!*pattern)
            return true;
        while (*name)
        {
            if (Match_140CE36B0(pattern, name))
                return true;
            ++name;
        }
    }
    return false;
}

static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static DECOMP_NOINLINE u8* FindByName_140D37240(void*, u8* current, const char* name, u8* self, u8* activator, u8* caller, void*)
{
    if (!name || !*name)
        return nullptr;
    if (*name == '!')
    {
        if (current)
            return nullptr;
        if (!Compare_140466D30(name + 1, "player"))
            return Player();
        if (!Compare_140466D30(name + 1, "activator"))
            return activator;
        if (!Compare_140466D30(name + 1, "caller"))
            return caller;
        if (!Compare_140466D30(name + 1, "picker"))
        {
            u8* picked = nullptr;
            if (Player())
                picked = FindPicker_140DC23C0(Player(), nullptr);
            return picked;
        }
        return !Compare_140466D30(name + 1, "self") ? self : nullptr;
    }

    for (Entry* entry = Next(current); entry; entry = entry->next)
    {
        if (entry->entity && entry->name &&
            (entry->name == name || Match_140CE36B0(name, entry->name)))
            return entry->entity;
    }
    return nullptr;
}

__declspec(dllexport) u8* FindNamedEntity(u8* current, const char* name, u8* self, u8* activator, u8* caller)
{
    return FindByName_140D37240(g_entities_14241F1A8, current, name, self, activator, caller, nullptr);
}

struct Vector { float x, y, z; };
struct __declspec(align(16)) Matrix { float m[3][4]; };
struct Debug
{
    struct Methods
    {
        void* pad;
        void (*Box)(Debug*, const Matrix&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void* pad2[3];
        void (*Line)(Debug*, const Vector&, const Vector&, int, int, int, bool, float);
    };
    Methods* methods;
};
struct ConVar { char pad[0x6c]; int value; };
extern Debug* g_Debug_14D4ECC50;
extern ConVar* g_Box_14234A6C8;
extern ConVar* g_Line_1427C3E78;
extern Vector g_Zero_167215070;
extern void AngleMatrix_14042CFC0(const Vector&, Matrix&);
extern const Vector& GetOrigin_140B38600(u8*);
extern void Calculate_140D00790(u8*);
extern void DrawBase_140CE57B0(u8*);
inline void DrawBox(const Vector& pos, const Vector& mins, const Vector& maxs)
{
    Matrix mat;
    AngleMatrix_14042CFC0(g_Zero_167215070, mat);
    mat.m[0][3] = pos.x;
    mat.m[1][3] = pos.y;
    mat.m[2][3] = pos.z;
    if (g_Debug_14D4ECC50)
        g_Debug_14D4ECC50->methods->Box(g_Debug_14D4ECC50, mat, mins, maxs, 255, 100, 200, 0, !g_Box_14234A6C8->value, 0.0f);
}
inline void DrawLine(const Vector& start, const Vector& end, int depth)
{
    if (g_Debug_14D4ECC50)
        g_Debug_14D4ECC50->methods->Line(g_Debug_14D4ECC50, start, end, 255, 100, 200, !depth, 0.0f);
}
}
using namespace SearchPath;

// @decomp va=0x140d75a20 symbol=DrawSearchPath status=cleaned name=CSearchPath::vfunc_34 subsys=server_and_world
extern "C" void DrawSearchPath(u8* self)
{
    if (self[0x5e0] & 0x24)
    {
        Vector bounds[2];
        bounds[0].z = bounds[0].y = bounds[0].x = 10;
        _ReadWriteBarrier();
        bounds[1].z = bounds[1].y = bounds[1].x = -10;
        if (u8(*reinterpret_cast<unsigned*>(self + 0x230) >> 11) & 1)
            Calculate_140D00790(self);
        DrawBox(*reinterpret_cast<Vector*>(self + 0x450), bounds[1], bounds[0]);
        const char* name = *reinterpret_cast<const char**>(self + 0xd0);
        if (name)
        {
            u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
            if (entity)
                DrawLine(GetOrigin_140B38600(self), GetOrigin_140B38600(entity), g_Line_1427C3E78->value);
        }
    }
    DrawBase_140CE57B0(self);
}
} // namespace src_u6

// --- Merged from sw3_setup_parents_large.cpp ---
namespace src_u7 {
// Server setup parents for spawn list.

using namespace ScriptBinding;

namespace SpawnList
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
struct Globals
{
    u8 pad[0x34];
    int maxClients;
    u8 pad2[0x40];
    u8* entries;
};
extern Globals* globals_14D4EC368;
extern u8* FindPicker_140DC23C0(u8*, void*);

static FORCEINLINE u8* Player()
{
    if (globals_14D4EC368->maxClients < 1)
        return nullptr;
    u8* player = *reinterpret_cast<u8**>(globals_14D4EC368->entries + 0x3c048);
    if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
        return player;
    return nullptr;
}

static DECOMP_NOINLINE bool Match_140CE36B0(const char* pattern, const char* name)
{
    while (*name && *pattern)
    {
        char a = *name, b = *pattern;
        if (a != b)
        {
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b)
                break;
        }
        ++name;
        ++pattern;
    }
    if (!*pattern)
        return !*name;
    if (*pattern == '*')
    {
        while (*++pattern == '*') {}
        if (!*pattern)
            return true;
        while (*name)
        {
            if (Match_140CE36B0(pattern, name))
                return true;
            ++name;
        }
    }
    return false;
}

static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static DECOMP_NOINLINE u8* FindByName_140D37240(void*, u8* current, const char* name, u8* self, u8* activator, u8* caller, void*)
{
    if (!name || !*name)
        return nullptr;
    if (*name == '!')
    {
        if (current)
            return nullptr;
        if (!Compare_140466D30(name + 1, "player"))
            return Player();
        if (!Compare_140466D30(name + 1, "activator"))
            return activator;
        if (!Compare_140466D30(name + 1, "caller"))
            return caller;
        if (!Compare_140466D30(name + 1, "picker"))
        {
            u8* picked = nullptr;
            if (Player())
                picked = FindPicker_140DC23C0(Player(), nullptr);
            return picked;
        }
        return !Compare_140466D30(name + 1, "self") ? self : nullptr;
    }

    for (Entry* entry = Next(current); entry; entry = entry->next)
    {
        if (entry->entity && entry->name &&
            (entry->name == name || Match_140CE36B0(name, entry->name)))
            return entry->entity;
    }
    return nullptr;
}

__declspec(dllexport) u8* FindNamedEntity(u8* current, const char* name, u8* self, u8* activator, u8* caller)
{
    return FindByName_140D37240(g_entities_14241F1A8, current, name, self, activator, caller, nullptr);
}

struct Entity
{
    struct Methods { void* pad[31]; void (*SetParent)(Entity*, Entity*, int); };
    Methods* methods;
    char pad[0x50];
    short index;
    char gap[0x478 - 0x5a];
    const char* parent;
};
struct Spawn
{
    Entity* entity;
    int depth, order;
    Entity* deferredParent;
    const char* attachment;
};
struct StringPool;
extern StringPool g_Pool_1657893A8;
extern const char* Pool_14047BDA0(StringPool*, const char*);
extern const char* FindChar_14119E744(const char*, int);
inline const char* String(const char* name) { return name ? name : ""; }
inline Entity* Find(const char* name)
{
    return reinterpret_cast<Entity*>(FindByName_140D37240(g_entities_14241F1A8, nullptr, String(name), nullptr, nullptr, nullptr, nullptr));
}
inline const char* NextToken(char* out, const char* text)
{
    if (!text || !*text)
    {
        *out = 0;
        return nullptr;
    }
    while (*text != ',' && *text)
        *out++ = *text++;
    *out = 0;
    if (!*text)
        return text;
    return ++text;
}
inline const char* Pooled(const char* text)
{
    if (*text)
    {
        const char* pooled = Pool_14047BDA0(&g_Pool_1657893A8, text);
        if (!pooled || !*pooled)
            return nullptr;
        return pooled;
    }
    return nullptr;
}
}
using namespace SpawnList;

// @decomp va=0x140d670c0 symbol=SetupParentsForSpawnList status=cleaned name=SetupParentsForSpawnList subsys=server_and_world
extern "C" void SetupParentsForSpawnList(int count, Spawn* list)
{
    for (int i = count - 1; i >= 0; --i)
    {
        Entity* entity = list[i].entity;
        if (!entity)
            continue;
        if (FindChar_14119E744(String(entity->parent), ','))
        {
            char token[256];
            const char* attachment = NextToken(token, String(entity->parent));
            entity->parent = Pooled(token);
            list[i].deferredParent = Find(entity->parent);
            list[i].attachment = attachment;
        }
        else
        {
            Entity* parent = Find(entity->parent);
            if (parent && parent->index != -1)
                entity->methods->SetParent(entity, parent, -1);
        }
    }
}
} // namespace src_u7

struct CBaseEntity;

struct CameraEntityHandle
{
    unsigned value;
    CameraEntityHandle& operator=(CBaseEntity* entity);

    FORCEINLINE CBaseEntity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        int index = value == ~0u ? 65535 : int(value & 65535);
        const auto& entry = src_u6::SearchPath::g_entities_14241F1A8[index];
        return entry.serial == value >> 16 ? reinterpret_cast<CBaseEntity*>(entry.entity) : nullptr;
    }
};

struct CBaseEntity
{
    virtual void Spawn();
    CameraEntityHandle handle;
    u8 pad[0xb10 - 12];
};

struct CPointCamera : CBaseEntity {};

struct CInfoCameraLink : CBaseEntity
{
    CameraEntityHandle camera, target;
    const char* name;
};

FORCEINLINE CameraEntityHandle& CameraEntityHandle::operator=(CBaseEntity* entity)
{
    if (entity)
        *this = entity->handle;
    else
        value = ~0u;
    return *this;
}

// @decomp va=0x140d65a50 size=181 symbol=LinkCamera status=cleaned name=CInfoCameraLink::LinkCamera subsys=server_and_world
extern "C" void LinkCamera(CInfoCameraLink* self, const char* name)
{
    using namespace src_u6::SearchPath;
    auto* entity = reinterpret_cast<CBaseEntity*>(
        FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr));
    if (entity)
    {
        self->camera = dynamic_cast<CPointCamera*>(entity);
        if (self->camera.Get())
            self->name = name && *name ? name : nullptr;
    }
}
