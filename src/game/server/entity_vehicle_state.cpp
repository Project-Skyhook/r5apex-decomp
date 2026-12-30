#include "game/server/entity_handle_lookup.h"

static FORCEINLINE bool HasParent(u32 handle)
{
    if (handle == ~0u)
        return false;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) && slot.entity;
}

static FORCEINLINE u8* ResolveVehicle(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    if (ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16))
        return ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].entity;
    return nullptr;
}

extern "C" void* Server_GetActiveHandleEnt_140FD89F0(void*);

// @decomp va=0x140be96c0 symbol=CheckEntityVehicle_140BE96C0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE bool CheckEntityVehicle_140BE96C0(u8* self)
{
    if (HasParent(*reinterpret_cast<u32*>(self + 0x3c4)))
        return true;
    auto vehicle = ResolveVehicle(*reinterpret_cast<u32*>(self + 0x67d4));
    if (vehicle && Server_GetActiveHandleEnt_140FD89F0(vehicle))
        return true;
    if (self[0x67b8] && self[0x6781])
        return true;
    return false;
}
