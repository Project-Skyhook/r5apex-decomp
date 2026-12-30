// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;
namespace
{
struct Globals { u8 reserved[0x28]; float curtime; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void FinishActivity_14100B7C0(u8*);
}

// @decomp va=0x14100d440 size=233 symbol=TryFinishWeaponActivity_14100D440 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryFinishWeaponActivity_14100D440(u8* self)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x11f0);
    u8* owner = nullptr;
    if (IsAssigned(handle))
    {
        Entry& entry = g_EntInfoList_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            owner = entry.entity;
    }
    if (!owner || !reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner))
        owner = nullptr;

    bool blocked = self[0x1d5c] &&
        !(*reinterpret_cast<u32*>(owner + 0x60dc) & (*reinterpret_cast<int*>(self + 0x2930) == 1 ? 0x30000u : 1u)) &&
        !self[0x1295];
    if (*reinterpret_cast<int*>(self + 0x1234) == 7)
    {
        float now = g_Globals_14D4EC368->curtime;
        if (*reinterpret_cast<float*>(self + 0x1568) > now)
        {
            if (owner[0x499] || !(now >= *reinterpret_cast<float*>(owner + 0x15b4)
                && *reinterpret_cast<float*>(owner + 0x15b8) >= now))
            {
                if (!blocked)
                    return false;
            }
        }
    }
    FinishActivity_14100B7C0(self);
    return true;
}
