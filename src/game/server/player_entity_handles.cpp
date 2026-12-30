#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void** methods;
    u32 handle;
    byte pad[0x58 - 12];
    short edict;

    FORCEINLINE int Index() const
    {
        return edict != -1 ? edict : 0;
    }
};

struct Player : Entity
{
    byte gap[0x6364 - sizeof(Entity)];
    u32 m_hardpointEntity;
    byte gap2[0x6c38 - 0x6368];
    u32 m_ignoreEntityForMovementUntilNotTouching;
};

struct Entry
{
    Entity* entity;
    u32 serial;
    byte pad[0x24];
};

struct Weapon
{
    byte pad[0x11f0];
    u32 owner;
};

struct Engine
{
    void** methods;
};

struct ServerGlobals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Engine* g_engine_14D4EC388;
extern "C" ServerGlobals* g_server_14D4EC368;
extern "C" Entry g_entries_14241F1A8[];

static FORCEINLINE Entity* Lookup(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_entries_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static FORCEINLINE void SetHandle(Player* player, u32& field, Entity* entity)
{
    if (Lookup(field) != entity)
    {
        if (player->edict != -1)
            _InterlockedOr16(g_server_14D4EC368->flags + player->edict + 32, 0x200);
        if (entity)
            field = entity->handle;
        else
            field = ~0u;
    }
}
}

// @decomp va=0x140dc5b40 size=124 symbol=SetHardpointEntity_140DC5B40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetHardpointEntity_140DC5B40(Player* player, Entity* entity)
{
    SetHandle(player, player->m_hardpointEntity, entity);
}

// @decomp va=0x140ddd180 size=124 symbol=IgnoreMovementEntity_140DDD180 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void IgnoreMovementEntity_140DDD180(Player* player, Entity* entity)
{
    SetHandle(player, player->m_ignoreEntityForMovementUntilNotTouching, entity);
}

// @decomp va=0x140d89270 size=37 symbol=DispatchPlayerIndex_140D89270 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchPlayerIndex_140D89270(Player* player, int value)
{
    using DispatchFn = void (*)(Engine*, int, int);
    reinterpret_cast<DispatchFn>(g_engine_14D4EC388->methods[0x228 / 8])(g_engine_14D4EC388, player->Index(), value);
}

// @decomp va=0x140d892a0 size=37 symbol=DispatchPlayerIndex_140D892A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchPlayerIndex_140D892A0(Player* player, int value)
{
    using DispatchFn = void (*)(Engine*, int, int);
    reinterpret_cast<DispatchFn>(g_engine_14D4EC388->methods[0x230 / 8])(g_engine_14D4EC388, player->Index(), value);
}

// @decomp va=0x140d892d0 size=37 symbol=DispatchPlayerIndex_140D892D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchPlayerIndex_140D892D0(Player* player, int value)
{
    using DispatchFn = void (*)(Engine*, int, int);
    reinterpret_cast<DispatchFn>(g_engine_14D4EC388->methods[0x238 / 8])(g_engine_14D4EC388, player->Index(), value);
}

// @decomp va=0x140e39990 size=76 symbol=SendWeaponOwnerIndex_140E39990 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* SendWeaponOwnerIndex_140E39990(void*, Weapon* weapon, void* data, int* out)
{
    Entity* owner = Lookup(weapon->owner);
    if (!owner)
        return nullptr;
    *out = owner->Index();
    return data;
}

// @decomp va=0x140e399e0 size=76 symbol=SendWeaponOwnerIndexOffset_140E399E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* SendWeaponOwnerIndexOffset_140E399E0(void*, Weapon* weapon, void* data, int* out)
{
    Entity* owner = Lookup(weapon->owner);
    if (owner)
        *out = owner->Index() + 128;
    return data;
}
