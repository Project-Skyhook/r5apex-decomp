// @decomp-flags /fp:precise
// Server script bindings updating player vectors, testing flags, and setting strings.
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerScriptFields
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

extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" void UpdateVector_140D00F10(u8*);
extern "C" void UpdateVector_140D00790(u8*);
extern "C" void PushVector_141061D30(VM*, const void*);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" char* CopyString_1411BD6D0(char*, const char*, size_t);
extern "C" char g_entityType_1423A29D0;
extern "C" u8* ResolveEntity_141056980(VM*, Value*, void*);
}
using namespace PlayerScriptFields;

// @decomp va=0x140d1be40 symbol=SQ_GetUpdatedVector_140D1BE40 status=cleaned name=SQ_GetUpdatedVector_140D1BE40 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetUpdatedVector_140D1BE40(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    if (static_cast<u8>(*reinterpret_cast<u32*>(entity + 0x230) >> 12) & 1)
        UpdateVector_140D00F10(entity);
    PushVector_141061D30(vm, entity + 0x3dc);
    return Finish(vm, 1);
}

// @decomp va=0x140d1c520 symbol=SQ_GetUpdatedVector_140D1C520 status=cleaned name=SQ_GetUpdatedVector_140D1C520 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetUpdatedVector_140D1C520(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    if (static_cast<u8>(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        UpdateVector_140D00790(entity);
    PushVector_141061D30(vm, entity + 0x450);
    return Finish(vm, 1);
}

// @decomp va=0x140e63060 symbol=SQ_TestPlayerFlag_140E63060 status=cleaned name=SQ_TestPlayerFlag_140E63060 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TestPlayerFlag_140E63060(VM* vm)
{
    Value arg = vm->args[1];
    u8* entity = ResolveEntity_141056980(vm, &arg, &g_entityType_1423A29D0);
    int result = entity ? ((*reinterpret_cast<u32*>(entity + 0xd8) >> 23) & 1) : 0;
    PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}

// @decomp va=0x140e63160 symbol=SQ_TestPlayerFlag_140E63160 status=cleaned name=SQ_TestPlayerFlag_140E63160 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TestPlayerFlag_140E63160(VM* vm)
{
    Value arg = vm->args[1];
    u8* entity = ResolveEntity_141056980(vm, &arg, &g_entityType_1423A29D0);
    int result = entity ? ((*reinterpret_cast<u32*>(entity + 0xd8) >> 21) & 1) : 0;
    PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}

// @decomp va=0x140e75ac0 symbol=SQ_SetPlayerString_140E75AC0 status=cleaned name=SQ_SetPlayerString_140E75AC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetPlayerString_140E75AC0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int value = args[2].type == 0x5000002 ? args[2].integer : static_cast<int>(args[2].number);
    const char* text = static_cast<const char*>(args[1].object) + 0x40;
    u8* entity = receiver;
    char* buffer = reinterpret_cast<char*>(entity + 0x6dec);
    *reinterpret_cast<int*>(entity + 0x6e0c) = value;
    CopyString_1411BD6D0(buffer, text, 32);
    buffer[31] = 0;
    return Finish(vm, 0);
}

// @decomp va=0x140e75ff0 symbol=SQ_SetPlayerString_140E75FF0 status=cleaned name=SQ_SetPlayerString_140E75FF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetPlayerString_140E75FF0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int value = args[1].type == 0x5000002 ? args[1].integer : static_cast<int>(args[1].number);
    const char* text = static_cast<const char*>(args[2].object) + 0x40;
    u8* entity = receiver;
    char* buffer = reinterpret_cast<char*>(entity + 0x6dcc);
    *reinterpret_cast<int*>(entity + 0x6dc8) = value;
    CopyString_1411BD6D0(buffer, text, 32);
    buffer[31] = 0;
    return Finish(vm, 0);
}
