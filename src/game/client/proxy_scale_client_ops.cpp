#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client material proxies: player proximity, view, and speed proxy initializers.
// ---------------------------------------------------------------------------

struct PlayerMaterialProxy { u8 pad[0x20]; float scale; };
extern "C" bool InitProxy_1406E7910(PlayerMaterialProxy*, void*, void*);
extern "C" float GetProxyFloat_140474A20(void*, const char*, float);

// @decomp va=0x14073a930 symbol=CPlayerProximityProxy_Init_73A930 status=cleaned name=CPlayerProximityProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPlayerProximityProxy_Init_73A930(PlayerMaterialProxy* self, void* material, void* values)
{
    if (!InitProxy_1406E7910(self, material, values))
        return false;
    self->scale = GetProxyFloat_140474A20(values, "scale", 0.002f);
    return true;
}

// @decomp va=0x14073abd0 symbol=CPlayerViewProxy_Init_73ABD0 status=cleaned name=CPlayerViewProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPlayerViewProxy_Init_73ABD0(PlayerMaterialProxy* self, void* material, void* values)
{
    if (!InitProxy_1406E7910(self, material, values))
        return false;
    self->scale = GetProxyFloat_140474A20(values, "scale", 2.0f);
    return true;
}

// @decomp va=0x14073ae20 symbol=CPlayerSpeedProxy_Init_73AE20 status=cleaned name=CPlayerSpeedProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPlayerSpeedProxy_Init_73AE20(PlayerMaterialProxy* self, void* material, void* values)
{
    if (!InitProxy_1406E7910(self, material, values))
        return false;
    self->scale = GetProxyFloat_140474A20(values, "scale", 0.005f);
    return true;
}
