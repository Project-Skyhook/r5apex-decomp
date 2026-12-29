// @decomp-flags /fp:precise
// Source Engine: Checks whether a client weapon timing interval has elapsed.
#include "tier0/platform.h"

extern "C" bool IsReady_140869210(u8*);
extern "C" u8* g_time_14171F448;

static FORCEINLINE float& TimeAt(u8* object, size_t offset)
{
    return *reinterpret_cast<float*>(object + offset);
}

// @decomp va=0x1409dc860 symbol=CheckWeaponInterval_1409DC860 status=cleaned name=CheckWeaponInterval subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CheckWeaponInterval_1409DC860(u8* self)
{
    if (!IsReady_140869210(self))
        return false;
    if (!self[0x730] && TimeAt(g_time_14171F448, 0x28) >= TimeAt(self, 0x1790)
        && TimeAt(g_time_14171F448, 0x28) <= TimeAt(self, 0x1794))
        return false;
    auto& deadline = TimeAt(self, 0x3b0c);
    if (deadline > 0.0f)
    {
        if (TimeAt(g_time_14171F448, 0x10) > deadline)
            return false;
    }
    else if (self[0x2c7c] && TimeAt(g_time_14171F448, 0x10) - TimeAt(self, 0x3b08) > TimeAt(self, 0x3b18))
        deadline = TimeAt(g_time_14171F448, 0x10) + 0.1f;
    return true;
}
