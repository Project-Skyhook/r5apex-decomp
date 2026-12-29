// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server player context action state setters and clearers (vehicle, revive, battery, fastball).
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkScript
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
}

static FORCEINLINE void NetworkStateChanged(const u8* entity)
{
    int index = *reinterpret_cast<const u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(NetworkScript::g_entityList->flags + (short)index + 32, 0x200);
}

extern "C" const char* g_ContextActionNames_14131AF90[];
extern "C" void SQ_FieldError_8DDB70(const char*, ...);

// @decomp va=0x140b56140 symbol=ContextAction_ClearBusy_B56140 status=cleaned name=ContextAction_ClearBusy subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_ClearBusy_B56140(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 1)
        return SQ_FieldError_8DDB70("ContextAction_ClearBusy: Not currently in a busy context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 0;
}

// @decomp va=0x140b56200 symbol=ContextAction_ClearInVehicle_B56200 status=cleaned name=ContextAction_ClearInVehicle subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_ClearInVehicle_B56200(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 8)
        return SQ_FieldError_8DDB70("ContextAction_ClearInVehicle: Not currently in a vehicle context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 0;
}

// @decomp va=0x140b56380 symbol=ContextAction_ClearReviving_B56380 status=cleaned name=ContextAction_ClearReviving subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_ClearReviving_B56380(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 11)
        return SQ_FieldError_8DDB70("ContextAction_ClearReviving: Not currently in a reviving context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 0;
}

// @decomp va=0x140b56440 symbol=ContextAction_ClearBeingRevived_B56440 status=cleaned name=ContextAction_ClearBeingRevived subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_ClearBeingRevived_B56440(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 12)
        return SQ_FieldError_8DDB70("ContextAction_ClearBeingRevived: Not currently in a being-reviving context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 0;
}

// @decomp va=0x140cd8010 symbol=ContextAction_ClearBatteryRequest_CD8010 status=cleaned name=ContextAction_ClearBatteryRequest subsys=server_and_world
extern "C" DECOMP_NOINLINE void ContextAction_ClearBatteryRequest_CD8010(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 5)
        return SQ_FieldError_8DDB70("Not currently requisitioning battery: %s", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 0;
}

// @decomp va=0x140b561a0 symbol=ContextAction_SetInVehicle_B561A0 status=cleaned name=ContextAction_SetInVehicle subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_SetInVehicle_B561A0(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 0)
        return SQ_FieldError_8DDB70("ContextAction_SetInVehicle: Already in the middle of a context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 8;
}

// @decomp va=0x140b56260 symbol=ContextAction_SetFastball_B56260 status=cleaned name=ContextAction_SetFastball subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_SetFastball_B56260(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 0)
        return SQ_FieldError_8DDB70("ContextAction_SetFastball: Already in the middle of a context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 10;
}

// @decomp va=0x140b56320 symbol=ContextAction_SetReviving_B56320 status=cleaned name=ContextAction_SetReviving subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_SetReviving_B56320(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 0)
        return SQ_FieldError_8DDB70("ContextAction_SetReviving: Already in the middle of a context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 11;
}

// @decomp va=0x140b563e0 symbol=ContextAction_SetBeingRevived_B563E0 status=cleaned name=ContextAction_SetBeingRevived subsys=particles
extern "C" DECOMP_NOINLINE void ContextAction_SetBeingRevived_B563E0(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 0)
        return SQ_FieldError_8DDB70("ContextAction_SetBeingRevived: Already in the middle of a context action: %s\n", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 12;
}

// @decomp va=0x140cd7fb0 symbol=ContextAction_RequestBattery_CD7FB0 status=cleaned name=ContextAction_RequestBattery subsys=server_and_world
extern "C" DECOMP_NOINLINE void ContextAction_RequestBattery_CD7FB0(u8* entity)
{
    int& action = *reinterpret_cast<int*>(entity + 0x17fc);
    int previous = action;
    if (previous != 0)
        return SQ_FieldError_8DDB70("Already performing a context action: %s", g_ContextActionNames_14131AF90[previous]);
    NetworkStateChanged(entity);
    action = 5;
}
