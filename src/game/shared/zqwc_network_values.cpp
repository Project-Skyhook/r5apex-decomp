// Shared weapons: networked weapon value and pair setters.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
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

extern "C" EntityList* g_entityList_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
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
}

// @decomp va=0x140fea8a0 symbol=SetWeaponValue_140FEA8A0 status=cleaned name=SetWeaponValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponValue_140FEA8A0(u8* entity, float value)
{
    Set(entity, 0x11f8, value);
    Set(entity, 0x11fc, value);
}

// @decomp va=0x140fbcf40 symbol=SetWeaponPair_140FBCF40 status=cleaned name=SetWeaponPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponPair_140FBCF40(u8* entity, float first, float second)
{
    Set(entity, 0x598c, first);
    Set(entity, 0x5990, second);
}
