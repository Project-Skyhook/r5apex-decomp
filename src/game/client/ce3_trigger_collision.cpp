#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_TriggerCylinderHeavy::vfunc_92, C_TriggerPlayerMovement::vfunc_92, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct CollisionProperty
{
    byte reserved0[0x38];
    bool deferred;
    byte reserved1[5];
    u16 handle;
    u16 group;
};

struct Trigger
{
    byte reserved0[0x458];
    CollisionProperty collision;
    byte reserved1[0xa40 - 0x458 - sizeof(CollisionProperty)];
    bool clientCollision;
};

struct Entity;

struct ClientEntityEntry
{
    Entity* entity;
    u32 serial;
    byte reserved[20];
};

union EntityHandle
{
    u32 raw;
    struct { u16 index, serial; };
};

extern "C" volatile EntityHandle g_LocalPlayer_141732B04;
extern "C" ClientEntityEntry g_entries_141F33F58[];
extern "C" byte g_CollisionPartition_14C01BAA0;
extern "C" void SetPartitionGroup_1402EF030(void*, u16, unsigned);
extern "C" void UpdateCollisionGroup_1407F15D0(CollisionProperty*, unsigned);
extern "C" void InitBaseCollision_14061A8B0(Trigger*);

template<unsigned group>
static DECOMP_FORCEINLINE void SetCollisionGroup(CollisionProperty* collision)
{
    if (collision->group != group)
    {
        unsigned requested;
        _addcarry_u32(0, group, 0, &requested);
        SetPartitionGroup_1402EF030(&g_CollisionPartition_14C01BAA0, collision->handle, requested);
        collision->group = static_cast<u16>(requested);
        if (!collision->deferred)
            UpdateCollisionGroup_1407F15D0(collision, requested);
    }
}
}

// @decomp va=0x1406d7810 symbol=InitCylinderHeavyCollision status=cleaned name=C_TriggerCylinderHeavy::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitCylinderHeavyCollision(Trigger* trigger)
{
    if (!trigger->clientCollision)
        return InitBaseCollision_14061A8B0(trigger);
    SetCollisionGroup<10>(&trigger->collision);
}

// @decomp va=0x1406d8ad0 symbol=InitPlayerMovementCollision status=cleaned name=C_TriggerPlayerMovement::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitPlayerMovementCollision(Trigger* trigger)
{
    if (!trigger->clientCollision)
        return InitBaseCollision_14061A8B0(trigger);
    SetCollisionGroup<2>(&trigger->collision);
}

// @decomp va=0x1406d8c30 symbol=InitClientTriggerCollision status=cleaned name=C_TriggerMultipleClientSide::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitClientTriggerCollision(Trigger* trigger)
{
    SetCollisionGroup<2>(&trigger->collision);
}

// @decomp va=0x1406d8d70 symbol=InitNoZiplineCollision status=cleaned name=C_TriggerNoZipline::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitNoZiplineCollision(Trigger* trigger)
{
    if (!trigger->clientCollision)
        return InitBaseCollision_14061A8B0(trigger);
    SetCollisionGroup<3>(&trigger->collision);
}


// @decomp va=0x1406d6ea0 symbol=GetCylinderTriggerPlayer status=cleaned name=C_TriggerCylinderHeavy::vfunc_125 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* GetCylinderTriggerPlayer(Trigger*)
{
    const u32 handle = g_LocalPlayer_141732B04.raw;
    if (handle != 0xffffffff)
    {
        const auto* entry = &g_entries_141F33F58[static_cast<u16>(handle)];
        return entry->serial == g_LocalPlayer_141732B04.serial ? entry->entity : nullptr;
    }
    return nullptr;
}
