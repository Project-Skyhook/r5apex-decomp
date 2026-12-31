#include "game/server/entity_handle_resolve.h"

namespace
{
extern "C" void DevWarning_8ddb70(const char* fmt, ...);
extern "C" bool DropPodRemovePassenger_140E3D810(u8* self, u8* passenger);
}

// @decomp va=0x140e3e9b0 size=189 symbol=VehicleRemovePassenger_140E3E9B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool VehicleRemovePassenger_140E3E9B0(u8* self, u8* passenger)
{
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(passenger) + 0x2e8))(passenger))
    {
        DevWarning_8ddb70("Cannot remove non-player passenger from a drop pod!");
        return false;
    }
    u8* driver = ServerHandles::ResolveHandle(*reinterpret_cast<u32*>(self + 0x11f0));
    if (passenger == driver)
    {
        DevWarning_8ddb70("Cannot pass driver of a vehicle to VehicleRemovePassenger! Use VehicleRemoveDriver instead.");
        return false;
    }
    u8* target = (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(passenger) + 0x2e8))(passenger) ? passenger : nullptr;
    return DropPodRemovePassenger_140E3D810(self, target);
}
