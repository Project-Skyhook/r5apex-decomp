// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <math.h>

// --- Merged from zqsw_assets.cpp ---
namespace src_m0 {
// Server world: precaches model and asset fields referenced by settings.

namespace ScriptPrecache
{
struct Field
{
    u8 pad[17];
    u8 flags;
    u16 unknown;
    u16 offset;
    u8 tail[10];
};
struct Table;
struct TableMethods
{
    void* pad[8];
    int (*AddString)(Table*, bool, const char*, int, const void*);
};
struct Table { TableMethods* methods; };
struct Resource { u8 data[8]; };
struct OptionalResource { Resource value; bool active; u8 pad; };
struct Settings
{
    u32 id;
    bool cached;
    char pad[0x6f3];
    char strings[0xc08];
    u8 fields[0x1150];
    Resource resources[1056];
    u32 count;
    int reserved;
    OptionalResource first, second, third;
};
extern "C" Field g_fields_165C41D60[];
extern "C" Table* g_table_14D4EC398;
extern "C" Table* g_table_14D4EC378;
extern "C" void Precache_140CFDCC0(const char*);
extern "C" void PrecacheResource_140C79D00(Settings*, Resource*);
extern "C" void RegisterResource_140C79C60(Settings*, Resource*);
}
using namespace ScriptPrecache;

// @decomp va=0x140c79df0 symbol=PrecacheSettings_140C79DF0 status=cleaned name=PrecacheSettings subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheSettings_140C79DF0(Settings* self)
{
    if (self->cached)
        return;

    const u32 zero = 0;
    u64 i = 934 * sizeof(Field);
    do
    {
        Field& field = (*reinterpret_cast<Field*>(reinterpret_cast<u8*>(g_fields_165C41D60) + i));
        const char* value = *reinterpret_cast<const char**>(self->fields + field.offset);
        if (*value == zero)
        {
            i += sizeof(Field);
            continue;
        }
        Table* table;
        if (field.flags & 4)
            table = g_table_14D4EC398;
        else if (field.flags & 8)
            table = g_table_14D4EC378;
        else
        {
            if (field.flags & 16)
                Precache_140CFDCC0(value);
            i += sizeof(Field);
            continue;
        }
        table->methods->AddString(table, true, value, -1, nullptr);
        i += sizeof(Field);
    } while (i < 984 * sizeof(Field));

    if (self->first.active)
        PrecacheResource_140C79D00(self, &self->first.value);
    if (self->second.active)
        PrecacheResource_140C79D00(self, &self->second.value);
    if (self->third.active)
        PrecacheResource_140C79D00(self, &self->third.value);
    for (u32 i = zero; i < self->count; ++i)
        PrecacheResource_140C79D00(self, &self->resources[i]);

    for (u64 i = 931 * sizeof(Field); i <= 933 * sizeof(Field); i += sizeof(Field))
    {
        u16 offset = *reinterpret_cast<u16*>(self->fields + (*reinterpret_cast<Field*>(reinterpret_cast<u8*>(g_fields_165C41D60) + i)).offset);
        if (offset)
            Precache_140CFDCC0(self->strings + offset);
    }

    if (self->first.active)
        RegisterResource_140C79C60(self, &self->first.value);
    if (self->second.active)
        RegisterResource_140C79C60(self, &self->second.value);
    if (self->third.active)
        RegisterResource_140C79C60(self, &self->third.value);
    for (u32 i = zero; i < self->count; ++i)
        RegisterResource_140C79C60(self, &self->resources[i]);
    self->cached = true;
}
} // namespace src_m0

// --- Merged from zqsw_beampoints.cpp ---
namespace src_m1 {
// Server world: broadcasts a beam-points temporary effect to recipients.

namespace BeamBroadcast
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
using namespace BeamBroadcast;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1414DC080[];

inline BeamBroadcast::Filter::~Filter()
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

struct Effects
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void BeamPoints(Filter*, const Vector*, const Vector*, int, int, int, int,
                            float, float, float, int, float, int, int, int, int, int);
};
extern "C" byte g_Effects_1427B2890[];
struct Beam
{
    byte pad[0xe0];
    byte color[4];
    byte gap[0xb10 - 0xe4];
    float frameRate;
    byte reserved[0xbc4 - 0xb14];
    int model;
    byte reserved2[0xbd8 - 0xbc8];
    float life, width, amplitude;
    int speed;
    byte reserved3[0xbf8 - 0xbe8];
    int frame;
};

// @decomp va=0x140d41af0 symbol=BeamPoints_140D41AF0 status=cleaned name=BeamPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE void BeamPoints_140D41AF0(Beam* beam, const Vector* start, const Vector* end)
{
    Filter filter;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    reinterpret_cast<Effects*>(g_Effects_1427B2890)->BeamPoints(&filter, start, end, beam->model, 0, beam->frame, int(beam->frameRate),
        beam->life, beam->width, beam->width, 0, beam->amplitude, beam->color[0], beam->color[1],
        beam->color[2], beam->color[3], beam->speed);
}
} // namespace src_m1

// --- Merged from zqsw_blended_motor.cpp ---
namespace src_m2 {
// ---------------------------------------------------------------------------
// Server blended motor destruction
// ---------------------------------------------------------------------------

struct IMemAllocMotor
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocMotor* g_pMemAlloc_14D40B538;
extern "C" IMemAllocMotor* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocMotor* GetMemAllocMotor()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemMotor
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                auto* alloc = g_pMemAlloc_14D40B538;
                T* memory = m_pMemory;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    memory = m_pMemory;
                    g_pMemAlloc_14D40B538 = alloc;
                }
                alloc->Free(memory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVecMotor
{
    UtlMemMotor<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct BlendedMotor
{
    byte base[0x100];
    UtlVecMotor<u8> m_Vec0;
    UtlVecMotor<u8> m_Vec1;
};
extern "C" void DestroyBase_140D2A600(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

// @decomp va=0x140d53dc0 symbol=DestroyMotor_140D53DC0 status=cleaned name=CAI_BlendedMotor::vfunc_1 subsys=server_and_world
extern "C" void* DestroyMotor_140D53DC0(BlendedMotor* pThis, u32 flags)
{
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    DestroyBase_140D2A600(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocMotor()->Free(pThis);
        else
            FreeSized_1401B3280(pThis, 0x1b8);
    }
    return pThis;
}
} // namespace src_m2

// --- Merged from zqsw_body.cpp ---
namespace src_m3 {
// Append a physics summary and link the other bodies of a compound entity.

namespace ImpactSummaries
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Body;
struct Entity
{
    struct Methods { void* pad[0x5b8/8]; int (*GetBodies)(Entity*, Body**, int); }* methods;
};
struct Body
{
    struct Methods
    {
        void* pad[0x70/8];
        Entity* (*Owner)(Body*);
        void* gap[(0x148-0x78)/8];
        void (*Velocity)(Body*, Vector*, Vector*);
    }* methods;
};
struct Summary
{
    Vector linear, angular;
    Body* body;
    float strength;
    short next;
    u16 flags;
};
struct Owner { byte pad[0x130]; CUtlVector<Summary> summaries; };
}
using namespace ImpactSummaries;

// @decomp va=0x140d7a8a0 symbol=Add_140D7A8A0 status=cleaned name=PhysicsSummary_Add subsys=server_and_world
extern "C" DECOMP_NOINLINE int Add_140D7A8A0(Owner* self, Body* body, float strength, const Vector* linear, const Vector* angular, bool includeOthers)
{
    int index = self->summaries.AddToTail();
    Summary& item = self->summaries.m_Memory.m_pMemory[index];
    item.body = body;
    item.linear = *linear;
    item.angular = *angular;
    item.strength = strength;
    item.flags = 0;
    item.next = -1;
    if (includeOthers)
    {
        Entity* entity = body->methods->Owner(body);
        if (entity)
        {
            Body* bodies[1024];
            const int count = entity->methods->GetBodies(entity, bodies, 1024);
            if (count > 1)
            {
                int previous = index;
                for (s64 i = 0; i < count; ++i)
                {
                    if (bodies[i] == body)
                        continue;
                    Vector v, w;
                    bodies[i]->methods->Velocity(bodies[i], &v, &w);
                    int next = Add_140D7A8A0(self, bodies[i], strength, &v, &w, false);
                    self->summaries.m_Memory.m_pMemory[previous].next = short(next);
                    previous = next;
                }
            }
        }
    }
    return index;
}
} // namespace src_m3

// --- Merged from zqsw_breaktouch.cpp ---
namespace src_m4 {
// Handle an entity impact and schedule a delayed touch response.
namespace BreakTouch
{
struct Vec {float x, y, z;};
struct Entity;
struct Damage {u64 values[16];};
struct Table
{
    byte pad[0x1f8];
    void (*TakeDamage)(Entity*, Damage*);
    byte gap[0x4e8 - 0x200];
    Vec* (*Velocity)(Entity*, Vec*);
    byte tail[0x6f8 - 0x4f0];
    void (*Notify)(Entity*, int*);
};
struct Entity
{
    Table* v;
    int handle;
    byte pad[0x38 - 12];
    void (*think)(Entity*);
    byte gap[0x58 - 0x40];
    short index;
    byte gap2[0x230 - 0x5a];
    u32 dirty;
    int flags;
    byte gap3[0x3c4 - 0x238];
    u32 ground;
    byte gap4[0x450 - 0x3c8];
    Vec origin;
    byte gap5[0x48c - 0x45c];
    int health;
    byte gap6[0x4a4 - 0x490];
    byte mode;
    byte gap7[0x5b4 - 0x4a5];
    u32 spawnFlags;
    byte gap8[0x1280 - 0x5b8];
    float delay;
    int activator;
};
struct Network {byte pad[0x40]; short flags[1];};
struct Globals {byte pad[0x10]; float now; byte gap[0x78 - 0x14]; Network* network;};
struct Slot { Entity* entity; u32 serial; byte gap[0x30 - 12];};
extern "C" Slot slots_14241F1A8[];
extern "C" Globals* globals_14D4EC368;
extern "C" void Think_140DF2C90(Entity*);
extern "C" void Schedule_140B5CEC0(Entity*, float, int);
extern "C" Damage* Init_140C37940(Damage*, Entity*, Entity*, float, int);
extern "C" void Update_140D00790(Entity*);
extern "C" void Force_140C38330(Damage*, Vec*, Vec*, float);
extern "C" void Apply_140CE7940(Entity*, Damage*);
}
using namespace BreakTouch;

// @decomp va=0x140df2100 symbol=BreakTouch_140DF2100 status=cleaned name=CBreakable::Touch subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakTouch_140DF2100(Entity* self, Entity* other)
{
    if (u8(self->spawnFlags >> 4) & 1)
    {
        struct { Vec direction, temp; } local;
        Vec& v = *other->v->Velocity(other, &local.temp);
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x*v.x + v.y*v.y + v.z*v.z)));
        double val = double(len) * 0.01;
        float amount = float(val);
        if (amount >= self->health)
        {
            if (self->mode != 2)
            {
                if (self->index != -1)
                    _InterlockedOr16(&globals_14D4EC368->network->flags[self->index], 0x200);
                self->mode = 2;
            }
            int flags = self->flags | 0x800;
            if (self->flags != flags)
            {
                self->v->Notify(self, &self->flags);
                self->flags = flags;
            }
            Damage initial;
            self->v->TakeDamage(self, Init_140C37940(&initial, other, other, amount, 1));
            Damage hit;
            Init_140C37940(&hit, other, other, amount * 0.25f, 0);
            if (u8(self->dirty >> 11) & 1) Update_140D00790(self);
            if (u8(self->dirty >> 11) & 1) Update_140D00790(self);
            if (u8(other->dirty >> 11) & 1) Update_140D00790(other);
            Vec& start = self->origin;
            Vec& end = other->origin;
            local.direction.x = end.x - start.x;
            local.direction.y = end.y - start.y;
            local.direction.z = end.z - start.z;
            Force_140C38330(&hit, &local.direction, &start, 1.f);
            Apply_140CE7940(other, &hit);
        }
    }
    if (u8(self->spawnFlags >> 5) & 1)
    {
        Entity* ground = nullptr;
        u32 h = other->ground;
        if (h != ~0u)
        {
            Slot& slot = slots_14241F1A8[u16(h)];
            if (slot.serial == (h >> 16))
                ground = slot.entity;
        }
        if (ground == self)
        {
            self->activator = other->handle;
            if (self->think != Think_140DF2C90)
            {
                self->think = Think_140DF2C90;
                Schedule_140B5CEC0(self, self->delay + globals_14D4EC368->now, 0);
            }
        }
    }
}
} // namespace src_m4

// --- Merged from zqsw_cached_vector.cpp ---
namespace src_m5 {
// Server: writes a cached 3D vector field.

namespace
{
#pragma pack(push, 4)
struct CachedVector
{
    byte base[0x9c];
    volatile u64 ids[2];
    int count;
    volatile float time;
    int flags;
    float cached[3];
    int index;
    bool valid;
    byte pad[0xe0 - 0xc9];
    unsigned value[3];
};
#pragma pack(pop)
}

// @decomp va=0x140c96870 symbol=SetVector_140C96870 status=cleaned name=SetVector subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetVector_140C96870(CachedVector* self, const unsigned* value, bool reset)
{
    self->value[0] = value[0];
    self->value[1] = value[1];
    self->value[2] = value[2];
    if (reset)
    {
        self->ids[0] = -1;
        self->ids[1] = -1;
        self->count = 0;
        self->time = -1.0f;
        self->flags = 0;
        volatile union { unsigned bits; float value; } invalid;
        invalid.bits = 0x7fc00000;
        self->cached[0] = self->cached[1] = self->cached[2] = invalid.value;
        self->index = 0;
        self->valid = false;
    }
}
} // namespace src_m5
