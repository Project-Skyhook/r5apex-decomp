#include "local_player_lookup.h"

namespace
{
extern "C" bool VehicleBase_Vfunc209_14061D0E0(u8*);

static FORCEINLINE u8* ResolveDriver(u32 handle)
{
    const u32 index = static_cast<u16>(handle);
    if (handle != ~0u && ClientHandles::g_ClientEntList_141F33F58[index].serial == (handle >> 16))
        return static_cast<u8*>(ClientHandles::g_ClientEntList_141F33F58[index].entity);
    return nullptr;
}
}

// @decomp va=0x1406e0f90 symbol=CheckVehicleLocalDriver_1406E0F90 status=cleaned name=C_PlayerVehicle::vfunc_209 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckVehicleLocalDriver_1406E0F90(u8* self)
{
    if (self[0x1320] != 0 && ClientHandles::ResolveLocalByIndex(ClientHandles::g_LocalPlayer_14172E9CC) == ResolveDriver(*reinterpret_cast<u32*>(self + 0x1304)))
        return true;
    return VehicleBase_Vfunc209_14061D0E0(self);
}
