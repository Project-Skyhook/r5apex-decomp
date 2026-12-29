// @decomp-ltcg
#include "tier0/platform.h"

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
