// Server-side Squirrel simple getter bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

static FORCEINLINE int SQ_Finish(VM* vm, int count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" bool Entity_QueryBoolFlag(void*);
extern "C" f32 g_ServerDefaultFloat;
extern "C" void*** g_pServerNetStrings;

// Returns the byte field at entity+0x308 promoted to int.
// @decomp va=0x140d19160 symbol=SQ_Server_GetByteField308 status=cleaned name=SQ_Server_GetByteField308 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetByteField308(VM* vm)
{
    return GetInt(vm, [](void* p) { return static_cast<s32>(*reinterpret_cast<u8*>(static_cast<u8*>(p) + 0x308)); });
}

// Evaluates Entity_QueryBoolFlag on the receiver and returns it as an int.
// @decomp va=0x140d20c90 symbol=SQ_Server_GetBoolFlag status=cleaned name=SQ_Server_GetBoolFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBoolFlag(VM* vm)
{
    return GetInt(vm, [](void* p) { return static_cast<s32>(Entity_QueryBoolFlag(p)); });
}

// Pushes the global server float constant g_ServerDefaultFloat.
// @decomp va=0x140d25f20 symbol=SQ_Server_GetGlobalFloat status=cleaned name=SQ_Server_GetGlobalFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetGlobalFloat(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = g_ServerDefaultFloat;
    return Push(vm, result);
}

// Returns the constant float 1.0f for the entity receiver.
// @decomp va=0x140e6aa70 symbol=SQ_Server_GetConstOneFloat status=cleaned name=SQ_Server_GetConstOneFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetConstOneFloat(VM* vm)
{
    return GetFloat(vm, [](void*) { return 1.0f; });
}

// Queries server string table vfunc +0x410 with the entity's edict index and pushes the string.
// @decomp va=0x140e72bf0 symbol=SQ_Server_GetNetString410 status=cleaned name=SQ_Server_GetNetString410 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetNetString410(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    u16 idx = *reinterpret_cast<u16*>(static_cast<u8*>(ent) + 0x58);
    const char* s = reinterpret_cast<const char*(*)(void*, u16)>((*g_pServerNetStrings)[0x410 / 8])(g_pServerNetStrings, idx);
    SQ_PushString_141061A50(vm, s, -1);
    return SQ_Finish(vm, 1);
}
