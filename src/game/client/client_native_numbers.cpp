#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: native integer and float reader functions.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" void*** g_scriptService_14D415040;

// @decomp va=0x140847a70 symbol=SQ_ClientReadInt_847A70 status=cleaned name=SQ_ClientReadInt_847A70 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_847A70(VM* vm)
{
    const char* str1 = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    using Query = int (*)(void*, const char*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D415040)[73])(g_scriptService_14D415040, str1);
    return Push(vm, result);
}

// @decomp va=0x140847b20 symbol=SQ_ClientReadInt_847B20 status=cleaned name=SQ_ClientReadInt_847B20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_847B20(VM* vm)
{
    const char* str1 = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    using Query = int (*)(void*, const char*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = reinterpret_cast<Query>((*g_scriptService_14D415040)[71])(g_scriptService_14D415040, str1);
    return Push(vm, result);
}

extern "C" int NativeQuery_14082C390(const char*, int);

// @decomp va=0x140847c90 symbol=SQ_ClientReadInt_847C90 status=cleaned name=SQ_ClientReadInt_847C90 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_847C90(VM* vm)
{
    const Value& arg2 = vm->args[2];
    int value2 = arg2.type == 0x05000002 ? arg2.integer : int(arg2.number);
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = NativeQuery_14082C390(str1, value2);
    return Push(vm, result);
}

extern "C" int NativeQuery_14082CBF0(const char*, int);

// @decomp va=0x140848670 symbol=SQ_ClientReadInt_848670 status=cleaned name=SQ_ClientReadInt_848670 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_848670(VM* vm)
{
    const Value& arg2 = vm->args[2];
    int value2 = arg2.type == 0x05000002 ? arg2.integer : int(arg2.number);
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = NativeQuery_14082CBF0(str1, value2);
    return Push(vm, result);
}

// @decomp va=0x1408477a0 symbol=SQ_ClientReadFloat_8477A0 status=cleaned name=SQ_ClientReadFloat_8477A0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8477A0(VM* vm)
{
    using Query = float (*)(void*);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = reinterpret_cast<Query>((*g_scriptService_14D415040)[4])(g_scriptService_14D415040);
    return Push(vm, result);
}

extern "C" float NativeQuery_14082C4C0(const char*, float);

// @decomp va=0x140847bd0 symbol=SQ_ClientReadFloat_847BD0 status=cleaned name=SQ_ClientReadFloat_847BD0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_847BD0(VM* vm)
{
    const Value& arg2 = vm->args[2];
    float value2 = arg2.type == 0x05000004 ? arg2.number : float(arg2.integer);
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = NativeQuery_14082C4C0(str1, value2);
    return Push(vm, result);
}

extern "C" float NativeQuery_14082C040(const char*, const char*, float);

// @decomp va=0x140847e10 symbol=SQ_ClientReadFloat_847E10 status=cleaned name=SQ_ClientReadFloat_847E10 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_847E10(VM* vm)
{
    const Value& arg3 = vm->args[3];
    float value3 = arg3.type == 0x05000004 ? arg3.number : float(arg3.integer);
    const char* str2 = vm->args[2].stringObject + 0x40;
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = NativeQuery_14082C040(str1, str2, value3);
    return Push(vm, result);
}

extern "C" int NativeQuery_14082BF10(const char*, const char*, int);

// @decomp va=0x140847ed0 symbol=SQ_ClientReadInt_847ED0 status=cleaned name=SQ_ClientReadInt_847ED0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_847ED0(VM* vm)
{
    const Value& arg3 = vm->args[3];
    int value3 = arg3.type == 0x05000002 ? arg3.integer : int(arg3.number);
    const char* str2 = vm->args[2].stringObject + 0x40;
    const char* str1 = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = NativeQuery_14082BF10(str1, str2, value3);
    return Push(vm, result);
}

extern "C" float NativeQuery_1408CCF00(float, float, float, float);

// @decomp va=0x1408f6400 symbol=SQ_ClientReadFloat_8F6400 status=cleaned name=SQ_ClientReadFloat_8F6400 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8F6400(VM* vm)
{
    const Value& arg4 = vm->args[4];
    float value4 = arg4.type == 0x05000004 ? arg4.number : float(arg4.integer);
    const Value& arg3 = vm->args[3];
    float value3 = arg3.type == 0x05000004 ? arg3.number : float(arg3.integer);
    const Value& arg2 = vm->args[2];
    float value2 = arg2.type == 0x05000004 ? arg2.number : float(arg2.integer);
    const Value& arg1 = vm->args[1];
    float value1 = arg1.type == 0x05000004 ? arg1.number : float(arg1.integer);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = NativeQuery_1408CCF00(value1, value2, value3, value4);
    return Push(vm, result);
}

extern "C" float NativeQuery_1408ED100(const char*, const char*, float);

// @decomp va=0x1408f6130 symbol=SQ_ClientReadFloat_8F6130 status=cleaned name=SQ_ClientReadFloat_8F6130 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8F6130(VM* vm)
{
    Value result;
    auto* args = vm->args;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    const char* str2 = args[2].stringObject + 0x40;
    const char* str1 = args[1].stringObject + 0x40;
    result.number = NativeQuery_1408ED100(str1, str2, 0.0f);
    return Push(vm, result);
}

extern "C" int NativeQuery_1408ECF40(const char*, const char*);

// @decomp va=0x1408f61e0 symbol=SQ_ClientReadInt_8F61E0 status=cleaned name=SQ_ClientReadInt_8F61E0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_8F61E0(VM* vm)
{
    Value result;
    auto* args = vm->args;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    const char* str2 = args[2].stringObject + 0x40;
    const char* str1 = args[1].stringObject + 0x40;
    result.integer = NativeQuery_1408ECF40(str1, str2);
    return Push(vm, result);
}

extern "C" float NativeQuery_1408CC130();

// @decomp va=0x1408f6e80 symbol=SQ_ClientReadFloat_8F6E80 status=cleaned name=SQ_ClientReadFloat_8F6E80 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8F6E80(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = NativeQuery_1408CC130();
    return Push(vm, result);
}

// @decomp va=0x1408f78f0 symbol=SQ_ClientReadInt_8F78F0 status=cleaned name=SQ_ClientReadInt_8F78F0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_8F78F0(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = 1;
    return Push(vm, result);
}

extern "C" const u8* g_entityData_14171F448;

extern "C" float NativeQuery_1408AF9E0(float);

// @decomp va=0x1408f8ff0 symbol=SQ_ClientReadFloat_8F8FF0 status=cleaned name=SQ_ClientReadFloat_8F8FF0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8F8FF0(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = NativeQuery_1408AF9E0(*reinterpret_cast<const float*>(g_entityData_14171F448 + 0x28));
    return Push(vm, result);
}

// @decomp va=0x1408f9090 symbol=SQ_ClientReadFloat_8F9090 status=cleaned name=SQ_ClientReadFloat_8F9090 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8F9090(VM* vm)
{
    const Value& arg1 = vm->args[1];
    float value1 = arg1.type == 0x05000004 ? arg1.number : float(arg1.integer);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = NativeQuery_1408AF9E0(value1);
    return Push(vm, result);
}

extern "C" int g_ScriptCount_164C68CF8;

// @decomp va=0x1408fa730 symbol=SQ_ClientReadInt_8FA730 status=cleaned name=SQ_ClientReadInt_8FA730 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_8FA730(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = g_ScriptCount_164C68CF8;
    return Push(vm, result);
}

extern "C" const SQTypeTag g_entityTag_141F30CF0;

extern "C" int NativeQuery_14089D5D0(void*, int, bool);

// @decomp va=0x1408fac10 symbol=SQ_ClientReadInt_8FAC10 status=cleaned name=SQ_ClientReadInt_8FAC10 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadInt_8FAC10(VM* vm)
{
    int flag = vm->args[3].integer;
    const Value& arg2 = vm->args[2];
    int value2 = arg2.type == 0x05000002 ? arg2.integer : int(arg2.number);
    Value result = vm->args[1];
    void* object = CastType(result.tagLane, &result, &g_entityTag_141F30CF0);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = NativeQuery_14089D5D0(object, value2, flag != 0);
    return Push(vm, result);
}

extern "C" float NativeQuery_140874450(void*, float, float, float);

// @decomp va=0x1408fe240 symbol=SQ_ClientReadFloat_8FE240 status=cleaned name=SQ_ClientReadFloat_8FE240 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientReadFloat_8FE240(VM* vm)
{
    const Value& arg4 = vm->args[4];
    float value4 = arg4.type == 0x05000004 ? arg4.number : float(arg4.integer);
    const Value& arg3 = vm->args[3];
    float value3 = arg3.type == 0x05000004 ? arg3.number : float(arg3.integer);
    const Value& arg2 = vm->args[2];
    float value2 = arg2.type == 0x05000004 ? arg2.number : float(arg2.integer);
    Value result = vm->args[1];
    void* object = CastType(result.tagLane, &result, &g_entityTag_141F30CF0);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = NativeQuery_140874450(object, value2, value3, value4);
    return Push(vm, result);
}
