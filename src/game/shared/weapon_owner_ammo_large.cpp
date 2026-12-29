// @decomp-flags /fp:precise
// Source Engine: Server weapon-to-entity binding and ammo consumption helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace WeaponNetworkValues
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Entry g_entries_14241F1A8[];

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    u32 index = u16(handle);
    if (g_entries_14241F1A8[index].serial == handle >> 16)
        return g_entries_14241F1A8[index].entity;
    return nullptr;
}

static FORCEINLINE u8* BoundWeapon(u32 handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    auto& slot = g_entries_14241F1A8[u16(handle)];
    if (slot.serial == handle >> 16)
        return slot.entity;
    return nullptr;
}

template<class T>
static FORCEINLINE T& Field(u8* entity, size_t offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void SetOwnerAmmo_140BE84D0(u8*, int, int);
}
using namespace WeaponNetworkValues;

// @decomp va=0x140fc1b50 symbol=BindWeapon_140FC1B50 status=cleaned name=BindWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BindWeapon_140FC1B50(u8* entity, u8* weapon)
{
    using Test = bool (*)(u8*);
    if (weapon && (*reinterpret_cast<Test**>(weapon))[0x3c0 / 8](weapon))
    {
        if (BoundWeapon(Field<u32>(entity, 0xb28)) != weapon)
        {
            NetworkStateChanged(entity);
            Field<u32>(entity, 0xb28) = Field<u32>(weapon, 8);
        }
    }
    else
        Warning_1408DDB70("Invalid entity; must specify a weapon.");
}

// @decomp va=0x14101dc30 symbol=ConsumeWeaponAmmo_14101DC30 status=cleaned name=ConsumeWeaponAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConsumeWeaponAmmo_14101DC30(u8* weapon, int type, u32 amount)
{
    if (!type)
    {
        if (!weapon[0x1af5])
        {
            u32 current = Field<u32>(weapon, 0x1228);
            if (current < amount)
                Set(weapon, 0x1228, 0u);
            else
                Set(weapon, 0x1228, current - amount);
        }
        return;
    }
    u8* owner = Resolve(Field<u32>(weapon, 0x11f0));
    int index = Field<int>(Field<u8*>(weapon, 0x15a8), 0x268);
    int remaining = int(reinterpret_cast<u32*>(owner + 0x6b28)[index] - amount);
    SetOwnerAmmo_140BE84D0(owner, index, remaining >= 0 ? remaining : 0);
}
