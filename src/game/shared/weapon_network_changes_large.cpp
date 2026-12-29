// @decomp-flags /fp:precise
// Network-dirty weapon field mutators calling NetworkStateChanged on change.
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

struct Vector { float x, y, z; };

static FORCEINLINE void SetVector(u8* entity, size_t offset, const Vector* next)
{
    Vector& field = *reinterpret_cast<Vector*>(entity + offset);
    if (next->x != field.x || next->y != field.y || next->z != field.z)
    {
        NetworkStateChanged(entity);
        field.x = next->x;
        field.y = next->y;
        field.z = next->z;
    }
}

extern "C" int g_tick_141725118;
extern "C" float ReadTime_141018A10(u8*);

static FORCEINLINE u32& Field(u8* entity, size_t offset)
{
    return *reinterpret_cast<u32*>(entity + offset);
}
}
using namespace WeaponNetworkValues;

// @decomp va=0x140fa6b50 symbol=SetWeaponPoint_140FA6B50 status=cleaned name=SetWeaponPoint_140FA6B50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponPoint_140FA6B50(u8* entity, const Vector* point)
{
    Vector copy = *point;
    SetVector(entity, 0x24d8, &copy);
    Set(entity, 0x24e4, u8(1));
}

// @decomp va=0x141001ef0 symbol=SelectWeaponEntry_141001EF0 status=cleaned name=SelectWeaponEntry_141001EF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SelectWeaponEntry_141001EF0(u8* weapon)
{
    auto* data = *reinterpret_cast<u8**>(weapon + 0x15a8);
    auto* name = *reinterpret_cast<const char**>(weapon + 0x26b8);
    int index = -1;
    for (u32 i = 0; i < Field(data, 0x45a0); ++i)
    {
        auto* entry = reinterpret_cast<const char*>(data + 0x45bc + i * 0x498ull);
        if (!strcmp(name, entry))
        {
            index = i;
            break;
        }
    }
    if (index >= 0)
    {
        NetworkStateChanged(weapon);
        Field(weapon, 0x15a0) = Field(weapon, 0x15f4 + 4 * size_t(index));
    }
    else
    {
        NetworkStateChanged(weapon);
        Field(weapon, 0x15a0) = 0xffffffff;
    }
}

// @decomp va=0x14100d6f0 symbol=UpdateWeaponTime_14100D6F0 status=cleaned name=UpdateWeaponTime_14100D6F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateWeaponTime_14100D6F0(u8* weapon)
{
    Set(weapon, 0x1571, u8(g_tick_141725118 % 255));
    Set(weapon, 0x156c, ReadTime_141018A10(weapon));
}

// @decomp va=0x1410116c0 symbol=SetWeaponState_1410116C0 status=cleaned name=SetWeaponState_1410116C0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponState_1410116C0(u8* weapon, int state)
{
    Set(weapon, 0x1534, state);
    Set(weapon, 0x1538, u8(1));
    Set(weapon, 0xb2c, state);
}

// @decomp va=0x14103ac60 symbol=IncrementCombatCounters_14103AC60 status=cleaned name=CNPC_SentryTurret::vfunc_67 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IncrementCombatCounters_14103AC60(u8* player, void* target)
{
    Set(player, 0x6658, Field(player, 0x6658) + 1);
    using Test = bool (*)(void*);
    if ((*reinterpret_cast<Test**>(target))[0x2f0 / 8](target))
        Set(player, 0x665c, Field(player, 0x665c) + 1);
}

// @decomp va=0x14103cf70 symbol=BeginCombatState_14103CF70 status=cleaned name=CNPC_SentryTurret::vfunc_293 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BeginCombatState_14103CF70(u8* player)
{
    Field(player, 0x5cb4) = Field(player, 0x3a4);
    Field(player, 0x5cb8) = Field(player, 0x234);
    Set(player, 0x64a8, Field(player, 0x64a8) | 0x100u);
    if (Field(player, 0x6654) != 6)
    {
        Field(player, 0x6650) = Field(player, 0x6654);
        NetworkStateChanged(player);
        Field(player, 0x6654) = 6;
    }
}
