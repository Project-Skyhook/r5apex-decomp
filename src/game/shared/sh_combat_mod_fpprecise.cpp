// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cstring>
#include <intrin.h>

// --- Merged from agq4_trace_volume_test.cpp ---
namespace src_m0 {
// Oriented and vertical capsule trace volume test.

namespace
{
struct Entity { void* methods; };
struct EntityEntry { Entity* entity; u32 serial; byte pad[20]; };
struct Vector { float x, y, z; };
}
extern "C" EntityEntry g_Entries_141F33F58[];
extern "C" const Vector& Position_1409FDAC0(byte*);
extern "C" const Vector& Rotation_1409FDC10(byte*);
extern "C" void AngleVectors_14042C3A0(const Vector*, Vector*, Vector*, Vector*);
extern "C" bool TestOriented_14031B990(void*, const Vector*, const Vector*, float, float, void*);
extern "C" bool TestVertical_14031BEF0(void*, const Vector*, float, float, void*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool IsOriented(byte* self)
{
    Entity* parent = Resolve(Field<u32>(self, 0x118));
    using Method = bool(*)(Entity*);
    return parent && reinterpret_cast<Method*>(parent->methods)[0x5f0 / 8](parent);
}

static FORCEINLINE void GetOrientation(byte* self, Vector* angles)
{
    Entity* owner = Resolve(Field<u32>(self, 0x43c));
    Entity* parent = Resolve(Field<u32>(self, 0x118));
    if (owner && parent)
    {
        using Orient = void(*)(Entity*, Vector*);
        reinterpret_cast<Orient*>(owner->methods)[0x648 / 8](owner, angles);
    }
    else
    {
        *angles = { 0.f, Rotation_1409FDC10(self).y, 0.f };
    }
}

// @decomp va=0x1409fc410 symbol=TraceVolumeTest_1409FC410 status=cleaned name=sub_1409fc410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TraceVolumeTest_1409FC410(byte* self, void* ray, void* trace)
{
    struct { Vector angles; int pad0; Vector up; } frame;
    if (IsOriented(self))
    {
        const Vector& __restrict origin = Position_1409FDAC0(self);
        Vector center = origin;
        GetOrientation(self, &frame.angles);
        if (!(byte(Field<u32>(self, 0x94) >> 4) & 1))
        {
            AngleVectors_14042C3A0(&frame.angles, nullptr, nullptr, &frame.up);
            float height = Field<float>(self, 0xa08);
            center.x += frame.up.x * .5f * height;
            center.y += frame.up.y * .5f * height;
            center.z += frame.up.z * .5f * height;
        }
        return TestOriented_14031B990(ray, &center, &frame.angles, Field<float>(self, 0xa04), Field<float>(self, 0xa08), trace);
    }
    const Vector& __restrict p = Position_1409FDAC0(self);
    frame.angles = p;
    float height = Field<float>(self, 0xa08);
    float z = byte(Field<u32>(self, 0x94) >> 4) & 1 ? frame.angles.z : height * .5f + frame.angles.z;
    frame.up = { frame.angles.x, frame.angles.y, z };
    return TestVertical_14031BEF0(ray, &frame.up, Field<float>(self, 0xa04), height, trace);
}
} // namespace src_m0

// --- Merged from sc3_is_weapon_ready.cpp ---
namespace src_m1 {
// Weapon script binding: returns whether the weapon cooldown has elapsed.

namespace Sc3WeaponReady
{
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 gap[8];
    int hasError;
};

struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};

struct Globals
{
    u8 pad[0x28];
    float curtime;
};

extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" bool GetEntity_1410586E0(VM* vm, u8** out);
extern "C" void PushBool_141061CD0(VM* vm, u32 val);
extern "C" bool PopPendingError_141055B50(void* handler, VM* vm);
}
using namespace Sc3WeaponReady;

// @decomp va=0x141025550 symbol=SQ_IsWeaponReady_141025550 status=cleaned name=sub_141025550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_IsWeaponReady_141025550(VM* vm)
{
    u8* ent;
    if (!GetEntity_1410586E0(vm, &ent))
        return -1;
    float a = *reinterpret_cast<float*>(ent + 0x11f8);
    float b = *reinterpret_cast<float*>(ent + 0x11fc);
    float readyTime = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
    PushBool_141061CD0(vm, g_pGlobals_14D4EC368->curtime >= readyTime ? 1u : 0u);
    SharedState* ss = vm->shared;
    if (!ss->hasError)
        return 1;
    PopPendingError_141055B50(ss->errorHandler, vm);
    return -1;
}
} // namespace src_m1

// --- Merged from zqwc_emit_fade.cpp ---
namespace src_m2 {
// Emit an entity sound to a single listener after validating the fade time.

namespace FadeInRecipients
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
using namespace FadeInRecipients;

extern "C" void DestroyVectorOwner_140E012D0(Filter*);
extern "C" void* g_methods_1414DB620[];

inline FadeInRecipients::Filter::~Filter()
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



namespace FadeInNameLookup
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
using namespace FadeInNameLookup;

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

// @decomp va=0x14103fdc0 symbol=EmitSoundToPlayerWithFadeIn_14103FDC0 status=cleaned name=EmitSoundToPlayerWithFadeIn subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float EmitSoundToPlayerWithFadeIn_14103FDC0(u8* self, u8* player, const char* name, float fadeTime)
{
    if (!player || !(*reinterpret_cast<PlayerMethods**>(player))->IsPlayer(player))
        player = nullptr;
    if (!self)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityOnlyToPlayerWithFadeIn - null entity");
        return 0.0f;
    }
    if (!player)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityOnlyToPlayerWithFadeIn - null player");
        return 0.0f;
    }
    if (fadeTime < 0.0f)
    {
        ScriptError_1408DDB70("ScriptEmitSoundOnEntityOnlyToPlayerWithFadeIn - negative fadeTime");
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

    Apply_14103D4A0(hash, self, 0.f, value, &filter);
    return value;
}
} // namespace src_m2

// --- Merged from zqwc_titan_soul.cpp ---
namespace src_m3 {
// Titan NPC: constructs and initializes a TitanSoul entity and its vtable.

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct TitanSoul
{
    void* table;
    char pad[0x50];
    volatile short index;
    char pad5a[0xb10 - 0x5a];
    volatile int id;
    byte reserved[0x28];
    volatile int state;
    byte pad40[0x13];
    volatile bool active;
    volatile int values[5];
    byte gap[8];
    struct Timed
    {
        void* volatile table;
        int index;
        volatile float data[3];
    } timed[10];
    struct Endless
    {
        void* volatile table;
        int index;
        float strength;
    } endless[10];
    volatile unsigned handle;
};
struct TitanSoulList
{
    TitanSoul** memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual TitanSoul** Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual TitanSoul** Reallocate(TitanSoul** memory, unsigned long long size) = 0;
};
}
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" void* g_TitanSoulTable_1415B0140[];
extern "C" void InitBase_140CE3770(TitanSoul*, int);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" TitanSoulList g_TitanSoulList_165C19898;

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(TitanSoulList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 current = _mm_cvtsi128_si64(_mm_cvtsi64_si128(list.capacity));
    s64 needed = extra + current;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.memory)
        list.memory = static_cast<TitanSoul**>(Memory()->Reallocate(list.memory, list.capacity * sizeof(TitanSoul*)));
    else
    {
        size_t bytes = list.capacity * sizeof(TitanSoul*);
        list.memory = static_cast<TitanSoul**>(Memory()->Allocate(bytes));
    }
}

struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" void* g_Timed_1414EFA10[];
extern "C" void* g_Endless_1414EB460[];

static FORCEINLINE void Changed(TitanSoul* self)
{
    short index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[index], 0x200);
}

// @decomp va=0x141035990 symbol=InitTitanSoul_141035990 status=cleaned name=InitTitanSoul subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE TitanSoul* InitTitanSoul_141035990(TitanSoul* self)
{
    InitBase_140CE3770(self, 0);
    self->table = g_TitanSoulTable_1415B0140;
    self->id = -1;
    self->state = 0;
    self->active = true;
    Changed(self);
    _ReadWriteBarrier();
    *reinterpret_cast<volatile u64*>(&self->values[0]) = 0;
    self->timed[0].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->values[2]) = 0;
    self->timed[1].table = g_Timed_1414EFA10;
    self->values[4] = 0;
    self->timed[2].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[0].data[0]) = 0;
    self->timed[3].table = g_Timed_1414EFA10;
    self->timed[0].data[2] = 0.f;
    self->timed[4].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[1].data[0]) = 0;
    self->timed[5].table = g_Timed_1414EFA10;
    self->timed[1].data[2] = 0.f;
    self->timed[6].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[2].data[0]) = 0;
    self->timed[7].table = g_Timed_1414EFA10;
    self->timed[2].data[2] = 0.f;
    self->timed[8].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[3].data[0]) = 0;
    self->timed[9].table = g_Timed_1414EFA10;
    self->timed[3].data[2] = 0.f;
    *reinterpret_cast<volatile u64*>(&self->timed[4].data[0]) = 0;
    self->timed[4].data[2] = 0.f;
    self->endless[0].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[5].data[0]) = 0;
    self->endless[1].table = g_Endless_1414EB460;
    self->timed[5].data[2] = 0.f;
    self->endless[2].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[6].data[0]) = 0;
    self->endless[3].table = g_Endless_1414EB460;
    self->timed[6].data[2] = 0.f;
    self->endless[4].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[7].data[0]) = 0;
    self->endless[5].table = g_Endless_1414EB460;
    self->timed[7].data[2] = 0.f;
    self->endless[6].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[8].data[0]) = 0;
    self->endless[7].table = g_Endless_1414EB460;
    self->timed[8].data[2] = 0.f;
    self->endless[8].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[9].data[0]) = 0;
    self->endless[9].table = g_Endless_1414EB460;
    self->timed[9].data[2] = 0.f;
    self->handle = ~0u;
    TitanSoulList& list = g_TitanSoulList_165C19898;
    int index = list.count;
    long long amount = index + 1 - list.capacity;

    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    list.memory[index] = self;
    unsigned handle = self->handle;
    if (handle != ~0u)
    {
        EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16 && entry.entity)
        {
            Changed(self);
            self->handle = ~0u;
        }
    }
    return self;
}
} // namespace src_m3
