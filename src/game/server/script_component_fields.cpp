// Squirrel bindings writing component fields and constant script properties.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

namespace
{
struct Notifier
{
    void (**methods)(Notifier*, void*);
};

// Keep the receiver in a register across the notification, which precedes the write.
static FORCEINLINE u8* BaseAddress(u8* entity)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &address);
    return reinterpret_cast<u8*>(address);
}

template<class T, size_t Component, size_t Offset, size_t Slot = 0>
static FORCEINLINE void SetField(u8* entity, T value)
{
    if (*reinterpret_cast<T*>(BaseAddress(entity) + Offset) != value)
    {
        auto* component = reinterpret_cast<Notifier*>(entity + Component);
        component->methods[Slot](component, BaseAddress(entity) + Offset);
        *reinterpret_cast<T*>(BaseAddress(entity) + Offset) = value;
    }
}

static FORCEINLINE void ClearMode(void* receiver, int mode)
{
    auto* entity = static_cast<u8*>(receiver);
    if (*reinterpret_cast<int*>(entity + 0x5aac) == mode)
    {
        auto* component = reinterpret_cast<Notifier*>(entity + 0x5a90);
        component->methods[0](component, BaseAddress(entity) + 0x5aac);
        *reinterpret_cast<int*>(BaseAddress(entity) + 0x5aac) = 0;
    }
}
}

// @decomp va=0x140d15060 symbol=Script_SetConstant_140D15060 status=cleaned name=Script_SetConstant_140D15060 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetConstant_140D15060(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    SetField<u8, 0x328, 0x356, 0x110 / 8>(static_cast<u8*>(receiver), 1);
    return Finish(vm, 0);
}

// @decomp va=0x140e6dbe0 symbol=Script_SetConstant_140E6DBE0 status=cleaned name=Script_SetConstant_140E6DBE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetConstant_140E6DBE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    SetField<int, 0x5a90, 0x5aac>(static_cast<u8*>(receiver), 1);
    return Finish(vm, 0);
}

// @decomp va=0x140e6dcf0 symbol=Script_SetConstant_140E6DCF0 status=cleaned name=Script_SetConstant_140E6DCF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetConstant_140E6DCF0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    SetField<int, 0x5a90, 0x5aac>(static_cast<u8*>(receiver), 3);
    return Finish(vm, 0);
}

// @decomp va=0x140e6de00 symbol=Script_SetConstant_140E6DE00 status=cleaned name=Script_SetConstant_140E6DE00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetConstant_140E6DE00(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    SetField<int, 0x5a90, 0x5aac>(static_cast<u8*>(receiver), 2);
    return Finish(vm, 0);
}

// @decomp va=0x140e77f60 symbol=Script_SetConstant_140E77F60 status=cleaned name=Script_SetConstant_140E77F60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetConstant_140E77F60(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    SetField<u8, 0x6888, 0x68c5>(static_cast<u8*>(receiver), 1);
    return Finish(vm, 0);
}

// @decomp va=0x140e77fe0 symbol=Script_SetConstant_140E77FE0 status=cleaned name=Script_SetConstant_140E77FE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetConstant_140E77FE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    SetField<u8, 0x6888, 0x68c4>(static_cast<u8*>(receiver), 1);
    return Finish(vm, 0);
}

// @decomp va=0x140d22c00 symbol=Script_SetBool_140D22C00 status=cleaned name=Script_SetBool_140D22C00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140D22C00(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0xe38, 0xeb0>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6f270 symbol=Script_SetBool_140E6F270 status=cleaned name=Script_SetBool_140E6F270 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140E6F270(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0x5a90, 0x5cc5>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6f360 symbol=Script_SetBool_140E6F360 status=cleaned name=Script_SetBool_140E6F360 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140E6F360(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0x5a90, 0x5cc4>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6f3f0 symbol=Script_SetBool_140E6F3F0 status=cleaned name=Script_SetBool_140E6F3F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140E6F3F0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0x5a90, 0x5cb8>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e72810 symbol=Script_SetBool_140E72810 status=cleaned name=Script_SetBool_140E72810 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140E72810(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0x6ec0, 0x6ecd>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e7af70 symbol=Script_SetBool_140E7AF70 status=cleaned name=Script_SetBool_140E7AF70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140E7AF70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0x6590, 0x65a9>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e7c080 symbol=Script_SetBool_140E7C080 status=cleaned name=Script_SetBool_140E7C080 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetBool_140E7C080(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8 value = vm->args[1].integer != 0;
    SetField<u8, 0x6590, 0x65a4>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6edb0 symbol=Script_SetInt_140E6EDB0 status=cleaned name=Script_SetInt_140E6EDB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetInt_140E6EDB0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    SetField<int, 0x5a90, 0x5cc8>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6f170 symbol=Script_SetInt_140E6F170 status=cleaned name=Script_SetInt_140E6F170 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetInt_140E6F170(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    SetField<int, 0x5a90, 0x5ca8>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6f680 symbol=Script_SetInt_140E6F680 status=cleaned name=Script_SetInt_140E6F680 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetInt_140E6F680(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    SetField<int, 0x5a90, 0x5cb4>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x141021930 symbol=Script_SetInt_141021930 status=cleaned name=Script_SetInt_141021930 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Script_SetInt_141021930(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    SetField<int, 0x1258, 0x1330>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x1410222d0 symbol=Script_SetInt_1410222D0 status=cleaned name=Script_SetInt_1410222D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Script_SetInt_1410222D0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    SetField<int, 0x1258, 0x1304>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}

// @decomp va=0x141022420 symbol=Script_SetInt_141022420 status=cleaned name=Script_SetInt_141022420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Script_SetInt_141022420(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    SetField<int, 0x1258, 0x1300>(static_cast<u8*>(receiver), value);
    return Finish(vm, 0);
}


// @decomp va=0x140e6db50 symbol=Script_ClearMode_140E6DB50 status=cleaned name=Script_ClearMode_140E6DB50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ClearMode_140E6DB50(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ClearMode(receiver, 1);
    return Finish(vm, 0);
}

// @decomp va=0x140e6dc60 symbol=Script_ClearMode_140E6DC60 status=cleaned name=Script_ClearMode_140E6DC60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ClearMode_140E6DC60(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ClearMode(receiver, 3);
    return Finish(vm, 0);
}

// @decomp va=0x140e6dd70 symbol=Script_ClearMode_140E6DD70 status=cleaned name=Script_ClearMode_140E6DD70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ClearMode_140E6DD70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ClearMode(receiver, 2);
    return Finish(vm, 0);
}
