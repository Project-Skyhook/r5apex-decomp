#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CEntInfo48
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    byte pad[36];
};

extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" void DevWarning_8ddb70(const char* fmt, ...);
extern "C" bool DropPodRemovePassenger_140E3D810(u8* self, u8* passenger);

static inline u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo48& slot = g_EntList_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(u16(h)))];
    if (slot.m_SerialNumber == static_cast<s32>(h >> 16))
        return slot.m_pEntity;
    return nullptr;
}
}

// @decomp va=0x140e3e9b0 size=189 symbol=VehicleRemovePassenger_140E3E9B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool VehicleRemovePassenger_140E3E9B0(u8* self, u8* passenger)
{
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(passenger) + 0x2e8))(passenger))
    {
        DevWarning_8ddb70("Cannot remove non-player passenger from a drop pod!");
        return false;
    }
    u8* driver = ResolveHandle(*reinterpret_cast<u32*>(self + 0x11f0));
    if (passenger == driver)
    {
        DevWarning_8ddb70("Cannot pass driver of a vehicle to VehicleRemovePassenger! Use VehicleRemoveDriver instead.");
        return false;
    }
    u8* target = (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(passenger) + 0x2e8))(passenger) ? passenger : nullptr;
    return DropPodRemovePassenger_140E3D810(self, target);
}
