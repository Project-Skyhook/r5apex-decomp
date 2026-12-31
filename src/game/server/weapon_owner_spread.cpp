#include "game/server/entity_handle_resolve.h"

extern "C" float GetPlayerSpreadScale_140BEE700(u8*);

// @decomp va=0x141018a10 size=159 subsys=weapons_and_combat status=cleaned symbol=ServerWeapon_GetSpread_141018A10
extern "C" DECOMP_NOINLINE float ServerWeapon_GetSpread_141018A10(u8* weapon)
{
    u8* owner = ServerHandles::ResolveHandle(*reinterpret_cast<u32*>(weapon + 0x11f0));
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
