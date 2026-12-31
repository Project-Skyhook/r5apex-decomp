// Squirrel bindings returning linked server entity handles.
#include "tier0/platform.h"
#include "vscript/native_calls.h"

#include "vscript/script_numeric.h"
#include "game/server/entity_handle_lookup.h"

struct SQVMGS;
extern "C" void SQVM_PushEntObjNullGS(SQVMGS*, void*);

namespace ServerHandleBindings
{
using ScriptNumeric::VM;
using ScriptNumeric::SharedState;
using ServerHandles::g_EntInfoList_14241F1A8;

template<size_t Offset>
static FORCEINLINE int GetLinkedEntity(VM* vm)
{
    void* owner;
    if (!ScriptNative::GetReceiver(vm, &owner))
        return -1;

    const u32 handle = *reinterpret_cast<const u32*>(static_cast<u8*>(owner) + Offset);
    void* entity;
    if (handle != 0xffffffffu && g_EntInfoList_14241F1A8[static_cast<u16>(handle)].serial == (handle >> 16))
        entity = g_EntInfoList_14241F1A8[static_cast<u16>(handle)].entity;
    else
        entity = nullptr;
    SQVM_PushEntObjNullGS(reinterpret_cast<SQVMGS*>(vm), entity);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    ScriptNative::PopPendingError(shared->errorHandler, vm);
    return -1;
}
}

// @decomp va=0x140d13660 symbol=SQ_GetLinkedEntity_140d13660 status=cleaned name=SQ_GetLinkedEntity_140d13660 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d13660(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0xbc>(vm);
}

// @decomp va=0x140d173f0 symbol=SQ_GetLinkedEntity_140d173f0 status=cleaned name=SQ_GetLinkedEntity_140d173f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d173f0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x3c4>(vm);
}

// @decomp va=0x140d180f0 symbol=SQ_GetLinkedEntity_140d180f0 status=cleaned name=SQ_GetLinkedEntity_140d180f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d180f0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x620>(vm);
}

// @decomp va=0x140d19880 symbol=SQ_GetLinkedEntity_140d19880 status=cleaned name=SQ_GetLinkedEntity_140d19880 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d19880(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x3a0>(vm);
}

// @decomp va=0x140d1a4d0 symbol=SQ_GetLinkedEntity_140d1a4d0 status=cleaned name=SQ_GetLinkedEntity_140d1a4d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d1a4d0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x318>(vm);
}

// @decomp va=0x140d1a560 symbol=SQ_GetLinkedEntity_140d1a560 status=cleaned name=SQ_GetLinkedEntity_140d1a560 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d1a560(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x314>(vm);
}

// @decomp va=0x140d1a8a0 symbol=SQ_GetLinkedEntity_140d1a8a0 status=cleaned name=SQ_GetLinkedEntity_140d1a8a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d1a8a0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x310>(vm);
}

// @decomp va=0x140d1f880 symbol=SQ_GetLinkedEntity_140d1f880 status=cleaned name=SQ_GetLinkedEntity_140d1f880 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140d1f880(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x1770>(vm);
}

// @decomp va=0x140e65a60 symbol=SQ_GetLinkedEntity_140e65a60 status=cleaned name=SQ_GetLinkedEntity_140e65a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e65a60(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x11f0>(vm);
}

// @decomp va=0x140e67600 symbol=SQ_GetLinkedEntity_140e67600 status=cleaned name=SQ_GetLinkedEntity_140e67600 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e67600(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0xb38>(vm);
}

// @decomp va=0x140e6a270 symbol=SQ_GetLinkedEntity_140e6a270 status=cleaned name=SQ_GetLinkedEntity_140e6a270 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e6a270(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6864>(vm);
}

// @decomp va=0x140e6d4a0 symbol=SQ_GetLinkedEntity_140e6d4a0 status=cleaned name=SQ_GetLinkedEntity_140e6d4a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e6d4a0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6340>(vm);
}

// @decomp va=0x140e6ef00 symbol=SQ_GetLinkedEntity_140e6ef00 status=cleaned name=SQ_GetLinkedEntity_140e6ef00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e6ef00(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x5cac>(vm);
}

// @decomp va=0x140e706d0 symbol=SQ_GetLinkedEntity_140e706d0 status=cleaned name=SQ_GetLinkedEntity_140e706d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e706d0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6124>(vm);
}

// @decomp va=0x140e70e30 symbol=SQ_GetLinkedEntity_140e70e30 status=cleaned name=SQ_GetLinkedEntity_140e70e30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e70e30(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x67d8>(vm);
}

// @decomp va=0x140e70ec0 symbol=SQ_GetLinkedEntity_140e70ec0 status=cleaned name=SQ_GetLinkedEntity_140e70ec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e70ec0(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x67d4>(vm);
}

// @decomp va=0x140e73570 symbol=SQ_GetLinkedEntity_140e73570 status=cleaned name=SQ_GetLinkedEntity_140e73570 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e73570(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6288>(vm);
}

// @decomp va=0x140e79c90 symbol=SQ_GetLinkedEntity_140e79c90 status=cleaned name=SQ_GetLinkedEntity_140e79c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e79c90(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6364>(vm);
}

// @decomp va=0x140e7a280 symbol=SQ_GetLinkedEntity_140e7a280 status=cleaned name=SQ_GetLinkedEntity_140e7a280 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e7a280(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6344>(vm);
}

// @decomp va=0x140e7c570 symbol=SQ_GetLinkedEntity_140e7c570 status=cleaned name=SQ_GetLinkedEntity_140e7c570 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e7c570(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6584>(vm);
}

// @decomp va=0x140e7c680 symbol=SQ_GetLinkedEntity_140e7c680 status=cleaned name=SQ_GetLinkedEntity_140e7c680 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e7c680(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x633c>(vm);
}

// @decomp va=0x140e7c710 symbol=SQ_GetLinkedEntity_140e7c710 status=cleaned name=SQ_GetLinkedEntity_140e7c710 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e7c710(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6338>(vm);
}

// @decomp va=0x140e7c880 symbol=SQ_GetLinkedEntity_140e7c880 status=cleaned name=SQ_GetLinkedEntity_140e7c880 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetLinkedEntity_140e7c880(ServerHandleBindings::VM* vm)
{
    return ServerHandleBindings::GetLinkedEntity<0x6390>(vm);
}
