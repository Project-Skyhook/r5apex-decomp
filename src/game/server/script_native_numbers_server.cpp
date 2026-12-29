// Squirrel native helpers reading float and integer arguments on the server.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" void*** g_scriptService_14D4EC388;

// @decomp va=0x140bc7400 symbol=SQ_ServerReadFloat_BC7400 status=cleaned name=SQ_ServerReadFloat_BC7400 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadFloat_BC7400(VM* vm)
{
    using Query = float (*)(void*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[155])(g_scriptService_14D4EC388);
    return Push(vm, result);
}

// @decomp va=0x140bc77a0 symbol=SQ_ServerReadInt_BC77A0 status=cleaned name=SQ_ServerReadInt_BC77A0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadInt_BC77A0(VM* vm)
{
    const char* str1 = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    using Query = int (*)(void*, const char*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[85])(g_scriptService_14D4EC388, str1);
    return Push(vm, result);
}

// @decomp va=0x140bc7850 symbol=SQ_ServerReadInt_BC7850 status=cleaned name=SQ_ServerReadInt_BC7850 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadInt_BC7850(VM* vm)
{
    const char* str1 = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    using Query = int (*)(void*, const char*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D4EC388)[83])(g_scriptService_14D4EC388, str1);
    return Push(vm, result);
}

extern "C" float NativeQuery_140BB5F90(const char*, float);

// @decomp va=0x140bc7900 symbol=SQ_ServerReadFloat_BC7900 status=cleaned name=SQ_ServerReadFloat_BC7900 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadFloat_BC7900(VM* vm)
{
    const Value& arg2 = vm->args[2];
    float value2 = arg2.type == 0x05000004 ? arg2.number : float(arg2.integer);
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = NativeQuery_140BB5F90(str1, value2);
    return Push(vm, result);
}

extern "C" int NativeQuery_140BB5EE0(const char*, int);

// @decomp va=0x140bc79c0 symbol=SQ_ServerReadInt_BC79C0 status=cleaned name=SQ_ServerReadInt_BC79C0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadInt_BC79C0(VM* vm)
{
    const Value& arg2 = vm->args[2];
    int value2 = arg2.type == 0x05000002 ? arg2.integer : int(arg2.number);
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = NativeQuery_140BB5EE0(str1, value2);
    return Push(vm, result);
}

extern "C" float NativeQuery_140BB5D70(const char*, const char*, float);

// @decomp va=0x140bc7b60 symbol=SQ_ServerReadFloat_BC7B60 status=cleaned name=SQ_ServerReadFloat_BC7B60 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadFloat_BC7B60(VM* vm)
{
    const Value& arg3 = vm->args[3];
    float value3 = arg3.type == 0x05000004 ? arg3.number : float(arg3.integer);
    const char* str2 = vm->args[2].stringObject + 0x40;
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = NativeQuery_140BB5D70(str1, str2, value3);
    return Push(vm, result);
}

extern "C" int NativeQuery_140BB5CE0(const char*, const char*, int);

// @decomp va=0x140bc7c20 symbol=SQ_ServerReadInt_BC7C20 status=cleaned name=SQ_ServerReadInt_BC7C20 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ServerReadInt_BC7C20(VM* vm)
{
    const Value& arg3 = vm->args[3];
    int value3 = arg3.type == 0x05000002 ? arg3.integer : int(arg3.number);
    const char* str2 = vm->args[2].stringObject + 0x40;
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = NativeQuery_140BB5CE0(str1, str2, value3);
    return Push(vm, result);
}

extern "C" const u8* g_SPSetting_142320238;

extern "C" const u8* g_entityData_14D4EC368;

extern "C" const u8* GetMode_140C44B60();

extern "C" int g_Persistence_163514D40;

// @decomp va=0x140c82940 symbol=SQ_ServerReadPersistence_C82940 status=cleaned name=SQ_ServerReadPersistence_C82940 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerReadPersistence_C82940(VM* vm)
{
    int value;
    if (*reinterpret_cast<const int*>(g_SPSetting_142320238 + 0x6c)
        && *reinterpret_cast<const int*>(g_entityData_14D4EC368 + 0x3c) == 3
        && *reinterpret_cast<const int*>(GetMode_140C44B60() + 0x34) > 0)
    {
        SQ_ReportError_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        value = 0;
    }
    else
        value = g_Persistence_163514D40;
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

extern "C" void*** g_StringPool_14D4EC360;

// @decomp va=0x140c86230 symbol=SQ_ServerStringIndex_C86230 status=cleaned name=SQ_ServerStringIndex_C86230 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerStringIndex_C86230(VM* vm)
{
    auto name = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    using Lookup = int (*)(void*, const char*);
    int value = name && *name ? reinterpret_cast<Lookup>((*g_StringPool_14D4EC360)[2])(g_StringPool_14D4EC360, name) : -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

extern "C" const SQTypeTag g_entityTag_1423A29D0;

extern "C" int StatusEffect_AddEndless_140C33A10(void*, int, float);

// @decomp va=0x140c876d0 symbol=SQ_ServerStatusEffect_AddEndless_C876D0 status=cleaned name=SQ_ServerStatusEffect_AddEndless_C876D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerStatusEffect_AddEndless_C876D0(VM* vm)
{
    const float value = vm->args[3].type == 0x05000004 ? vm->args[3].number : float(vm->args[3].integer);
    const Value& key = vm->args[2];
    const int index = key.type == 0x05000002 ? key.integer : static_cast<int>(key.number);
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg.tag = 0x05000002;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.integer = StatusEffect_AddEndless_140C33A10(entity, index, value);
    return Push(vm, arg);
}

extern "C" float NativeQuery_140C01960(void*, float, float, float);

// @decomp va=0x140c8cb80 symbol=SQ_ServerReadFloat_C8CB80 status=cleaned name=SQ_ServerReadFloat_C8CB80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerReadFloat_C8CB80(VM* vm)
{
    const Value& arg4 = vm->args[4];
    float value4 = arg4.type == 0x05000004 ? arg4.number : float(arg4.integer);
    const Value& arg3 = vm->args[3];
    float value3 = arg3.type == 0x05000004 ? arg3.number : float(arg3.integer);
    const Value& arg2 = vm->args[2];
    float value2 = arg2.type == 0x05000004 ? arg2.number : float(arg2.integer);
    Value result = vm->args[1];
    void* object = CastType(result.tagLane, &result, &g_entityTag_1423A29D0);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = NativeQuery_140C01960(object, value2, value3, value4);
    return Push(vm, result);
}

extern "C" bool StatusEffect_SetNewDuration_140C33C90(void*, int, float);

// @decomp va=0x140c871a0 symbol=SQ_ServerStatusEffect_SetNewDuration_C871A0 status=cleaned name=SQ_ServerStatusEffect_SetNewDuration_C871A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ServerStatusEffect_SetNewDuration_C871A0(VM* vm)
{
    const float value = vm->args[3].type == 0x05000004 ? vm->args[3].number : float(vm->args[3].integer);
    const Value& key = vm->args[2];
    const int index = key.type == 0x05000002 ? key.integer : static_cast<int>(key.number);
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityTag_1423A29D0);
    SQ_PushBool_141061CD0(vm, StatusEffect_SetNewDuration_140C33C90(entity, index, value));
    return Finish(vm, 1);
}
