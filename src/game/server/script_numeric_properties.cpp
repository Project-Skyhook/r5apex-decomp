// @decomp-flags /fp:precise
// Squirrel bindings writing networked integer and numeric entity properties.
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptNumericProperties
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

template<size_t Offset>
static FORCEINLINE int SetInteger(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    Value* arg = vm->args + 1;
    int value = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    int& field = *reinterpret_cast<int*>(entity + Offset);
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

template<size_t Offset>
static FORCEINLINE int SetFloat(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    Value* arg = vm->args + 1;
    float value = arg->type == 0x5000004 ? arg->number : static_cast<float>(arg->integer);
    float& field = *reinterpret_cast<float*>(entity + Offset);
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}
}

using namespace ScriptNumericProperties;

// @decomp va=0x140c8b0f0 symbol=SQ_SetNetworkInteger_140C8B0F0 status=cleaned name=SQ_SetNetworkInteger_140C8B0F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140C8B0F0(VM* vm)
{
    return SetInteger<0xc1c>(vm);
}

// @decomp va=0x140c8b230 symbol=SQ_SetNetworkInteger_140C8B230 status=cleaned name=SQ_SetNetworkInteger_140C8B230 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140C8B230(VM* vm)
{
    return SetInteger<0xbf8>(vm);
}

// @decomp va=0x140c8b6f0 symbol=SQ_SetNetworkInteger_140C8B6F0 status=cleaned name=SQ_SetNetworkInteger_140C8B6F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140C8B6F0(VM* vm)
{
    return SetInteger<0xb14>(vm);
}

// @decomp va=0x140d13b70 symbol=SQ_SetNetworkFloat_140D13B70 status=cleaned name=SQ_SetNetworkFloat_140D13B70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140D13B70(VM* vm)
{
    return SetFloat<0x5b0>(vm);
}

// @decomp va=0x140d13c20 symbol=SQ_SetNetworkInteger_140D13C20 status=cleaned name=SQ_SetNetworkInteger_140D13C20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D13C20(VM* vm)
{
    return SetInteger<0x5ac>(vm);
}

// @decomp va=0x140d154c0 symbol=SQ_SetNetworkInteger_140D154C0 status=cleaned name=SQ_SetNetworkInteger_140D154C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D154C0(VM* vm)
{
    return SetInteger<0x21c>(vm);
}

// @decomp va=0x140d17a30 symbol=SQ_SetNetworkFloat_140D17A30 status=cleaned name=SQ_SetNetworkFloat_140D17A30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140D17A30(VM* vm)
{
    return SetFloat<0x634>(vm);
}

// @decomp va=0x140d1a9e0 symbol=SQ_SetNetworkInteger_140D1A9E0 status=cleaned name=SQ_SetNetworkInteger_140D1A9E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D1A9E0(VM* vm)
{
    return SetInteger<0x5a0>(vm);
}

// @decomp va=0x140d1ab30 symbol=SQ_SetNetworkInteger_140D1AB30 status=cleaned name=SQ_SetNetworkInteger_140D1AB30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D1AB30(VM* vm)
{
    return SetInteger<0x59c>(vm);
}

// @decomp va=0x140d1ac80 symbol=SQ_SetNetworkInteger_140D1AC80 status=cleaned name=SQ_SetNetworkInteger_140D1AC80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D1AC80(VM* vm)
{
    return SetInteger<0x598>(vm);
}

// @decomp va=0x140d1dbd0 symbol=SQ_SetNetworkFloat_140D1DBD0 status=cleaned name=SQ_SetNetworkFloat_140D1DBD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140D1DBD0(VM* vm)
{
    return SetFloat<0x15e8>(vm);
}

// @decomp va=0x140d216b0 symbol=SQ_SetNetworkFloat_140D216B0 status=cleaned name=SQ_SetNetworkFloat_140D216B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140D216B0(VM* vm)
{
    return SetFloat<0xb44>(vm);
}

// @decomp va=0x140d22650 symbol=SQ_SetNetworkInteger_140D22650 status=cleaned name=SQ_SetNetworkInteger_140D22650 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D22650(VM* vm)
{
    return SetInteger<0xb2c>(vm);
}

// @decomp va=0x140d24050 symbol=SQ_SetNetworkInteger_140D24050 status=cleaned name=SQ_SetNetworkInteger_140D24050 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140D24050(VM* vm)
{
    return SetInteger<0xb34>(vm);
}

// @decomp va=0x140e656f0 symbol=SQ_SetNetworkInteger_140E656F0 status=cleaned name=SQ_SetNetworkInteger_140E656F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E656F0(VM* vm)
{
    return SetInteger<0x1214>(vm);
}

// @decomp va=0x140e66000 symbol=SQ_SetNetworkFloat_140E66000 status=cleaned name=SQ_SetNetworkFloat_140E66000 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140E66000(VM* vm)
{
    return SetFloat<0xd24>(vm);
}

// @decomp va=0x140e66170 symbol=SQ_SetNetworkInteger_140E66170 status=cleaned name=SQ_SetNetworkInteger_140E66170 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E66170(VM* vm)
{
    return SetInteger<0xd38>(vm);
}

// @decomp va=0x140e67d40 symbol=SQ_SetNetworkFloat_140E67D40 status=cleaned name=SQ_SetNetworkFloat_140E67D40 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140E67D40(VM* vm)
{
    return SetFloat<0xb18>(vm);
}

// @decomp va=0x140e67df0 symbol=SQ_SetNetworkFloat_140E67DF0 status=cleaned name=SQ_SetNetworkFloat_140E67DF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140E67DF0(VM* vm)
{
    return SetFloat<0xb14>(vm);
}

// @decomp va=0x140e67ea0 symbol=SQ_SetNetworkInteger_140E67EA0 status=cleaned name=SQ_SetNetworkInteger_140E67EA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E67EA0(VM* vm)
{
    return SetInteger<0xb10>(vm);
}

// @decomp va=0x140e68a20 symbol=SQ_SetNetworkInteger_140E68A20 status=cleaned name=SQ_SetNetworkInteger_140E68A20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E68A20(VM* vm)
{
    return SetInteger<0xb20>(vm);
}

// @decomp va=0x140e68c10 symbol=SQ_SetNetworkInteger_140E68C10 status=cleaned name=SQ_SetNetworkInteger_140E68C10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E68C10(VM* vm)
{
    return SetInteger<0xb60>(vm);
}

// @decomp va=0x140e69400 symbol=SQ_SetNetworkInteger_140E69400 status=cleaned name=SQ_SetNetworkInteger_140E69400 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E69400(VM* vm)
{
    return SetInteger<0x11f8>(vm);
}

// @decomp va=0x140e69600 symbol=SQ_SetNetworkInteger_140E69600 status=cleaned name=SQ_SetNetworkInteger_140E69600 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E69600(VM* vm)
{
    return SetInteger<0x1200>(vm);
}

// @decomp va=0x140e696a0 symbol=SQ_SetNetworkInteger_140E696A0 status=cleaned name=SQ_SetNetworkInteger_140E696A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E696A0(VM* vm)
{
    return SetInteger<0x11f0>(vm);
}

// @decomp va=0x140e69a50 symbol=SQ_SetNetworkInteger_140E69A50 status=cleaned name=SQ_SetNetworkInteger_140E69A50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E69A50(VM* vm)
{
    return SetInteger<0x11f4>(vm);
}

// @decomp va=0x140e6a630 symbol=SQ_SetNetworkInteger_140E6A630 status=cleaned name=SQ_SetNetworkInteger_140E6A630 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E6A630(VM* vm)
{
    return SetInteger<0x7a8c>(vm);
}

// @decomp va=0x140e6a6d0 symbol=SQ_SetNetworkInteger_140E6A6D0 status=cleaned name=SQ_SetNetworkInteger_140E6A6D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E6A6D0(VM* vm)
{
    return SetInteger<0x7a88>(vm);
}

// @decomp va=0x140e6c680 symbol=SQ_SetNetworkFloat_140E6C680 status=cleaned name=SQ_SetNetworkFloat_140E6C680 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140E6C680(VM* vm)
{
    return SetFloat<0x6674>(vm);
}

// @decomp va=0x140e6c7e0 symbol=SQ_SetNetworkFloat_140E6C7E0 status=cleaned name=SQ_SetNetworkFloat_140E6C7E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140E6C7E0(VM* vm)
{
    return SetFloat<0x6678>(vm);
}

// @decomp va=0x140e6d240 symbol=SQ_SetNetworkInteger_140E6D240 status=cleaned name=SQ_SetNetworkInteger_140E6D240 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E6D240(VM* vm)
{
    return SetInteger<0x74a0>(vm);
}

// @decomp va=0x140e71540 symbol=SQ_SetNetworkFloat_140E71540 status=cleaned name=SQ_SetNetworkFloat_140E71540 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140E71540(VM* vm)
{
    return SetFloat<0x6130>(vm);
}

// @decomp va=0x140e7a0b0 symbol=SQ_SetNetworkInteger_140E7A0B0 status=cleaned name=SQ_SetNetworkInteger_140E7A0B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkInteger_140E7A0B0(VM* vm)
{
    return SetInteger<0x6348>(vm);
}
