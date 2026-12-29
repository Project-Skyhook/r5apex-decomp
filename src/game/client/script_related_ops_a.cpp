#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: entity lookup, predicates, vector tests, and string queries.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern "C" void SQ_PushString(VM*, const char*, int);
extern "C" void SQ_PushClientEntity_1405A90B0(VM*, void*);

namespace
{
static FORCEINLINE int Finish(VM* vm, int count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE int PushStringResult(VM* vm, const char* text)
{
    int result = -1;
    SQ_PushString(vm, text, result);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        result = 1;
    else
        SQ_HandleError_141055B50(shared->errorHandler, vm);
    return result;
}

static FORCEINLINE float ReadFloat(const Value& arg)
{
    return arg.type == 0x05000004 ? arg.number : static_cast<float>(arg.integer);
}

static FORCEINLINE int ReadInt(const Value& arg)
{
    return arg.type == 0x05000002 ? arg.integer : static_cast<int>(arg.number);
}
}

extern "C" void* Client_EntityByFlagAndFloats_14086DD60(void*, bool, float, float);

// @decomp va=0x14069e4c0 symbol=SQ_ClientEntityByFlagAndFloats_14069E4C0 status=cleaned name=SQ_ClientEntityByFlagAndFloats subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientEntityByFlagAndFloats_14069E4C0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value* args = vm->args;
    float second = ReadFloat(args[3]);
    float first = ReadFloat(args[2]);
    void* result = Client_EntityByFlagAndFloats_14086DD60(entity, args[1].integer != 0, first, second);
    SQ_PushClientEntity_1405A90B0(vm, result);
    return Finish(vm, 1);
}

extern "C" bool Client_TestEntity_1405AA300(void*);

// @decomp va=0x14069e560 symbol=SQ_ClientTestEntity_14069E560 status=cleaned name=SQ_ClientTestEntity_14069E560 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientTestEntity_14069E560(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    SQ_PushBool_141061CD0(vm, Client_TestEntity_1405AA300(entity));
    return Finish(vm, 1);
}

extern "C" void* Client_GetEntity_1405AA280(void*);

// @decomp va=0x14069ea30 symbol=SQ_ClientGetEntity_14069EA30 status=cleaned name=SQ_ClientGetEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientGetEntity_14069EA30(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    SQ_PushClientEntity_1405A90B0(vm, Client_GetEntity_1405AA280(entity));
    return Finish(vm, 1);
}

extern "C" bool Client_TestVector_14086D160(void*, const float*);

// @decomp va=0x14069ec60 symbol=SQ_ClientTestVector_14069EC60 status=cleaned name=SQ_ClientTestVector_14069EC60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientTestVector_14069EC60(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const auto* vector = reinterpret_cast<const float*>(reinterpret_cast<const u8*>(vm->args) + 0x14);
    SQ_PushBool_141061CD0(vm, Client_TestVector_14086D160(entity, vector));
    return Finish(vm, 1);
}

extern "C" bool Client_TestVector_140864790(void*, const float*);

// @decomp va=0x14069f8f0 symbol=SQ_ClientTestVector_14069F8F0 status=cleaned name=SQ_ClientTestVector_14069F8F0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientTestVector_14069F8F0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const auto* vector = reinterpret_cast<const float*>(reinterpret_cast<const u8*>(vm->args) + 0x14);
    SQ_PushBool_141061CD0(vm, Client_TestVector_140864790(entity, vector));
    return Finish(vm, 1);
}

extern "C" bool Client_TestEntity_1405AA3C0(void*);

// @decomp va=0x1406a17d0 symbol=SQ_ClientTestEntity_1406A17D0 status=cleaned name=SQ_ClientTestEntity_1406A17D0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientTestEntity_1406A17D0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    SQ_PushBool_141061CD0(vm, Client_TestEntity_1405AA3C0(entity));
    return Finish(vm, 1);
}

extern "C" const char* Client_QueryString_140867E90(void*, const char*);

// @decomp va=0x1406a3460 symbol=SQ_ClientQueryString_1406A3460 status=cleaned name=SQ_ClientQueryString_1406A3460 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientQueryString_1406A3460(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const char* key = vm->args[1].stringObject + 0x40;
    return PushStringResult(vm, Client_QueryString_140867E90(entity, key));
}

extern "C" bool Client_TestFloat_1401F9930(void*, float);

// @decomp va=0x1406a5a20 symbol=SQ_ClientTestFloat_1406A5A20 status=cleaned name=SQ_ClientTestFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientTestFloat_1406A5A20(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    SQ_PushBool_141061CD0(vm, Client_TestFloat_1401F9930(entity, ReadFloat(vm->args[1])));
    return Finish(vm, 1);
}

extern "C" void Client_SetIntAndFlag_140619BF0(void*, int, bool);

// @decomp va=0x1406a83a0 symbol=SQ_ClientSetIntAndFlag_1406A83A0 status=cleaned name=SQ_ClientSetIntAndFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientSetIntAndFlag_1406A83A0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value* args = vm->args;
    int flag = args[2].integer;
    int value = ReadInt(args[1]);
    Client_SetIntAndFlag_140619BF0(entity, value, flag != 0);
    return Finish(vm, 0);
}

extern "C" bool Client_TestFlag_1406BD7AC(void*, bool);

// @decomp va=0x1406a9660 symbol=SQ_ClientTestFlag_1406A9660 status=cleaned name=SQ_ClientTestFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientTestFlag_1406A9660(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    SQ_PushBool_141061CD0(vm, Client_TestFlag_1406BD7AC(entity, vm->args[1].integer != 0));
    return Finish(vm, 1);
}

extern "C" const char** Client_GetIndexedString_1407D9BF0(void*, const char**, int);

// @decomp va=0x1406aa130 symbol=SQ_ClientGetIndexedString_1406AA130 status=cleaned name=SQ_ClientGetIndexedString subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientGetIndexedString_1406AA130(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    int index = ReadInt(vm->args[1]);
    const char* text;
    return PushStringResult(vm, *Client_GetIndexedString_1407D9BF0(entity, &text, index));
}

extern "C" const char* Client_QueryString_1407D6410(void*, const char*);

// @decomp va=0x1406aada0 symbol=SQ_ClientQueryString_1406AADA0 status=cleaned name=SQ_ClientQueryString_1406AADA0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientQueryString_1406AADA0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const char* key = vm->args[1].stringObject + 0x40;
    return PushStringResult(vm, Client_QueryString_1407D6410(entity, key));
}

extern "C" const char** Client_GetString_1406208F0(void*, const char**);

// @decomp va=0x1406ab380 symbol=SQ_ClientGetString_1406AB380 status=cleaned name=SQ_ClientGetString subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClientGetString_1406AB380(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const char* text;
    return PushStringResult(vm, *Client_GetString_1406208F0(entity, &text));
}
