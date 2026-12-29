#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterEntityInterface.
// ---------------------------------------------------------------------------

namespace
{
struct EntityInterface
{
    byte reserved[0x7ac];
    int handle;
};

struct EntityCore
{
    byte header[0x10];
};

struct Entity : EntityCore, EntityInterface {};

struct Registry
{
    struct Methods
    {
        int (*Add)(Registry*, EntityInterface*);
    }* methods;
};

extern "C" Registry g_Registry_1417406D0;
}

// @decomp va=0x140617aa0 symbol=RegisterEntityInterface_140617AA0 status=cleaned name=RegisterEntityInterface subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterEntityInterface_140617AA0(EntityInterface* entity)
{
    int* handle = &entity->handle;
    if (*handle == -1)
    {
        auto* base = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(entity) - sizeof(EntityCore));
        EntityInterface* object = static_cast<EntityInterface*>(base);
        *handle = g_Registry_1417406D0.methods->Add(&g_Registry_1417406D0, object);
    }
}


