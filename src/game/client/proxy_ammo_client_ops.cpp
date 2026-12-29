#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client material proxies: player clip, max clip, remaining, and max carry ammo bindings.
// ---------------------------------------------------------------------------

extern "C" void GetAmmoCounts_14073D360(int*, int*, int*, int*);
extern "C" void SetProxyValue_1406E7A50(void*, float);

// @decomp va=0x14073d4e0 symbol=CPlayerClipAmmoProxy_Bind_73D4E0 status=cleaned name=CPlayerClipAmmoProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayerClipAmmoProxy_Bind_73D4E0(void* self, void* entity)
{
    int count;
    {
        int clip, maxClip, remaining, maxCarry;
        GetAmmoCounts_14073D360(&clip, &maxClip, &remaining, &maxCarry);
        count = clip;
    }
    SetProxyValue_1406E7A50(self, static_cast<float>(count));
}

// @decomp va=0x14073d570 symbol=CPlayerMaxClipAmmoProxy_Bind_73D570 status=cleaned name=CPlayerMaxClipAmmoProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayerMaxClipAmmoProxy_Bind_73D570(void* self, void* entity)
{
    int count;
    {
        int clip, maxClip, remaining, maxCarry;
        GetAmmoCounts_14073D360(&clip, &maxClip, &remaining, &maxCarry);
        count = maxClip;
    }
    SetProxyValue_1406E7A50(self, static_cast<float>(count));
}

// @decomp va=0x14073d7d0 symbol=CPlayerRemainingAmmoProxy_Bind_73D7D0 status=cleaned name=CPlayerRemainingAmmoProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayerRemainingAmmoProxy_Bind_73D7D0(void* self, void* entity)
{
    int count;
    {
        int clip, maxClip, remaining, maxCarry;
        GetAmmoCounts_14073D360(&clip, &maxClip, &remaining, &maxCarry);
        count = remaining;
    }
    SetProxyValue_1406E7A50(self, static_cast<float>(count));
}

// @decomp va=0x14073d950 symbol=CPlayerMaxCarryAmmoProxy_Bind_73D950 status=cleaned name=CPlayerMaxCarryAmmoProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayerMaxCarryAmmoProxy_Bind_73D950(void* self, void* entity)
{
    int count;
    {
        int clip, maxClip, remaining, maxCarry;
        GetAmmoCounts_14073D360(&clip, &maxClip, &remaining, &maxCarry);
        count = maxCarry;
    }
    SetProxyValue_1406E7A50(self, static_cast<float>(count));
}
