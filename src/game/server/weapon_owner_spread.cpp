#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntitySlot
{
    u8* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntitySlot g_ServerEntityList_14241F1A8[];

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    EntitySlot& slot = g_ServerEntityList_14241F1A8[static_cast<u16>(handle)];
    return slot.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? slot.entity : nullptr;
}
}

extern "C" float GetPlayerSpreadScale_140BEE700(u8*);

// @decomp va=0x141018a10 size=159 subsys=weapons_and_combat status=cleaned symbol=ServerWeapon_GetSpread_141018A10
extern "C" DECOMP_NOINLINE float ServerWeapon_GetSpread_141018A10(u8* weapon)
{
    u8* owner = ResolveHandle(*reinterpret_cast<u32*>(weapon + 0x11f0));
    u8* player = (owner && (*reinterpret_cast<bool(__fastcall***)(u8*)>(owner))[0x2e8 / 8](owner)) ? owner : nullptr;
    float value;
    if (player)
    {
        float t = GetPlayerSpreadScale_140BEE700(player);
        float lo = *reinterpret_cast<float*>(weapon + 0x1270);
        float hi = *reinterpret_cast<float*>(weapon + 0x1274);
        value = lo + (hi - lo) * t;
    }
    else
    {
        value = *reinterpret_cast<float*>(weapon + 0x1f64);
        if (value < 0.0f)
        {
            value = *reinterpret_cast<float*>(weapon + 0x1f34);
        }
    }
    return value + *reinterpret_cast<float*>(weapon + 0x1260);
}
