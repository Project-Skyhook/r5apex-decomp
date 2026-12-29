// CPlayerVehicle::VehicleAddPassenger implementation.
#include "tier0/platform.h"

extern "C" int sub_1408DDB70(const char* fmt, ...);
extern "C" bool sub_140C448D0(void* vehicle, void* player);
extern "C" void sub_140E3D070(void* vehicle);
extern "C" void sub_140E3D4E0(void* vehicle, void* player);

extern "C" u8 g_Global_14241F1A8[];

struct CEntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u32 _pad;
    u8 _rest[0x30 - 0x10];
};

struct EHandle
{
    u32 m_Index;

    FORCEINLINE void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfo* pInfo = &reinterpret_cast<CEntInfo*>(g_Global_14241F1A8)[m_Index & 0xFFFF];
        if (pInfo->m_SerialNumber != (m_Index >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
};

struct CBaseEntity_PVVtbl
{
    u8 _pad0[0x2E8];
    bool (*IsPlayer)(void* self); // 0x2E8 (744)
};

struct CBaseEntity_PV
{
    CBaseEntity_PVVtbl* vtbl;
};

struct CPlayerVehicle_Add
{
    u8 _pad0[0x120C];
    u8 m_vehicleActivated; // 0x120C
};

// @decomp va=0x140e3e8c0 symbol=CPlayerVehicle_VehicleAddPassenger status=cleaned name=CPlayerVehicle::VehicleAddPassenger subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerVehicle_VehicleAddPassenger(CPlayerVehicle_Add* self, CBaseEntity_PV* passenger)
{
    if (!passenger->vtbl->IsPlayer(passenger))
    {
        sub_1408DDB70("Cannot add non-player entity as a passenger to a drop pod!");
        return;
    }

    CBaseEntity_PV* player = passenger->vtbl->IsPlayer(passenger) ? passenger : nullptr;
    if (sub_140C448D0(self, player))
    {
        sub_1408DDB70("Cannot add a player that is already in a vehicle to the same vehicle!");
        return;
    }

    EHandle* vehicleHandle = reinterpret_cast<EHandle*>(reinterpret_cast<u8*>(player) + 24864);
    if (vehicleHandle->Get())
    {
        sub_1408DDB70("Cannot set a player that already has a vehicle to be a passenger in another vehicle! Remove from that first vehicle first!");
        return;
    }

    sub_140E3D4E0(self, player);
    if (!self->m_vehicleActivated)
        sub_140E3D070(self);
}
