// @decomp-flags /fp:precise
// Shared weapon Squirrel bindings for entity state, timers, and networked vectors.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVars
{
    u8 pad00[0x28];
    f32 curtime;            // +0x28
    u8 pad2c[0x4c];
    CEdictFlags* m_pEdicts; // +0x78
};

struct Vec3 { f32 x, y, z; };

extern "C" CGlobalVars* g_pGlobals;
extern "C" f32 g_RefTimeThreshold;

static FORCEINLINE s32 PushFloat(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Returns int at +0x12F4 if flag +0x1CCE is set and float at +0x1544 equals g_RefTimeThreshold, else -1.
// @decomp va=0x141027480 symbol=SQ_Weapon_GetCondInt12F4 status=cleaned name=SQ_Weapon_GetCondInt12F4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetCondInt12F4(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (ent[0x1cce] && *reinterpret_cast<f32*>(ent + 0x1544) == g_RefTimeThreshold)
        val = *reinterpret_cast<s32*>(ent + 0x12f4);
    else
        val = -1;
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}

// Writes the Vector3 argument to networked field +0xB30, marking edict dirty if any component changed.
// @decomp va=0x140fe17a0 symbol=SQ_Weapon_SetNetVec3B30 status=cleaned name=SQ_Weapon_SetNetVec3B30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetNetVec3B30(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    const Vec3 src = *reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    Vec3* dst = reinterpret_cast<Vec3*>(ent + 0xb30);
    f32 x = src.x, y = src.y, z = src.z;
    if (x != dst->x || y != dst->y || z != dst->z)
    {
        s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
        if (idx != -1)
            _InterlockedOr16(&g_pGlobals->m_pEdicts->m_Flags[idx], 0x200);
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
    return FinishVoid(vm);
}

// When state at +0x1234 equals 7 and end time (+0x1568) > curtime, returns elapsed duration since
// (end - duration[+0x1D58]); otherwise returns 0.0f.
// @decomp va=0x1410228f0 symbol=SQ_Weapon_GetState7Elapsed status=cleaned name=SQ_Weapon_GetState7Elapsed subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetState7Elapsed(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    f32 val;
    if (*reinterpret_cast<s32*>(ent + 0x1234) == 7)
    {
        f32 now = g_pGlobals->curtime;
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
    return PushFloat(vm, val);
}

// Returns int at +0x12F0 when byte flag at +0x1296 is non-zero, otherwise -1.
// @decomp va=0x1410275e0 symbol=SQ_Weapon_GetCondInt12F0 status=cleaned name=SQ_Weapon_GetCondInt12F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetCondInt12F0(VM* vm)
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
