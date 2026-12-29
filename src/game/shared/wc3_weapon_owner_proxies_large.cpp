// Source Engine game/shared: SendWeaponOwnerData implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Entity;
struct OwnerMethods
{
    void* other[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
};

struct Entity
{
    OwnerMethods* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

extern "C" bool g_SendAll_14D4EBF4D;

// @decomp va=0x140fed670 symbol=SendWeaponOwnerData_140FED670 status=cleaned name=SendWeaponOwnerData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const byte* SendWeaponOwnerData_140FED670(void*, const byte* weapon, const byte* data, int* recipient)
{
    if (g_SendAll_14D4EBF4D)
        return data;
    Entity* owner = Resolve(*reinterpret_cast<const u32*>(weapon + 0x11f0));
    if (!owner || !owner->methods->IsPlayer(owner))
        return nullptr;
    *recipient = *reinterpret_cast<const short*>(reinterpret_cast<const byte*>(owner) + 0x58);
    return data;
}

