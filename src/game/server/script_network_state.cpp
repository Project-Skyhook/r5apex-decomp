// @decomp-flags /fp:precise /d2SSAOptimizer-
// Squirrel bindings updating networked entity flags and state fields with change notifications.
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkScript
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

using namespace NetworkScript;

// @decomp va=0x140d22b00 symbol=SQ_SetNetFlag_D22B00 status=cleaned name=SQ_SetNetFlag_D22B00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_D22B00(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0xdbc) |= 0x10000u;
    return Finish(vm);
}

// @decomp va=0x140d22b80 symbol=SQ_SetNetFlag_D22B80 status=cleaned name=SQ_SetNetFlag_D22B80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_D22B80(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0xdbc) |= 0x8000u;
    return Finish(vm);
}

// @decomp va=0x140e73aa0 symbol=SQ_ClearNetFlag_E73AA0 status=cleaned name=SQ_ClearNetFlag_E73AA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E73AA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffffdfffu;
    return Finish(vm);
}

// @decomp va=0x140e73b20 symbol=SQ_SetNetFlag_E73B20 status=cleaned name=SQ_SetNetFlag_E73B20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E73B20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x2000u;
    return Finish(vm);
}

// @decomp va=0x140e73ba0 symbol=SQ_ClearNetFlag_E73BA0 status=cleaned name=SQ_ClearNetFlag_E73BA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E73BA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffffefffu;
    return Finish(vm);
}

// @decomp va=0x140e73c20 symbol=SQ_SetNetFlag_E73C20 status=cleaned name=SQ_SetNetFlag_E73C20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E73C20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x1000u;
    return Finish(vm);
}

// @decomp va=0x140e73ca0 symbol=SQ_ClearNetFlag_E73CA0 status=cleaned name=SQ_ClearNetFlag_E73CA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E73CA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffff7ffu;
    return Finish(vm);
}

// @decomp va=0x140e73d20 symbol=SQ_SetNetFlag_E73D20 status=cleaned name=SQ_SetNetFlag_E73D20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E73D20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x800u;
    return Finish(vm);
}

// @decomp va=0x140e73da0 symbol=SQ_ClearNetFlag_E73DA0 status=cleaned name=SQ_ClearNetFlag_E73DA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E73DA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffffff7fu;
    return Finish(vm);
}

// @decomp va=0x140e73e20 symbol=SQ_SetNetFlag_E73E20 status=cleaned name=SQ_SetNetFlag_E73E20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E73E20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x80u;
    return Finish(vm);
}

// @decomp va=0x140e73ea0 symbol=SQ_ClearNetFlag_E73EA0 status=cleaned name=SQ_ClearNetFlag_E73EA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E73EA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffffffbfu;
    return Finish(vm);
}

// @decomp va=0x140e73f20 symbol=SQ_SetNetFlag_E73F20 status=cleaned name=SQ_SetNetFlag_E73F20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E73F20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x40u;
    return Finish(vm);
}

// @decomp va=0x140e73fa0 symbol=SQ_SetNetFlag_E73FA0 status=cleaned name=SQ_SetNetFlag_E73FA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E73FA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x20u;
    return Finish(vm);
}

// @decomp va=0x140e74020 symbol=SQ_ClearNetFlag_E74020 status=cleaned name=SQ_ClearNetFlag_E74020 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74020(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffffffefu;
    return Finish(vm);
}

// @decomp va=0x140e740a0 symbol=SQ_SetNetFlag_E740A0 status=cleaned name=SQ_SetNetFlag_E740A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E740A0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x10u;
    return Finish(vm);
}

// @decomp va=0x140e74190 symbol=SQ_ClearNetFlag_E74190 status=cleaned name=SQ_ClearNetFlag_E74190 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74190(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffff7fffu;
    return Finish(vm);
}

// @decomp va=0x140e74210 symbol=SQ_SetNetFlag_E74210 status=cleaned name=SQ_SetNetFlag_E74210 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E74210(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x8000u;
    return Finish(vm);
}

// @decomp va=0x140e74300 symbol=SQ_ClearNetFlag_E74300 status=cleaned name=SQ_ClearNetFlag_E74300 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74300(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xffffbfffu;
    return Finish(vm);
}

// @decomp va=0x140e74380 symbol=SQ_SetNetFlag_E74380 status=cleaned name=SQ_SetNetFlag_E74380 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E74380(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x4000u;
    return Finish(vm);
}

// @decomp va=0x140e74470 symbol=SQ_ClearNetFlag_E74470 status=cleaned name=SQ_ClearNetFlag_E74470 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74470(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffffff7u;
    return Finish(vm);
}

// @decomp va=0x140e744f0 symbol=SQ_SetNetFlag_E744F0 status=cleaned name=SQ_SetNetFlag_E744F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E744F0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 8u;
    return Finish(vm);
}

// @decomp va=0x140e74760 symbol=SQ_ClearNetFlag_E74760 status=cleaned name=SQ_ClearNetFlag_E74760 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74760(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffffffbu;
    return Finish(vm);
}

// @decomp va=0x140e747e0 symbol=SQ_SetNetFlag_E747E0 status=cleaned name=SQ_SetNetFlag_E747E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E747E0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 4u;
    return Finish(vm);
}

// @decomp va=0x140e74860 symbol=SQ_ClearNetFlag_E74860 status=cleaned name=SQ_ClearNetFlag_E74860 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74860(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffffbffu;
    return Finish(vm);
}

// @decomp va=0x140e748e0 symbol=SQ_SetNetFlag_E748E0 status=cleaned name=SQ_SetNetFlag_E748E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E748E0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x400u;
    return Finish(vm);
}

// @decomp va=0x140e74a80 symbol=SQ_ClearNetFlag_E74A80 status=cleaned name=SQ_ClearNetFlag_E74A80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74A80(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffffdffu;
    return Finish(vm);
}

// @decomp va=0x140e74b00 symbol=SQ_SetNetFlag_E74B00 status=cleaned name=SQ_SetNetFlag_E74B00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E74B00(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 0x200u;
    return Finish(vm);
}

// @decomp va=0x140e74c80 symbol=SQ_ClearNetFlag_E74C80 status=cleaned name=SQ_ClearNetFlag_E74C80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74C80(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffffeffu;
    return Finish(vm);
}

// @decomp va=0x140e74d50 symbol=SQ_ClearNetFlag_E74D50 status=cleaned name=SQ_ClearNetFlag_E74D50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearNetFlag_E74D50(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) &= 0xfffffffeu;
    return Finish(vm);
}

// @decomp va=0x140e74dd0 symbol=SQ_SetNetFlag_E74DD0 status=cleaned name=SQ_SetNetFlag_E74DD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetFlag_E74DD0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    *reinterpret_cast<u32*>(entity + 0x6128) |= 1u;
    return Finish(vm);
}

// @decomp va=0x140bc9de0 symbol=SQ_UpdateNetBool_BC9DE0 status=cleaned name=SQ_UpdateNetBool_BC9DE0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_BC9DE0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x24a1);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140bc9ed0 symbol=SQ_UpdateNetState_BC9ED0 status=cleaned name=SQ_UpdateNetState_BC9ED0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_BC9ED0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x3a4);
    const u32 value = 0x13u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d15270 symbol=SQ_UpdateNetState_D15270 status=cleaned name=SQ_UpdateNetState_D15270 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_D15270(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x4c4);
    const u32 value = 7u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d17830 symbol=SQ_UpdateNetBool_D17830 status=cleaned name=SQ_UpdateNetBool_D17830 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_D17830(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xfc);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d1a3d0 symbol=SQ_UpdateNetState_D1A3D0 status=cleaned name=SQ_UpdateNetState_D1A3D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_D1A3D0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xac8);
    const u8 value = 0u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d1e3d0 symbol=SQ_UpdateNetBool_D1E3D0 status=cleaned name=SQ_UpdateNetBool_D1E3D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_D1E3D0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x170d);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d24b80 symbol=SQ_UpdateNetState_D24B80 status=cleaned name=SQ_UpdateNetState_D24B80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_D24B80(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb21);
    const u8 value = 0u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d24cd0 symbol=SQ_UpdateNetBool_D24CD0 status=cleaned name=SQ_UpdateNetBool_D24CD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_D24CD0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb20);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e651b0 symbol=SQ_UpdateNetState_E651B0 status=cleaned name=SQ_UpdateNetState_E651B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_E651B0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x120c);
    const u8 value = 0u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e6bb10 symbol=SQ_UpdateNetState_E6BB10 status=cleaned name=SQ_UpdateNetState_E6BB10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_E6BB10(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x6d20);
    const u32 value = 2u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e6bba0 symbol=SQ_UpdateNetState_E6BBA0 status=cleaned name=SQ_UpdateNetState_E6BBA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_E6BBA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x6d20);
    const u32 value = 1u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e707e0 symbol=SQ_UpdateNetBool_E707E0 status=cleaned name=SQ_UpdateNetBool_E707E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_E707E0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x695d);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e70950 symbol=SQ_UpdateNetBool_E70950 status=cleaned name=SQ_UpdateNetBool_E70950 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_E70950(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x6956);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e71900 symbol=SQ_UpdateNetState_E71900 status=cleaned name=SQ_UpdateNetState_E71900 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_E71900(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x67c4);
    const u8 value = 0u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e71990 symbol=SQ_UpdateNetState_E71990 status=cleaned name=SQ_UpdateNetState_E71990 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_E71990(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x67c4);
    const u8 value = 1u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e7a8a0 symbol=SQ_UpdateNetBool_E7A8A0 status=cleaned name=SQ_UpdateNetBool_E7A8A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_E7A8A0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x6910);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140fe0e40 symbol=SQ_UpdateNetState_FE0E40 status=cleaned name=SQ_UpdateNetState_FE0E40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_FE0E40(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x24e4);
    const u8 value = 0u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140fe2c00 symbol=SQ_UpdateNetBool_FE2C00 status=cleaned name=SQ_UpdateNetBool_FE2C00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_FE2C00(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x11fd);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x141021fb0 symbol=SQ_UpdateNetState_021FB0 status=cleaned name=SQ_UpdateNetState_021FB0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_021FB0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0x1586);
    const u8 value = 1u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x141037940 symbol=SQ_UpdateNetBool_037940 status=cleaned name=SQ_UpdateNetBool_037940 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_037940(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb53);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x1410379d0 symbol=SQ_UpdateNetBool_0379D0 status=cleaned name=SQ_UpdateNetBool_0379D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_0379D0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb52);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x141037b20 symbol=SQ_UpdateNetBool_037B20 status=cleaned name=SQ_UpdateNetBool_037B20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetBool_037B20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb51);
    const u8 value = vm->args[1].integer != 0;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x141037c10 symbol=SQ_UpdateNetState_037C10 status=cleaned name=SQ_UpdateNetState_037C10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_037C10(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb50);
    const u8 value = 0u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x141037ca0 symbol=SQ_UpdateNetState_037CA0 status=cleaned name=SQ_UpdateNetState_037CA0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_UpdateNetState_037CA0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8& field = *reinterpret_cast<u8*>(entity + 0xb50);
    const u8 value = 1u;
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}
