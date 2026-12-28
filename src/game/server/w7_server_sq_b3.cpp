// @decomp-flags /fp:precise
// Server-side Squirrel entity field setters and vector getters.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct Vec3_SB3 { f32 x, y, z; };

struct CGlobals_SB3
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern "C" CGlobals_SB3* g_pGlobals_SB3;
extern "C" const f32 g_UpZ_e6ab20;

static FORCEINLINE s32 FinishVoid_SB3(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushFloat_SB3(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushVec3_SB3(VM* vm, const Vec3_SB3& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

// @decomp va=0x140e76200 symbol=SQ_GetXYDistSq_e76200 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetXYDistSq_e76200(VM* vm)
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

// @decomp va=0x140d1bb90 symbol=SQ_SetVec3Notify_d1bb90 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetVec3Notify_d1bb90(VM* vm)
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
    return FinishVoid_SB3(vm);
}
