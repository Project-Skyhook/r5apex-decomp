// Server entity and projectile creation by classname.
#include "tier0/platform.h"

namespace ServerSpawn
{
struct Created { void* methods; u8* entity; };
struct Dictionary
{
    virtual void Unknown() = 0;
    virtual Created* Create(const char*) = 0;
};
extern "C" Dictionary* GetFactoryDictionary_140E36520();
extern "C" short g_forcedIndex_141725748;
extern "C" void RegisterEntity_140D37B30(int, u8*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void InitProjectile_140FAC390(u8*, u8*);

static FORCEINLINE u8* Create(const char* name)
{
    Created* result = GetFactoryDictionary_140E36520()->Create(name);
    g_forcedIndex_141725748 = -1;
    if (!result)
        return nullptr;
    u8* entity = result->entity;
    RegisterEntity_140D37B30(-1, entity);
    return entity;
}

static FORCEINLINE bool IsProjectile(u8* entity)
{
    using Predicate = bool (*)(u8*);
    return (*reinterpret_cast<Predicate**>(entity))[0x368 / 8](entity);
}
}
using namespace ServerSpawn;

// @decomp va=0x140e400a0 symbol=Entities_CreateByClassname_140E400A0 status=cleaned name=Entities_CreateByClassname subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entities_CreateByClassname_140E400A0(const char* name)
{
    u8* entity = Create(name);
    if (!entity)
    {
        ReportError_1408DDB70("Failed to create entity '%s'", name);
        return nullptr;
    }
    if (IsProjectile(entity))
    {
        ReportError_1408DDB70("Projectiles should only be created by a weapon directly or via Entities_CreateProjectileByClassname().");
        return nullptr;
    }
    return entity;
}

// @decomp va=0x140e40140 symbol=Entities_CreateProjectileByClassname_140E40140 status=cleaned name=Entities_CreateProjectileByClassname subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Entities_CreateProjectileByClassname_140E40140(const char* name, u8* owner)
{
    u8* entity = Create(name);
    if (!entity)
    {
        ReportError_1408DDB70("Failed to create entity '%s'", name);
        return nullptr;
    }
    if (!IsProjectile(entity))
    {
        ReportError_1408DDB70("Entity type '%s' is not a projectile class.", name);
        return nullptr;
    }
    InitProjectile_140FAC390(entity, owner);
    return entity;
}
