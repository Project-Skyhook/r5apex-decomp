#include "tier0/platform.h"

extern "C" u8* g_PlayerStates_16570C5C0;

// @decomp va=0x1409f5ee0 name=Weapon_GetBurstCount subsys=weapons_and_combat status=cleaned symbol=Weapon_GetBurstCount_1409F5EE0
extern "C" DECOMP_NOINLINE s64 Weapon_GetBurstCount_1409F5EE0(u8* self, u8* wpn) {
    u8* data = *reinterpret_cast<u8**>(wpn + 0x16b8);
    if (*reinterpret_cast<u32*>(data + 0x320) > 0) {
        void** vt = *reinterpret_cast<void***>(self);
        if (reinterpret_cast<u8 (__fastcall*)(void*)>(vt[0x4c0 / 8])(self)) {
            return *reinterpret_cast<u32*>(data + 0x320);
        }
    }
    void** vt = *reinterpret_cast<void***>(self);
    if (reinterpret_cast<u8 (__fastcall*)(void*)>(vt[0x598 / 8])(self)) {
        s64 slot = *reinterpret_cast<s32*>(self + 0x1a34);
        s64 val = *reinterpret_cast<s32*>(g_PlayerStates_16570C5C0 + slot * 0x1ac8 + 0x178c);
        if (static_cast<s32>(val) > 0) {
            return val;
        }
    }
    return 1;
}
