// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from ce4_clientside_ambient_generic.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CreateClientSideAmbientGeneric.
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct Ambient
{
    struct Methods
    {
        void* reservedBeforeOrigin[0x40 / 8];
        const Vector* (*GetOrigin)(Ambient*);
        void* reservedBeforeSpawn[(0x2e8 - 0x48) / 8];
        bool (*Spawn)(Ambient*, void*, void*);
        void* reservedBeforeThink[(0x3a0 - 0x2f0) / 8];
        void (*SetNextThink)(Ambient*, float);
    }* methods;

    byte reservedBeforeNetwork[0x18 - sizeof(Methods*)];
    byte network;
    byte reservedBeforeSound[0xa08 - 0x19];
    const void* sound;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
        void* reservedBeforeResize;
        void* (*Resize)(Allocator*, void*, size_t);
    }* methods;
};
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" int g_ClientCreateDepth_14D4138EC;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* ClearMemory_14119FFD0(void*, int, size_t);
extern "C" Ambient* ConstructAmbient_1405E17E0(Ambient*);
extern "C" void SetAmbientPosition_14061E9A0(Ambient*, const Vector*);
extern "C" void SetAmbientSound_1405E2CB0(Ambient*, const char*);
extern "C" void DestroyAmbient_1405E1720(void*);
extern "C" void SetAmbientRadius_1405E2F00(Ambient*, float);
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct AmbientList
{
    Ambient** entries;
    long long capacity;
    long long grow;
    int count;
};
}

extern "C" AmbientList g_AmbientList_16434DBD8;

static DECOMP_NOINLINE int AppendAmbient_140698AE0(void*, Ambient* const* value)
{
    auto& list = g_AmbientList_16434DBD8;
    const int index = list.count;
    const long long count = index + 1;
    long long capacity = list.capacity;
    if (count > capacity && list.grow >= 0)
    {
        if (list.grow)
            capacity = (count - 1) - (count - 1) % list.grow + list.grow;
        else
        {
            if (!capacity)
                capacity = 4;
            while (capacity < count)
                capacity *= 2;
        }
        if (capacity < count)
        {
            if (!capacity && count < 0)
                capacity = -1;
            else
                while (capacity < count)
                    capacity = (capacity + count) / 2;
        }
        list.capacity = capacity;
        auto* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
        if (list.entries)
            list.entries = static_cast<Ambient**>(allocator->methods->Resize(allocator, list.entries, capacity * sizeof(Ambient*)));
        else
            list.entries = static_cast<Ambient**>(allocator->methods->Allocate(allocator, capacity * sizeof(Ambient*)));
    }
    ++list.count;
    list.entries[index] = *value;
    return index;
}
extern "C" void ReportError_1408DDB70(const char*, ...);

// @decomp va=0x140771aa0 symbol=CreateClientSideAmbientGeneric_140771AA0 status=cleaned name=CreateClientSideAmbientGeneric subsys=client_entities
extern "C" DECOMP_NOINLINE Ambient* CreateClientSideAmbientGeneric_140771AA0(const Vector& origin, const char* soundName, float radius)
{
    const Vector position = origin;
    ++g_ClientCreateDepth_14D4138EC;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    Ambient* entity = static_cast<Ambient*>(allocator->methods->Allocate(allocator, 0xa80));
    ClearMemory_14119FFD0(entity, 0, 0xa80);
    if (entity)
        entity = ConstructAmbient_1405E17E0(entity);
    --g_ClientCreateDepth_14D4138EC;
    Ambient* result = entity;

    if (entity)
    {
        SetAmbientPosition_14061E9A0(entity, &position);
        SetAmbientSound_1405E2CB0(entity, soundName);
        if (!entity->sound)
        {
            ReportError_1408DDB70("Empty soundId in AmbientGeneric entity @(%f %f %f) -- deleting!\n",
                entity->methods->GetOrigin(entity)->x,
                entity->methods->GetOrigin(entity)->y,
                entity->methods->GetOrigin(entity)->z);
            DestroyAmbient_1405E1720(&entity->network);
        }
        else if (!entity->methods->Spawn(entity, nullptr, nullptr))
        {
            DestroyAmbient_1405E1720(&entity->network);
        }
        else
        {
            SetAmbientRadius_1405E2F00(entity, radius);
            entity->methods->SetNextThink(entity, -1293.0f);
            AppendAmbient_140698AE0(entity, &result);
            if (result)
                return result;
        }
    }

    ReportError_1408DDB70("Creation of client-side AmbientGeneric at ( %g, %g, %g ) with sound %s failed.",
        origin.x, origin.y, origin.z, soundName);
    return nullptr;
}

struct AmbientContext
{
    byte reserved[0x10];
    void* result;
};

extern "C" void ConfigureAmbient_1407D57A0(Ambient*, AmbientContext*);

// @decomp va=0x1405e2430 symbol=CreateAmbientEntity_1405E2430 status=cleaned name=CreateAmbientEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateAmbientEntity_1405E2430(AmbientContext* context)
{
    ++g_ClientCreateDepth_14D4138EC;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    Ambient* entity = static_cast<Ambient*>(allocator->methods->Allocate(allocator, 0xa80));
    ClearMemory_14119FFD0(entity, 0, 0xa80);
    if (entity)
        entity = ConstructAmbient_1405E17E0(entity);
    --g_ClientCreateDepth_14D4138EC;
    Ambient* result = entity;

    if (entity)
    {
        ConfigureAmbient_1407D57A0(entity, context);
        if (!entity->sound)
        {
            DestroyAmbient_1405E1720(&entity->network);
            return context->result;
        }
        if (!entity->methods->Spawn(entity, nullptr, nullptr))
        {
            DestroyAmbient_1405E1720(&entity->network);
            return context->result;
        }
        entity->methods->SetNextThink(entity, -1293.0f);
        AppendAmbient_140698AE0(entity, &result);
    }
    return context->result;
}
} // namespace src_u0

// --- Merged from ce5_decoy_init_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitPlayerDecoy.
// ---------------------------------------------------------------------------

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace ClientDecoySpawn
{
struct Decoy
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x130c-0x30];
    float start;
    byte pad[0x10];
    void* entries;
    s64 capacity, growSize;
    int count, unused;
    float times[3];
    bool enabled;
    u32 effects[2];
};
struct DecoyVector
{
    Decoy** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" DecoyVector g_Decoys_164C7C8E0;
extern "C" byte g_Methods_1414536B8[], g_Render_141478F70[], g_Network_141455348[];
extern "C" byte g_Think_1414522B0[], g_Unknown_141455330[];
extern "C" void InitBase_1405EB5A0(Decoy*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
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

static FORCEINLINE void Grow(DecoyVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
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
    if (list.entries)
        list.entries = static_cast<Decoy**>(Memory()->Realloc(list.entries, list.capacity * sizeof(Decoy*)));
    else
    {
        size_t bytes = list.capacity * sizeof(Decoy*);
        list.entries = static_cast<Decoy**>(Memory()->Alloc(bytes));
    }
}

// @decomp va=0x140853a40 symbol=InitPlayerDecoy_140853A40 status=cleaned name=InitPlayerDecoy subsys=client_entities
extern "C" DECOMP_NOINLINE Decoy* InitPlayerDecoy_140853A40(Decoy* self)
{
    InitBase_1405EB5A0(self);
    self->methods = g_Methods_1414536B8;
    self->renderable = g_Render_141478F70;
    self->networkable = g_Network_141455348;
    self->thinkable = g_Think_1414522B0;
    self->unknown = g_Unknown_141455330;
    self->entries = nullptr;
    self->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    self->effects[0] = self->effects[1] = 0xffffffff;
    DecoyVector& list = g_Decoys_164C7C8E0;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    self->start = -1.f;
    self->enabled = false;
    self->times[0] = -1000.f;
    self->times[1] = -1000.f;
    self->times[2] = -1000.f;
    return self;
}
}
} // namespace src_u1
