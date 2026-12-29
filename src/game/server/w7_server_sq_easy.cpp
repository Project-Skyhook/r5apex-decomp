// @decomp-flags /fp:precise
// Server-side Squirrel entity property getters, timers, and vector queries.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct Vec3 { f32 x, y, z; };

struct CGlobalVars
{
    u8 pad00[0x28];
    f32 curtime; // +0x28
};

extern "C" CGlobalVars* g_pGlobals;
extern "C" Vec3 g_OutVecSlot1;
extern "C" Vec3 g_OutVecSlot2;
extern "C" Vec3 g_OutVecSlot3;

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushFloat(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushVec3(VM* vm, const Vec3& v)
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
static FORCEINLINE void SetVec3NotifyPerAxis(u8* ent, const f32* src)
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

// Updates Vector3 at entity+0x56C, calling NetworkStateChanged (vfunc +0x868) per modified axis.
// @decomp va=0x140e65240 symbol=SQ_Server_SetNetVec3_56C status=cleaned name=SQ_Server_SetNetVec3_56C subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetVec3_56C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const f32* src = reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    SetVec3NotifyPerAxis<0x56c>(static_cast<u8*>(raw), src);
    return FinishVoid(vm);
}

// Returns elapsed time inside [start(+0x15B4), end(+0x15B8)] when byte flag +0x499 is clear, else 0.0f.
// @decomp va=0x140d1f300 symbol=SQ_Server_GetWindowElapsed status=cleaned name=SQ_Server_GetWindowElapsed subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetWindowElapsed(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    f32 val;
    if (!ent[0x499])
    {
        f32 now = g_pGlobals->curtime;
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
    return PushFloat(vm, val);
}

// Queries entity vfunc +0x4E0 for its first basis vector (slot 1) and pushes it.
// @decomp va=0x140d1c200 symbol=SQ_Server_GetBasisVec1 status=cleaned name=SQ_Server_GetBasisVec1 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBasisVec1(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3*, Vec3*, Vec3*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, &g_OutVecSlot1, nullptr, nullptr);
    return PushVec3(vm, g_OutVecSlot1);
}

// Queries entity vfunc +0x4E0 for its third basis vector (slot 3) and pushes it.
// @decomp va=0x140d1c040 symbol=SQ_Server_GetBasisVec3 status=cleaned name=SQ_Server_GetBasisVec3 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBasisVec3(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3*, Vec3*, Vec3*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, nullptr, nullptr, &g_OutVecSlot3);
    return PushVec3(vm, g_OutVecSlot3);
}

// Queries entity vfunc +0x4E0 for its second basis vector (slot 2) and pushes it.
// @decomp va=0x140d1c120 symbol=SQ_Server_GetBasisVec2 status=cleaned name=SQ_Server_GetBasisVec2 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBasisVec2(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3*, Vec3*, Vec3*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, nullptr, &g_OutVecSlot2, nullptr);
    return PushVec3(vm, g_OutVecSlot2);
}

// Returns int at +0x300 when mode at +0x2F8 equals 1, otherwise -1.
// @decomp va=0x140d1a650 symbol=SQ_Server_GetMode1Value status=cleaned name=SQ_Server_GetMode1Value subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetMode1Value(VM* vm)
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

// Returns int at +0x2FC when mode at +0x2F8 equals 0, otherwise -1.
// @decomp va=0x140d1a730 symbol=SQ_Server_GetMode0Value status=cleaned name=SQ_Server_GetMode0Value subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetMode0Value(VM* vm)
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

// Returns max(0.0f, end(+0x15B8) - curtime).
// @decomp va=0x140d1f3e0 symbol=SQ_Server_GetWindowTimeLeft status=cleaned name=SQ_Server_GetWindowTimeLeft subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetWindowTimeLeft(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    f32 now = g_pGlobals->curtime;
    f32 end = *reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x15b8);
    f32 left;
    if (now > end)
        left = 0.0f;
    else
        left = end - now;
    return PushFloat(vm, left);
}
