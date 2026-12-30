#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct LocalPlayer
{
    byte reserved[0x1d18];
    float value;
    byte padding[0x3bdc - 0x1d1c];
    float duration;
};
struct Slot
{
    LocalPlayer* player;
    u32 serial;
    byte reserved[20];
};
extern "C" Slot g_Entities_141F33F58[];
extern "C" u32 g_LocalPlayer_14172E9CC;
extern "C" void ApplyValue_1406C6DA0(void*, u8, float, int, u8, u8);


static FORCEINLINE LocalPlayer* GetLocalPlayer()
{
    const u32 handle = g_LocalPlayer_14172E9CC;
    if (handle == 0xffffffff)
        return nullptr;
    _ReadWriteBarrier();
    auto& slot = g_Entities_141F33F58[handle & 0xffff];
    return slot.serial == (g_LocalPlayer_14172E9CC >> 16) ? slot.player : nullptr;
}
}

// @decomp va=0x1406c7520 symbol=ApplyLocalValue_1406C7520 status=cleaned name=ApplyLocalValue subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyLocalValue_1406C7520(void* self, u8 a, u8 b, u8 c)
{
    if (auto* player = GetLocalPlayer())
        ApplyValue_1406C6DA0(self, a, player->value, a, b, c);
}
