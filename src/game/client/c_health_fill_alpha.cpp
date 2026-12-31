// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "game/client/local_player_handle.h"

extern "C" void SetValue_1406E7C30(void*, float, float, float, float);

// @decomp va=0x14073d210 symbol=SetHealthFillAlpha_14073D210 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void SetHealthFillAlpha_14073D210(void* proxy)
{
    const u32 handle = ClientHandles::g_LocalPlayer_14172E9CC.value;
    if (handle == ~0u)
        return;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    const auto& liveHandle = static_cast<const volatile ClientHandles::LocalPlayerHandle&>(ClientHandles::g_LocalPlayer_14172E9CC);
    if (slot.serial != liveHandle.fields.serial)
        return;
    const byte* player = slot.entity;
    if (!player)
        return;
    const float health = *reinterpret_cast<const float*>(player + 0x3bdc);
    const float one = 1.f;
    const float zero = 0.f;
    SetValue_1406E7C30(proxy, one / health, one, zero, zero);
}
