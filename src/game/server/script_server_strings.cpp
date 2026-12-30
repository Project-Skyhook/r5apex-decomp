// @decomp-flags /fp:precise
// Server script bindings forwarding server strings, finding entities, and querying player strings.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerStringCalls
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

struct Server;
struct Methods
{
    void* before240[0x240 / 8];
    void (*SendA)(Server*, const char*, const char*, const char*);
    void* before5b8[(0x5b8 - 0x248) / 8];
    const char* (*QueryA)(Server*, int);
    void* before6a0[(0x6a0 - 0x5c0) / 8];
    const char* (*QueryB)(Server*, int);
    void* before6f8[(0x6f8 - 0x6a8) / 8];
    void (*SendB)(Server*, const char*, const char*, const char*);
};
struct Server { Methods* methods; };
struct Vector;
extern "C" Server* g_server_14D4EC388;
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void* FindEntity_140D376F0(VM*, const char*, const Vector*, float);
extern "C" void PushEntity_140B38440(VM*, void*);

static FORCEINLINE const char* String(const Value& value)
{
    return static_cast<const char*>(value.object) + 0x40;
}
}
using namespace ServerStringCalls;

// @decomp va=0x140e61560 symbol=SQ_SendServerStrings_140E61560 status=cleaned name=SQ_SendServerStrings_140E61560 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SendServerStrings_140E61560(VM* vm)
{
    Value* args = vm->args;
    Server* server = g_server_14D4EC388;
    server->methods->SendA(server, String(args[1]), String(args[2]), String(args[3]));
    return Finish(vm, 0);
}

// @decomp va=0x140e615d0 symbol=SQ_SendServerStrings_140E615D0 status=cleaned name=SQ_SendServerStrings_140E615D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SendServerStrings_140E615D0(VM* vm)
{
    Value* args = vm->args;
    Server* server = g_server_14D4EC388;
    server->methods->SendB(server, String(args[1]), String(args[2]), String(args[3]));
    return Finish(vm, 0);
}

// @decomp va=0x140e64740 symbol=SQ_FindEntity_140E64740 status=cleaned name=SQ_FindEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_FindEntity_140E64740(VM* vm)
{
    Value* args = vm->args;
    float radius = args[3].type == 0x5000004 ? args[3].number : static_cast<float>(args[3].integer);
    const Vector* origin = reinterpret_cast<const Vector*>(&args[2].extra);
    void* entity = FindEntity_140D376F0(vm, String(args[1]), origin, radius);
    PushEntity_140B38440(vm, entity);
    return Finish(vm, 1);
}

// @decomp va=0x140e70120 symbol=SQ_QueryPlayerString_140E70120 status=cleaned name=SQ_QueryPlayerString_140E70120 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryPlayerString_140E70120(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Server* server = g_server_14D4EC388;
    const char* value = server->methods->QueryA(server, *reinterpret_cast<short*>(receiver + 0x58) - 1);
    PushString_141061A50(vm, value, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140e762c0 symbol=SQ_QueryPlayerString_140E762C0 status=cleaned name=SQ_QueryPlayerString_140E762C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryPlayerString_140E762C0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Server* server = g_server_14D4EC388;
    const char* value = server->methods->QueryB(server, *reinterpret_cast<short*>(receiver + 0x58) - 1);
    PushString_141061A50(vm, value, -1);
    return Finish(vm, 1);
}

extern "C" const char g_EmptyStr_141324120[];
extern "C" void* CreatePlayerDecoy_140BD6D50(
    int unused, u8* owner, const char* name, const char* model, int first, int second,
    float duration, bool enabled, bool alternate);

// @decomp va=0x140e77940 size=220 symbol=SQ_CreatePlayerDecoy_140E77940 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CreatePlayerDecoy_140E77940(VM* vm)
{
    u8* owner;
    if (!SQ_GetNetEntity_1410586E0(vm, &owner))
        return -1;

    Value* args = vm->args;
    int enabled = args[6].integer;
    float duration = args[5].type == 0x5000004 ? args[5].number : static_cast<float>(args[5].integer);
    int second = args[4].type == 0x5000002 ? args[4].integer : static_cast<int>(args[4].number);
    int first = args[3].type == 0x5000002 ? args[3].integer : static_cast<int>(args[3].number);
    void* decoy = CreatePlayerDecoy_140BD6D50(first, owner, g_EmptyStr_141324120,
        String(args[2]), first, second, duration, enabled != 0, false);
    PushEntity_140B38440(vm, decoy);
    return Finish(vm, 1);
}
