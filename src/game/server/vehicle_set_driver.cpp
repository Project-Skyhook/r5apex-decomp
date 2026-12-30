#include "game/server/entity_slot_handle.h"

extern "C" void Warning_1408DDB70(const char* msg, ...);
extern "C" bool IsPassenger_140C448D0(void* vehicle, void* player);
extern "C" void StartVehicle_140E3D070(void* vehicle);
extern "C" void AttachDriver_140E3D4E0(void* vehicle, void* player);

extern "C" u8* g_Global_14D4EC368;

static inline void MarkEntityChanged(u8* ent)
{
    short edict = *reinterpret_cast<const short*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(*reinterpret_cast<u8**>(g_Global_14D4EC368 + 0x78) + 2LL * edict + 0x40);
        _InterlockedOr16(flags, 0x200);
    }
}

// @decomp-flags /O2 /fp:precise
// @decomp va=0x140e3e700 size=446 symbol=CPlayerVehicle_VehicleSetDriver status=cleaned name=CPlayerVehicle::VehicleSetDriver subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerVehicle_VehicleSetDriver(u8* self, u8* driver)
{
    using IsPlayerFn = bool(__fastcall*)(u8*);
    if (!(*reinterpret_cast<IsPlayerFn*>(*reinterpret_cast<u8**>(driver) + 0x2E8))(driver))
    {
        Warning_1408DDB70("Cannot set non-player entity as the driver of a drop pod!");
        return;
    }

    u8* newDriver = (*reinterpret_cast<IsPlayerFn*>(*reinterpret_cast<u8**>(driver) + 0x2E8))(driver) ? driver : nullptr;

    if (reinterpret_cast<ServerHandles::SlotHandle*>(self + 0x11F0)->Resolve<false>())
    {
        Warning_1408DDB70("Cannot call VehicleSetDriver on a vehicle that already has a driver! Call VehicleRemoveDriver first!");
        return;
    }

    if (IsPassenger_140C448D0(self, newDriver))
    {
        Warning_1408DDB70("Cannot set a player that is already in the vehicle to be a driver of that vehicle!");
        return;
    }

    if (reinterpret_cast<ServerHandles::SlotHandle*>(newDriver + 0x6120)->Resolve<false>())
    {
        Warning_1408DDB70("Cannot set a player that already has a vehicle to be the driver of another vehicle! Remove from that first vehicle first!");
        return;
    }

    AttachDriver_140E3D4E0(self, newDriver);

    auto id = *reinterpret_cast<u32*>(self + 0x11F0);
    u8* curDriverEnt = nullptr;
    if (ServerHandles::IsAssigned(id))
    {
        auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(id)];
        curDriverEnt = slot.serial == id >> 16 ? slot.entity : nullptr;
    }
    if (curDriverEnt != newDriver)
    {
        MarkEntityChanged(self);
        *reinterpret_cast<u32*>(self + 0x11F0) = *reinterpret_cast<u32*>(newDriver + 0x8);
    }

    if (!*(self + 0x120C))
    {
        StartVehicle_140E3D070(self);
    }

    u8* globals = g_Global_14D4EC368;
    float curTime = *reinterpret_cast<float*>(globals + 0x10);
    if (*reinterpret_cast<float*>(self + 0x11F4) != curTime)
    {
        short edict = *reinterpret_cast<const short*>(self + 0x58);
        if (edict != -1)
        {
            short* flags = reinterpret_cast<short*>(*reinterpret_cast<u8**>(globals + 0x78) + 2LL * edict + 0x40);
            _InterlockedOr16(flags, 0x200);
            curTime = *reinterpret_cast<float*>(globals + 0x10);
        }
        *reinterpret_cast<float*>(self + 0x11F4) = curTime;
    }
}
