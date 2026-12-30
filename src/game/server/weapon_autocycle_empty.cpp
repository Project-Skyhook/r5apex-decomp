#include <intrin.h>
#include "game/server/entity_handle_lookup.h"
using namespace ServerHandles;
extern "C" void* g_pPlayerInfo_14D4EC388;
extern "C" int ParseBool_1411ADD80(const char*);

// @decomp va=0x141019100 size=173 symbol=ShouldAutoCycleOnEmpty_141019100 status=cleaned name=ShouldAutoCycleOnEmpty subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ShouldAutoCycleOnEmpty_141019100(u8* self)
{
    if (self[0x197d])
        return false;

    _ReadBarrier();
    if (!self[0x266d])
        return false;
    u32 hInput = *reinterpret_cast<u32*>(self + 0x11f0);
    unsigned hBits;
    _addcarry_u32(0, static_cast<unsigned>(hInput), 0, &hBits);
    u32 h = static_cast<u32>(hBits);

    u8* owner = nullptr;
    if (IsAssigned(h))
    {
        const Entry& entry = g_EntInfoList_14241F1A8[u32(u16(h))];
        if (entry.serial == h >> 16)
            owner = entry.entity;
    }
    if (owner && reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner))
    {
        int32_t idx = *reinterpret_cast<s16*>(owner + 0x58);
        idx = s16(idx) == -1 ? 0 : idx;
        const char* val = reinterpret_cast<const char* (*)(void*, int32_t, const char*)>(
            (*reinterpret_cast<void***>(g_pPlayerInfo_14D4EC388))[0x180 / 8])(
            g_pPlayerInfo_14D4EC388, idx, "weapon_setting_autocycle_on_empty");
        if (ParseBool_1411ADD80(val) == 0)
            return false;
    }
    return true;
}
