// Server script bindings querying service byte/numeric values and stopping status effects.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" void*** g_scriptService_14D4EC388;

// @decomp va=0x140bc8220 symbol=SQ_ServerQueryByte_BC8220 status=cleaned name=SQ_ServerQueryByte_BC8220 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerQueryByte_BC8220(VM* vm)
{
    const char* name = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    using Query = u8 (*)(void*, const char*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[106])(g_scriptService_14D4EC388, name);
    return Push(vm, result);
}

// @decomp va=0x140bc88a0 symbol=SQ_ServerQueryByte_BC88A0 status=cleaned name=SQ_ServerQueryByte_BC88A0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerQueryByte_BC88A0(VM* vm)
{
    const char* name = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    using Query = u8 (*)(void*, const char*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[96])(g_scriptService_14D4EC388, name);
    return Push(vm, result);
}

// @decomp va=0x140bc82d0 symbol=SQ_ServerQueryByte_BC82D0 status=cleaned name=SQ_ServerQueryByte_BC82D0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerQueryByte_BC82D0(VM* vm)
{
    using Query = u8 (*)(void*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[105])(g_scriptService_14D4EC388);
    return Push(vm, result);
}

// @decomp va=0x140bc8950 symbol=SQ_ServerQueryByte_BC8950 status=cleaned name=SQ_ServerQueryByte_BC8950 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerQueryByte_BC8950(VM* vm)
{
    using Query = u8 (*)(void*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[95])(g_scriptService_14D4EC388);
    return Push(vm, result);
}

// @decomp va=0x140bc8480 symbol=SQ_ServerQueryByte_BC8480 status=cleaned name=SQ_ServerQueryByte_BC8480 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerQueryByte_BC8480(VM* vm)
{
    const Value& arg = vm->args[2];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    const char* name = vm->args[1].stringObject + 0x40;
    using Query = u8 (*)(void*, const char*, int);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[102])(g_scriptService_14D4EC388, name, index);
    return Push(vm, result);
}

// @decomp va=0x140bc8540 symbol=SQ_ServerQueryByte_BC8540 status=cleaned name=SQ_ServerQueryByte_BC8540 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerQueryByte_BC8540(VM* vm)
{
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    using Query = u8 (*)(void*, int);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[101])(g_scriptService_14D4EC388, index);
    return Push(vm, result);
}

extern "C" void*** g_TableService_14D4EC398;

// @decomp va=0x140c84ae0 symbol=SQ_ServerTableIndex_C84AE0 status=cleaned name=SQ_ServerTableIndex_C84AE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerTableIndex_C84AE0(VM* vm)
{
    auto name = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    int value;
    if (name && *name)
    {
        using Lookup = int (*)(void*, const char*);
        value = reinterpret_cast<Lookup>((*g_TableService_14D4EC398)[9])(g_TableService_14D4EC398, name);
    }
    else
    {
        SQ_ReportError_1408DDB70("Empty table name.\n");
        value = -1;
    }
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x140c86150 symbol=SQ_ServerTableIndex_C86150 status=cleaned name=SQ_ServerTableIndex_C86150 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerTableIndex_C86150(VM* vm)
{
    auto name = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    int value;
    if (name && *name)
    {
        using Lookup = int (*)(void*, bool, const char*, int, const void*);
        value = reinterpret_cast<Lookup>((*g_TableService_14D4EC398)[8])(g_TableService_14D4EC398, true, name, -1, nullptr);
    }
    else
    {
        SQ_ReportError_1408DDB70("Empty table name.\n");
        value = -1;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x140bca180 symbol=SQ_ServerConditionalFloat_BCA180 status=cleaned name=SQ_ServerConditionalFloat subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerConditionalFloat_BCA180(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto entity = static_cast<const u8*>(receiver);
    float value = entity[0x2388] ? *reinterpret_cast<const float*>(entity + 0x1618) : 0.0f;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return Push(vm, result);
}

// @decomp va=0x140c87b40 symbol=SQ_ServerLastFloat_C87B40 status=cleaned name=SQ_ServerLastFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerLastFloat_C87B40(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto entity = static_cast<const u8*>(receiver);
    u32 count = *reinterpret_cast<const u32*>(entity + 0xb20);
    float value = !count ? 0.0f : reinterpret_cast<const float*>(entity + 0x1030)[count - 1];
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return Push(vm, result);
}

extern "C" const SQTypeTag g_entityTag_1423A29D0;
extern "C" void SQ_FieldError_8DDB70(const char*, ...);
extern "C" int StatusStop_140C34120(void*, int);

// @decomp va=0x140c87530 symbol=SQ_ServerStatusEffect_StopAllOfType_C87530 status=cleaned name=SQ_ServerStatusEffect_StopAllOfType subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerStatusEffect_StopAllOfType_C87530(VM* vm)
{
    const Value& arg = vm->args[2];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value target = vm->args[1];
    void* entity = CastType(vm, &target, &g_entityTag_1423A29D0);
    int value;
    if (!entity)
    {
        SQ_FieldError_8DDB70("%s passed null ent", "StatusEffect_StopAllOfType");
        value = 0;
    }
    else
        value = StatusStop_140C34120(entity, index);
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}
