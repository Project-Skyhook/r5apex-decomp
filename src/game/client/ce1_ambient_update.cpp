#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_AmbientGeneric::vfunc_9 (UpdateAmbientSound).
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity;
struct ClientNetworkable;
extern "C" bool IsAmbientSoundReady_1405E2AA0(ClientEntity*);
extern "C" void UpdateNetworkable_14061B960(ClientNetworkable*, int, float, float);
}

// @decomp va=0x1405e2bd0 symbol=UpdateAmbientSound_1405E2BD0 status=cleaned name=C_AmbientGeneric::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateAmbientSound_1405E2BD0(ClientNetworkable* networkable, int updateType,
                                                             float oldTime, float newTime)
{
    if (updateType != 2 || IsAmbientSoundReady_1405E2AA0(
            reinterpret_cast<ClientEntity*>(reinterpret_cast<byte*>(networkable) - 0x18)))
        UpdateNetworkable_14061B960(networkable, updateType, oldTime, newTime);
}
