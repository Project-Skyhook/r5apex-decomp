// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "game/client/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"
#include <string.h>

namespace
{
struct LocalPlayerHandle
{
    u16 slot, serial;
};
extern "C" const LocalPlayerHandle g_LocalHandle_14172E9CC;
extern "C" u32 g_Offset_142386238;
extern "C" float Player_GetFOV_140861560(void*);
extern "C" float GetFovScale_140860F40();
extern "C" __declspec(noalias) float Floor_141201848(float);
}

// @decomp va=0x14083f520 symbol=ParticleQuery_GetFovRatio_14083F520 status=cleaned name=C_ParticleSystemQuery::vfunc_18 subsys=client_entities
extern "C" DECOMP_NOINLINE float ParticleQuery_GetFovRatio_14083F520(void*)
{
    u32 handle;
    memcpy(&handle, &g_LocalHandle_14172E9CC, sizeof(handle));
    if (handle == ~0u)
        goto noPlayer;
    {
        auto* slot = &ClientHandles::g_ClientEntList_141F33F58[static_cast<u16>(handle)];
        const auto& serial = PointerOps::ThroughSimd(slot)->serial;
        _ReadBarrier();
        if (serial != g_LocalHandle_14172E9CC.serial)
            goto noPlayer;
        auto* player = slot->entity;
        if (!player)
            goto noPlayer;

        const float actualFov = Player_GetFOV_140861560(player);
        const float scale = GetFovScale_140860F40();
        const auto* data = *reinterpret_cast<byte* const*>(player + 0x2240);
        const float base = *reinterpret_cast<const float*>(data + g_Offset_142386238);
        const float rounded = Floor_141201848(scale * base + 0.5f);
        return actualFov / static_cast<float>(static_cast<int>(static_cast<float>(static_cast<int>(rounded))));
    }
noPlayer:
    return 0.0f;
}
