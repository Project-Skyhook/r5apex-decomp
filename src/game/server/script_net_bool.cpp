// @decomp-flags /d2SSAOptimizer-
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

extern "C" EntityList* g_entityList_14D4EC368;
extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
}

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}

template<size_t Offset, u32 Mask, bool Inverted>
static FORCEINLINE int SetNetworkFlag(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;

    // Keep a single receiver address for the field update and network notification.
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &address);
    u32& field = *reinterpret_cast<u32*>(address + Offset);
    const bool enabled = vm->args[1].integer != 0;
    const u32 previous = static_cast<volatile u32&>(field);
    u32 value = previous;
    if (enabled)
    {
        value = Inverted ? value & ~Mask : value | Mask;
        if (previous != value)
        {
            NetworkStateChanged(reinterpret_cast<u8*>(address));
            field = value;
        }
    }
    else
    {
        value = Inverted ? value | Mask : value & ~Mask;
        if (previous != value)
        {
            NetworkStateChanged(reinterpret_cast<u8*>(address));
            field = value;
        }
    }
    return Finish(vm);
}
}

using namespace NetworkScript;

// @decomp va=0x140c8d0e0 symbol=SQ_SetNetworkFlag_140C8D0E0 status=matched name=sub_140c8d0e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140C8D0E0(VM* vm)
{
    return SetNetworkFlag<0x11f4, 0x100, false>(vm);
}

// @decomp va=0x140c8d180 symbol=SQ_SetNetworkFlag_140C8D180 status=matched name=sub_140c8d180 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140C8D180(VM* vm)
{
    return SetNetworkFlag<0x11f4, 0x20, false>(vm);
}

// @decomp va=0x140c8d220 symbol=SQ_SetNetworkFlag_140C8D220 status=matched name=sub_140c8d220 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140C8D220(VM* vm)
{
    return SetNetworkFlag<0x11f4, 0x10, false>(vm);
}

// @decomp va=0x140d13f60 symbol=SQ_SetNetworkFlag_140D13F60 status=matched name=sub_140d13f60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D13F60(VM* vm)
{
    return SetNetworkFlag<0x4a0, 0x4, false>(vm);
}

// @decomp va=0x140d14000 symbol=SQ_SetNetworkFlag_140D14000 status=matched name=sub_140d14000 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D14000(VM* vm)
{
    return SetNetworkFlag<0x4a0, 0x2, false>(vm);
}

// @decomp va=0x140d140a0 symbol=SQ_SetNetworkFlag_140D140A0 status=matched name=sub_140d140a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D140A0(VM* vm)
{
    return SetNetworkFlag<0x4a0, 0x1, false>(vm);
}

// @decomp va=0x140d14a30 symbol=SQ_SetNetworkFlag_140D14A30 status=matched name=sub_140d14a30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D14A30(VM* vm)
{
    return SetNetworkFlag<0xd8, 0x4, false>(vm);
}

// @decomp va=0x140d14de0 symbol=SQ_SetNetworkFlag_140D14DE0 status=matched name=sub_140d14de0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D14DE0(VM* vm)
{
    return SetNetworkFlag<0xd8, 0x400, true>(vm);
}

// @decomp va=0x140d1cd60 symbol=SQ_SetNetworkFlag_140D1CD60 status=matched name=sub_140d1cd60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D1CD60(VM* vm)
{
    return SetNetworkFlag<0xd8, 0x100, false>(vm);
}

// @decomp va=0x140d238f0 symbol=SQ_SetNetworkFlag_140D238F0 status=matched name=sub_140d238f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D238F0(VM* vm)
{
    return SetNetworkFlag<0xdbc, 0x100, false>(vm);
}

// @decomp va=0x140d249b0 symbol=SQ_SetNetworkFlag_140D249B0 status=matched name=sub_140d249b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140D249B0(VM* vm)
{
    return SetNetworkFlag<0xdbc, 0x80, false>(vm);
}

// @decomp va=0x140e65790 symbol=SQ_SetNetworkFlag_140E65790 status=matched name=sub_140e65790 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E65790(VM* vm)
{
    return SetNetworkFlag<0x1210, 0x2, false>(vm);
}

// @decomp va=0x140e65830 symbol=SQ_SetNetworkFlag_140E65830 status=matched name=sub_140e65830 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E65830(VM* vm)
{
    return SetNetworkFlag<0x1210, 0x1, false>(vm);
}

// @decomp va=0x140e68560 symbol=SQ_SetNetworkFlag_140E68560 status=matched name=sub_140e68560 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E68560(VM* vm)
{
    return SetNetworkFlag<0xb10, 0x100, true>(vm);
}

// @decomp va=0x140e68600 symbol=SQ_SetNetworkFlag_140E68600 status=matched name=sub_140e68600 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E68600(VM* vm)
{
    return SetNetworkFlag<0xb10, 0x4, false>(vm);
}

// @decomp va=0x140e68800 symbol=SQ_SetNetworkFlag_140E68800 status=matched name=sub_140e68800 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E68800(VM* vm)
{
    return SetNetworkFlag<0xb5c, 0x8, false>(vm);
}

// @decomp va=0x140e688a0 symbol=SQ_SetNetworkFlag_140E688A0 status=matched name=sub_140e688a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E688A0(VM* vm)
{
    return SetNetworkFlag<0xb5c, 0x4, false>(vm);
}

// @decomp va=0x140e68cb0 symbol=SQ_SetNetworkFlag_140E68CB0 status=matched name=sub_140e68cb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFlag_140E68CB0(VM* vm)
{
    return SetNetworkFlag<0xb10, 0x1000, true>(vm);
}
