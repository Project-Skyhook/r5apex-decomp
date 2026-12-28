// @decomp-flags /fp:precise
// Server-side Squirrel entity property getters, timers, and vector queries.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct Vec3_SQE { f32 x, y, z; };

struct CGlobals_SQE
{
    u8 pad00[0x28];
    f32 curtime; // +0x28
};

extern "C" CGlobals_SQE* g_pGlobals_SQE;
extern "C" Vec3_SQE g_OutVec_d1c200;
extern "C" Vec3_SQE g_OutVec_d1c040;
extern "C" Vec3_SQE g_OutVec_d1c120;

static FORCEINLINE s32 FinishVoid_SQE(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt_SQE(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushFloat_SQE(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushVec3_SQE(VM* vm, const Vec3_SQE& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

template<size_t FieldOffset>
static FORCEINLINE void SetVec3Notify_SQE(u8* ent, const f32* src)
{
    f32* f = reinterpret_cast<f32*>(ent + FieldOffset);
    f32 vx = src[0];
    if (f[0] != vx)
    {
        u8* base = reinterpret_cast<u8*>(f) - FieldOffset;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x868 / 8])(base, &f[0]);
        f[0] = vx;
    }
    f32 vy = src[1];
    if (f[1] != vy)
    {
        u8* base = reinterpret_cast<u8*>(f) - FieldOffset;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x868 / 8])(base, &f[1]);
        f[1] = vy;
    }
    f32 vz = src[2];
    if (f[2] != vz)
    {
        u8* base = reinterpret_cast<u8*>(f) - FieldOffset;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x868 / 8])(base, &f[2]);
        f[2] = vz;
    }
}

// @decomp va=0x140e65240 symbol=SQ_SetVec3_e65240 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetVec3_e65240(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const f32* src = reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    SetVec3Notify_SQE<0x56c>(static_cast<u8*>(raw), src);
    return FinishVoid_SQE(vm);
}

// @decomp va=0x140d1f300 symbol=SQ_GetWindowElapsed_d1f300 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetWindowElapsed_d1f300(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    f32 val;
    if (!ent[0x499])
    {
        f32 now = g_pGlobals_SQE->curtime;
        f32 start = *reinterpret_cast<f32*>(ent + 0x15b4);
        f32 end = *reinterpret_cast<f32*>(ent + 0x15b8);
        if (now >= start && now <= end)
            val = (start > now) ? 0.0f : (now - start);
        else
            val = 0.0f;
    }
    else
    {
        val = 0.0f;
    }
    return PushFloat_SQE(vm, val);
}

// @decomp va=0x140d1c200 symbol=SQ_GetVecOut1_d1c200 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetVecOut1_d1c200(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3_SQE*, Vec3_SQE*, Vec3_SQE*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, &g_OutVec_d1c200, nullptr, nullptr);
    return PushVec3_SQE(vm, g_OutVec_d1c200);
}

// @decomp va=0x140d1c040 symbol=SQ_GetVecOut3_d1c040 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetVecOut3_d1c040(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3_SQE*, Vec3_SQE*, Vec3_SQE*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, nullptr, nullptr, &g_OutVec_d1c040);
    return PushVec3_SQE(vm, g_OutVec_d1c040);
}

// @decomp va=0x140d1c120 symbol=SQ_GetVecOut2_d1c120 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetVecOut2_d1c120(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3_SQE*, Vec3_SQE*, Vec3_SQE*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, nullptr, &g_OutVec_d1c120, nullptr);
    return PushVec3_SQE(vm, g_OutVec_d1c120);
}

// @decomp va=0x140d1a650 symbol=SQ_GetCondInt1_d1a650 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetCondInt1_d1a650(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (*reinterpret_cast<s32*>(ent + 0x2f8) != 1)
        val = -1;
    else
        val = *reinterpret_cast<s32*>(ent + 0x300);
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}

// @decomp va=0x140d1a730 symbol=SQ_GetCondInt0_d1a730 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetCondInt0_d1a730(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (*reinterpret_cast<s32*>(ent + 0x2f8) != 0)
        val = -1;
    else
        val = *reinterpret_cast<s32*>(ent + 0x2fc);
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}

// @decomp va=0x140d1f3e0 symbol=SQ_GetTimeLeft_d1f3e0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetTimeLeft_d1f3e0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    f32 now = g_pGlobals_SQE->curtime;
    f32 end = *reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x15b8);
    f32 left;
    if (now > end)
        left = 0.0f;
    else
        left = end - now;
    return PushFloat_SQE(vm, left);
}
