// @decomp-flags /fp:strict
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

namespace
{
struct LocalSoundPath
{
    Vector origin;
    Vector direction;
};
struct AmbientEntity
{
    struct Methods
    {
        void* reserved[8];
        const Vector* (*GetOrigin)(AmbientEntity*);
        void* reserved48[107];
        void (*SetNextThink)(AmbientEntity*, float);
    }* methods;
    byte reserved08[0xa08 - 8];
    u64 soundData;
    int soundIndex;
    byte reservedA14[4];
    Vector soundPosition;
    bool directional;
    byte reservedA25[0xb];
    struct PathList
    {
        LocalSoundPath* entries;
        s64 capacity, growth;
        int count;
    } paths;
};
struct SoundSystem
{
    struct Methods
    {
        void* reserved[13];
        bool (*ResolveSound)(SoundSystem*, int, u64*);
    }* methods;
};
extern "C" SoundSystem* g_SoundSystem_14D415038;
extern "C" void Phys2_EntityWorldToLocal(AmbientEntity*, const Vector*, Vector*);
extern "C" int AddSoundPath_1406988D0(AmbientEntity::PathList*, const LocalSoundPath*);
}

// @decomp va=0x1405e2aa0 symbol=IsAmbientSoundReady_1405E2AA0 status=cleaned name=IsAmbientSoundReady subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsAmbientSoundReady_1405E2AA0(AmbientEntity* entity)
{
    if (!g_SoundSystem_14D415038->methods->ResolveSound(g_SoundSystem_14D415038, entity->soundIndex, &entity->soundData))
    {
        entity->methods->SetNextThink(entity, -1.0f);
        return false;
    }

    entity->paths.count = 0;
    auto* readyEntity = PointerOps::ThroughCarry(entity);
    if (PointerOps::ThroughCarry(entity)->directional)
    {
        LocalSoundPath path;
        Vector localPosition;
        Phys2_EntityWorldToLocal(entity, entity->methods->GetOrigin(entity), &path.origin);
        Phys2_EntityWorldToLocal(entity, &entity->soundPosition, &localPosition);
        const float x = localPosition.x - path.origin.x;
        auto* source = PointerOps::ThroughCarry(&path);
        const float y = localPosition.y - path.origin.y;
        auto* destination = &entity->paths;
        const float z = localPosition.z - path.origin.z;
        path.direction.x = x;
        path.direction.y = y;
        path.direction.z = z;
        AddSoundPath_1406988D0(destination, source);
    }
    entity->methods->SetNextThink(readyEntity, -1293.0f);
    return true;
}
