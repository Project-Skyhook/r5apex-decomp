#include "tier0/platform.h"

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    u32 serial;
    byte reserved[20];
};
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" Slot g_Slots_141F33F58[];
extern "C" volatile Handle g_Local_14172E9CC;

static FORCEINLINE Entity* LocalPlayer()
{
    const u32 handle = g_Local_14172E9CC.raw;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == g_Local_14172E9CC.parts.serial ? slot.entity : nullptr;
}

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* reserved[0x518 / 8];
        bool (*IsValid)(Entity*);
    }* methods;
    byte reserved[0xa08 - 8];
    u32 slots[8];
};
}

// @decomp va=0x14087fb60 symbol=IsLocalSlot_14087FB60 status=cleaned name=IsLocalSlot subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsLocalSlot_14087FB60(Entity* self, int slot)
{
    if (!self->methods->IsValid(self) || static_cast<u32>(slot) > 7)
        return false;
    Entity* local = LocalPlayer();
    if (!local)
        return false;
    return Resolve(self->slots[slot]) == local;
}
