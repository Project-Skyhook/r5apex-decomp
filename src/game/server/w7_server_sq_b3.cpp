// @decomp-flags /fp:precise
// Server-side Squirrel 2D squared magnitude getter and notified Vector3 setter.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Computes x^2 + y^2 from the float pair at entity offsets +0x6B74 / +0x6B78.
// @decomp va=0x140e76200 symbol=SQ_Server_GetXYDistSq6B74 status=cleaned name=SQ_Server_GetXYDistSq6B74 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetXYDistSq6B74(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    Value res = {};
    res.tag = 0x05000004;
    u8* ent = static_cast<u8*>(raw);
    f32 y = *reinterpret_cast<f32*>(ent + 0x6b78);
    f32 x = *reinterpret_cast<f32*>(ent + 0x6b74);
    res.number = x * x + y * y;
    return Push(vm, res);
}

// Updates Vector3 at entity+0x3CC and invokes NetworkStateChanged (vfunc +0x728) if modified.
// @decomp va=0x140d1bb90 symbol=SQ_Server_SetNetVec3_3CC status=cleaned name=SQ_Server_SetNetVec3_3CC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetVec3_3CC(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const f32* src = reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    f32* f = reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x3cc);
    if (src[0] != f[0] || src[1] != f[1] || src[2] != f[2])
    {
        u8* base = reinterpret_cast<u8*>(f) - 0x3cc;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x728 / 8])(base, f);
        f[0] = src[0];
        f[1] = src[1];
        f[2] = src[2];
    }
    return FinishVoid(vm);
}
