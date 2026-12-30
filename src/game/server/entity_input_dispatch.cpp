#include "tier0/platform.h"

namespace src_u14 { namespace BrushVisibility { struct Brush; } }
namespace ag_u1 { namespace EntD8E420 { struct BaseEntity; } }

extern "C" void Door_FinishClose_140C32590(u8* self);

// @decomp va=0x140c32750 symbol=DispatchDoorClose status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchDoorClose(u8* self)
{
    Door_FinishClose_140C32590(self);
}

extern "C" void DisablePhysicsIfEnabled_140D6AC70(u8* self);

// @decomp va=0x140d6ac10 symbol=DispatchDisableBrush status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchDisableBrush(u8* self)
{
    DisablePhysicsIfEnabled_140D6AC70(self);
}

extern "C" void EnableBrush(src_u14::BrushVisibility::Brush* self);

// @decomp va=0x140d6ac20 symbol=DispatchEnableBrush status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEnableBrush(src_u14::BrushVisibility::Brush* self)
{
    EnableBrush(self);
}

extern "C" void ActivateNetworkSlot_140D743F0(u8* self);

// @decomp va=0x140d74500 symbol=DispatchActivateNetworkSlot status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchActivateNetworkSlot(u8* self)
{
    ActivateNetworkSlot_140D743F0(self);
}

extern "C" void InitEntityShadow_140D8E420(ag_u1::EntD8E420::BaseEntity* self);

// @decomp va=0x140d8e380 symbol=DispatchInitShadow status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchInitShadow(ag_u1::EntD8E420::BaseEntity* self)
{
    InitEntityShadow_140D8E420(self);
}
