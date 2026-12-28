// @decomp-flags /fp:precise
// Shared weapon Squirrel bindings for entity state, timers, and networked vectors.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_WSE
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_WSE
{
    u8 pad00[0x28];
    f32 curtime;               // +0x28
    u8 pad2c[0x4c];
    CEdictFlags_WSE* m_pEdicts; // +0x78
};

struct Vec3_WSE { f32 x, y, z; };

extern "C" CGlobals_WSE* g_pGlobals_WSE;
extern "C" f32 g_RefVal_1027480;

static FORCEINLINE s32 PushInt_WSE(VM* vm, s32 v)
{
    Value res;
    res.tag = 0x05000002;
    res.object = nullptr;
    res.integer = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushFloat_WSE(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 FinishVoid_WSE(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x141027480 symbol=SQ_GetCondInt_1027480 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_GetCondInt_1027480(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (ent[0x1cce] && *reinterpret_cast<f32*>(ent + 0x1544) == g_RefVal_1027480)
        val = *reinterpret_cast<s32*>(ent + 0x12f4);
    else
        val = -1;
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}

// @decomp va=0x140fe17a0 symbol=SQ_SetNetVec3_fe17a0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetNetVec3_fe17a0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    const Vec3_WSE src = *reinterpret_cast<const Vec3_WSE*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    Vec3_WSE* dst = reinterpret_cast<Vec3_WSE*>(ent + 0xb30);
    f32 x = src.x, y = src.y, z = src.z;
    if (x != dst->x || y != dst->y || z != dst->z)
    {
        s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
        if (idx != -1)
            _InterlockedOr16(&g_pGlobals_WSE->m_pEdicts->m_Flags[idx], 0x200);
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
    return FinishVoid_WSE(vm);
}

// @decomp va=0x1410228f0 symbol=SQ_GetElapsed_10228f0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_GetElapsed_10228f0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    f32 val;
    if (*reinterpret_cast<s32*>(ent + 0x1234) == 7)
    {
        f32 now = g_pGlobals_WSE->curtime;
        f32 end = *reinterpret_cast<f32*>(ent + 0x1568);
        if (end > now)
            val = now - (end - *reinterpret_cast<f32*>(ent + 0x1d58));
        else
            val = 0.0f;
    }
    else
    {
        val = 0.0f;
    }
    return PushFloat_WSE(vm, val);
}

// @decomp va=0x1410275e0 symbol=SQ_GetCondIntByte_10275e0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_GetCondIntByte_10275e0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (!ent[0x1296])
        val = -1;
    else
        val = *reinterpret_cast<s32*>(ent + 0x12f0);
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}
