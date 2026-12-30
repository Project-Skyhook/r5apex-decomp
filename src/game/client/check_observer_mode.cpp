#include "tier0/pointer_bits.h"
#include "game/client/entity_root_parent.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x550 / 8];
        Entity* (*AsPlayer)(Entity*);
    }* methods;
};
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" volatile Handle g_Local_14172E9CC;
static FORCEINLINE Entity* Resolve(const volatile Handle& source)
{
    const u32 handle = source.raw;
    if (handle == ~0u)
        return nullptr;
    EntSlot& slot = g_entList_141f33f58[u16(handle)];
    return slot.serial == source.parts.serial ? reinterpret_cast<Entity*>(slot.ent) : nullptr;
}
extern "C" int GetMode_14066D190(Entity*);
extern "C" Entity* GetTarget_14066CF20(Entity*);
}

// @decomp va=0x14067e760 symbol=CheckObserverMode_14067E760 status=cleaned name=CheckObserverMode subsys=client_entities
extern "C" DECOMP_NOINLINE void CheckObserverMode_14067E760()
{
    Entity* local = Resolve(g_Local_14172E9CC);
    if (!local || GetMode_14066D190(local) != 5)
        return;
    Entity* target = GetTarget_14066CF20(PointerOps::ThroughCarry(local));
    if (!target)
        return;
    Entity* player = target->methods->AsPlayer(target);
    if (player)
        GetMode_14066D190(player);
}
