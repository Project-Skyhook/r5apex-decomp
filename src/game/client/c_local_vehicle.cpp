#include "game/shared/entity_handle.h"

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
    if (!EntityHandles::IsAssigned(handle))
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE Entity* GetOccupant(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[handle & 0xffffu];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

struct Entity
{
    byte reserved[0x8c4];
    u32 flags;
    byte pad08C8[0x1304 - 0x8c8];
    u32 driver;
    byte pad1308[0x2628 - 0x1308];
    u32 vehicle;
    byte pad262C[0x2f44 - 0x262c];
    u32 target;
};
struct System
{
    struct Methods
    {
        void* reserved[0x98 / 8];
        bool (*Check)(System*);
    }* methods;
};
struct Setting { byte reserved[0x6c]; int mode; };
extern "C" System g_System_1422D0710;
extern "C" Setting* g_Setting_1422E1EB8;
extern "C" Setting* g_Setting_1422D3C48;
}

// @decomp va=0x1406e0be0 symbol=IsLocalVehicle_1406E0BE0 status=cleaned name=IsLocalVehicle subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsLocalVehicle_1406E0BE0(Entity* self)
{
    Entity* local = LocalPlayer();
    if (g_Setting_1422D3C48->mode)
        return self == Resolve(local->vehicle);
    return local == Resolve(self->driver);
}

// @decomp va=0x14071bf70 symbol=CheckLocalFlag_14071BF70 status=cleaned name=CheckLocalFlag subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckLocalFlag_14071BF70()
{
    Entity* local = LocalPlayer();
    if (!local)
        return false;
    if (!g_System_1422D0710.methods->Check(&g_System_1422D0710))
        return true;
    Entity* target = Resolve(local->target);
    if (!target)
        return true;
    const int mode = g_Setting_1422E1EB8->mode;
    if (mode == 2)
        return false;
    if (mode == 1 && (static_cast<u8>(target->flags >> 18) & mode))
        return false;
    return true;
}

// @decomp va=0x1406e0c80 symbol=LocalVehicleDriver_1406E0C80 status=cleaned name=LocalVehicleDriver subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* LocalVehicleDriver_1406E0C80(Entity* self)
{
    Entity* local = LocalPlayer();
    if (g_Setting_1422D3C48->mode)
        return self == GetOccupant(local->vehicle) ? local : nullptr;
    return local != GetOccupant(self->driver) ? nullptr : local;
}
