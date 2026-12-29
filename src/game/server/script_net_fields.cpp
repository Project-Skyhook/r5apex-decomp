// @decomp-flags /fp:precise /d2SSAOptimizer-
// Squirrel bindings updating networked entity fields and flags.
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

// @decomp va=0x140d12830 symbol=SQ_NetUpdateFlag_140d12830 status=cleaned name=SQ_NetUpdateFlag_140d12830 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d12830(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous | 0x100000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d13440 symbol=SQ_NetUpdateFlag_140d13440 status=cleaned name=SQ_NetUpdateFlag_140d13440 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d13440(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x3a8);
    const u32 previous = field;
    const u32 value = previous | 0x800u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d151e0 symbol=SQ_NetUpdateFlag_140d151e0 status=cleaned name=SQ_NetUpdateFlag_140d151e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d151e0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous | 0x2000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d227a0 symbol=SQ_NetUpdateFlag_140d227a0 status=cleaned name=SQ_NetUpdateFlag_140d227a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d227a0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xdbc);
    const u32 previous = field;
    const u32 value = previous | 0x2000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d22830 symbol=SQ_NetUpdateFlag_140d22830 status=cleaned name=SQ_NetUpdateFlag_140d22830 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d22830(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xdbc);
    const u32 previous = field;
    const u32 value = previous | 0x1000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d228c0 symbol=SQ_NetUpdateFlag_140d228c0 status=cleaned name=SQ_NetUpdateFlag_140d228c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d228c0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xdbc);
    const u32 previous = field;
    const u32 value = previous | 0x800u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e68de0 symbol=SQ_NetUpdateFlag_140e68de0 status=cleaned name=SQ_NetUpdateFlag_140e68de0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140e68de0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xb10);
    const u32 previous = field;
    const u32 value = previous | 0x800u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e6a390 symbol=SQ_NetUpdateFlag_140e6a390 status=cleaned name=SQ_NetUpdateFlag_140e6a390 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140e6a390(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous | 0x20000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e78a90 symbol=SQ_NetUpdateFlag_140e78a90 status=cleaned name=SQ_NetUpdateFlag_140e78a90 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140e78a90(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous | 0x10000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d127a0 symbol=SQ_NetUpdateFlag_140d127a0 status=cleaned name=SQ_NetUpdateFlag_140d127a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d127a0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous & ~0x100000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d134d0 symbol=SQ_NetUpdateFlag_140d134d0 status=cleaned name=SQ_NetUpdateFlag_140d134d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d134d0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x3a8);
    const u32 previous = field;
    const u32 value = previous & ~0x800u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d15150 symbol=SQ_NetUpdateFlag_140d15150 status=cleaned name=SQ_NetUpdateFlag_140d15150 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140d15150(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous & ~0x2000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e68d50 symbol=SQ_NetUpdateFlag_140e68d50 status=cleaned name=SQ_NetUpdateFlag_140e68d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140e68d50(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xb10);
    const u32 previous = field;
    const u32 value = previous & ~0x800u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e6a420 symbol=SQ_NetUpdateFlag_140e6a420 status=cleaned name=SQ_NetUpdateFlag_140e6a420 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140e6a420(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous & ~0x20000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e78a00 symbol=SQ_NetUpdateFlag_140e78a00 status=cleaned name=SQ_NetUpdateFlag_140e78a00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateFlag_140e78a00(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = previous & ~0x10000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e70d30 symbol=SQ_NetWriteByte_140e70d30 status=cleaned name=SQ_NetWriteByte_140e70d30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetWriteByte_140e70d30(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    entity[0x67d0] = 0;
    return Finish(vm);
}

// @decomp va=0x140e70db0 symbol=SQ_NetWriteByte_140e70db0 status=cleaned name=SQ_NetWriteByte_140e70db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetWriteByte_140e70db0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    entity[0x67d0] = 1;
    return Finish(vm);
}

// @decomp va=0x140fe05b0 symbol=SQ_NetWriteByte_140fe05b0 status=cleaned name=SQ_NetWriteByte_140fe05b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_NetWriteByte_140fe05b0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    entity[0xe7c] = 0;
    return Finish(vm);
}

// @decomp va=0x140fe0630 symbol=SQ_NetWriteByte_140fe0630 status=cleaned name=SQ_NetWriteByte_140fe0630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_NetWriteByte_140fe0630(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    NetworkStateChanged(entity);
    entity[0xe7c] = 1;
    return Finish(vm);
}

// @decomp va=0x140d23040 symbol=SQ_NetUpdateField_140d23040 status=cleaned name=SQ_NetUpdateField_140d23040 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d23040(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xdbc);
    const u32 previous = field;
    const u32 value = previous & 0xfffffbf7u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d230d0 symbol=SQ_NetUpdateField_140d230d0 status=cleaned name=SQ_NetUpdateField_140d230d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d230d0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xdbc);
    const u32 previous = field;
    const u32 value = previous & 0xfffffffbu;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140fe14f0 symbol=SQ_NetUpdateField_140fe14f0 status=cleaned name=SQ_NetUpdateField_140fe14f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140fe14f0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x5b4);
    const u32 previous = field;
    const u32 value = previous & 0xfffffffbu;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140c8d4e0 symbol=SQ_NetUpdateField_140c8d4e0 status=cleaned name=SQ_NetUpdateField_140c8d4e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140c8d4e0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x11f4);
    const u32 previous = field;
    const u32 value = vm->args[1].integer == 0 ? previous & ~0x1u : previous | 0x1u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140c8d5f0 symbol=SQ_NetUpdateField_140c8d5f0 status=cleaned name=SQ_NetUpdateField_140c8d5f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140c8d5f0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x11f4);
    const u32 previous = field;
    const u32 value = vm->args[1].integer == 0 ? previous & ~0x4u : previous | 0x4u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d14be0 symbol=SQ_NetUpdateField_140d14be0 status=cleaned name=SQ_NetUpdateField_140d14be0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d14be0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x4a8);
    const u32 previous = field;
    const u32 value = previous + 1;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x141023130 symbol=SQ_NetUpdateField_141023130 status=cleaned name=SQ_NetUpdateField_141023130 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_141023130(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x123c);
    const u32 previous = field;
    const u32 value = previous + 1;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d13560 symbol=SQ_NetUpdateField_140d13560 status=cleaned name=SQ_NetUpdateField_140d13560 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d13560(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xc8);
    const u32 previous = field;
    if (!(previous & 0x4000u))
        return Finish(vm);
    const u32 value = previous & ~0x4000u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d13910 symbol=SQ_NetUpdateField_140d13910 status=cleaned name=SQ_NetUpdateField_140d13910 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d13910(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xd8);
    const u32 previous = field;
    const u32 value = vm->args[1].integer == 0 ? previous & ~0x800u : previous | 0x800u;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d13a50 symbol=SQ_NetUpdateField_140d13a50 status=cleaned name=SQ_NetUpdateField_140d13a50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d13a50(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x4c4);
    const u32 previous = field;
    const u32 value = previous & ~0x20u;
    NetworkStateChanged(entity);
    field = value;
    return Finish(vm);
}

// @decomp va=0x140d13ae0 symbol=SQ_NetUpdateField_140d13ae0 status=cleaned name=SQ_NetUpdateField_140d13ae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d13ae0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x4c4);
    const u32 previous = field;
    const u32 value = previous | 0x20u;
    NetworkStateChanged(entity);
    field = value;
    return Finish(vm);
}

// @decomp va=0x140d14b50 symbol=SQ_NetUpdateField_140d14b50 status=cleaned name=SQ_NetUpdateField_140d14b50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d14b50(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x4a8);
    const u32 previous = field;
    if (!previous)
        return Finish(vm);
    const u32 value = previous - 1;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x1410230a0 symbol=SQ_NetUpdateField_1410230a0 status=cleaned name=SQ_NetUpdateField_1410230a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_1410230a0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x123c);
    const u32 previous = field;
    if (static_cast<int>(previous) <= 0)
        return Finish(vm);
    const u32 value = previous - 1;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d15300 symbol=SQ_NetUpdateField_140d15300 status=cleaned name=SQ_NetUpdateField_140d15300 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140d15300(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x4c4);
    const u32 previous = field;
    const u32 value = 0;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e6ba80 symbol=SQ_NetUpdateField_140e6ba80 status=cleaned name=SQ_NetUpdateField_140e6ba80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140e6ba80(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0x6d20);
    const u32 previous = field;
    const u32 value = 0;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140fe1580 symbol=SQ_NetUpdateField_140fe1580 status=cleaned name=SQ_NetUpdateField_140fe1580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_NetUpdateField_140fe1580(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xb20);
    const u32 previous = field;
    const u32 value = 0;
    if (previous != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}
