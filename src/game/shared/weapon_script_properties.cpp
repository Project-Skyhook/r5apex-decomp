// @decomp-flags /fp:precise

// Shared weapon Squirrel networked property setters, timers, and query bindings.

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
    u8 pad2c[0x14];
    s32 tickcount;          // +0x40
    f32 interval_per_tick;  // +0x44
    u8 pad48[0x30];
    CEdictFlags* m_pEdicts; // +0x78
};

extern "C" CGlobalVars* g_pServerGlobals_14D4EC368;

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pServerGlobals_14D4EC368->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushFloat(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

// Bitwise-ORs argument bits into networked int field at +0x5B4, marking edict dirty if changed.
// @decomp va=0x141036ff0 symbol=SQ_Weapon_OrNetFlags5B4 status=cleaned name=SQ_Weapon_OrNetFlags5B4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_OrNetFlags5B4(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 bits = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = static_cast<u8*>(raw);
    s32* field = reinterpret_cast<s32*>(ent + 0x5b4);
    s32 nv = *field | bits;
    if (*field != nv)
    {
        MarkEdictChanged(ent);
        *field = nv;
    }
    return FinishVoid(vm);
}

// Resets networked int field at +0x122C to -1, marking edict dirty if changed.
// @decomp va=0x1410276c0 symbol=SQ_Weapon_ResetNetInt122C status=cleaned name=SQ_Weapon_ResetNetInt122C subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_ResetNetInt122C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32* field = reinterpret_cast<s32*>(ent + 0x122c);
    if (*field != -1)
    {
        MarkEdictChanged(ent);
        *field = -1;
    }
    return FinishVoid(vm);
}

// Sets networked int field at +0xB40 to argument value, marking edict dirty if changed.
// @decomp va=0x141037e70 symbol=SQ_Weapon_SetNetIntB40 status=cleaned name=SQ_Weapon_SetNetIntB40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetNetIntB40(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = static_cast<u8*>(raw);
    s32* field = reinterpret_cast<s32*>(ent + 0xb40);
    if (*field != val)
    {
        MarkEdictChanged(ent);
        *field = val;
    }
    return FinishVoid(vm);
}

// Copies int field at +0x1B48 into networked field at +0x1580, marking edict dirty if changed.
// @decomp va=0x141026690 symbol=SQ_Weapon_SyncNetInt1580 status=cleaned name=SQ_Weapon_SyncNetInt1580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SyncNetInt1580(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32* dst = reinterpret_cast<s32*>(ent + 0x1580);
    s32* src = reinterpret_cast<s32*>(ent + 0x1b48);
    if (*dst != *src)
    {
        MarkEdictChanged(ent);
        *dst = *src;
    }
    return FinishVoid(vm);
}

// Returns remaining time in seconds: (field[+0x23C4] - tickcount) * interval_per_tick.
// @decomp va=0x140fe26f0 symbol=SQ_Weapon_GetTickDeltaSec status=cleaned name=SQ_Weapon_GetTickDeltaSec subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetTickDeltaSec(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    CGlobalVars* g = g_pServerGlobals_14D4EC368;
    f32 sec = static_cast<f32>(*reinterpret_cast<s32*>(ent + 0x23c4) - g->tickcount) * g->interval_per_tick;
    return PushFloat(vm, sec);
}

// Returns the int at sub-object (+0x15A8) offset +0x264.
// @decomp va=0x141027130 symbol=SQ_Weapon_GetSubInt264 status=cleaned name=SQ_Weapon_GetSubInt264 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetSubInt264(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(raw) + 0x15a8);
    return PushInt(vm, *reinterpret_cast<s32*>(sub + 0x264));
}

// Returns the int at sub-object (+0x15A8) offset +0x268.
// @decomp va=0x141027c70 symbol=SQ_Weapon_GetSubInt268 status=cleaned name=SQ_Weapon_GetSubInt268 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetSubInt268(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(raw) + 0x15a8);
    return PushInt(vm, *reinterpret_cast<s32*>(sub + 0x268));
}

struct CLimitConfig
{
    u8 pad00[0x10];
    s32 maxVal; // +0x10
};

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" CLimitConfig* g_pMaxValLimit;
extern "C" void ScriptLogWarning(const char* fmt, ...);
extern "C" const char g_ErrBoundedMax[];
extern "C" const char g_ErrNonNegInt[];
extern "C" const char g_ErrByteRange[];

template<typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

// Stamps g_pServerGlobals_14D4EC368->curtime into networked float at +0x144C and notifies the listener at +0x1340.
// @decomp va=0x141025ed0 symbol=SQ_Weapon_StampCurTime144C status=cleaned name=SQ_Weapon_StampCurTime144C subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_StampCurTime144C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    f32 now = g_pServerGlobals_14D4EC368->curtime;
    struct Entity { u8 reserved[0x144c]; f32 field; };
    auto* entity = static_cast<Entity*>(raw);
    if (entity->field != now)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + 0x1340);
        listener->NetworkStateChanged(&KeepPtr(entity)->field);
        entity->field = now;
    }
    return FinishVoid(vm);
}

// Validates val in [-1, g_pMaxValLimit->maxVal) and stores it at networked field +0xB38.
// @decomp va=0x1410284e0 symbol=SQ_Weapon_SetBoundedMaxB38 status=cleaned name=SQ_Weapon_SetBoundedMaxB38 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetBoundedMaxB38(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < -1 || val >= g_pMaxValLimit->maxVal)
    {
        ScriptLogWarning(g_ErrBoundedMax);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0xb38);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Validates val >= 0 and updates networked field +0x155C when guard field +0x1560 is zero.
// @decomp va=0x1410286c0 symbol=SQ_Weapon_SetNonNegInt155C status=cleaned name=SQ_Weapon_SetNonNegInt155C subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetNonNegInt155C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        ScriptLogWarning(g_ErrNonNegInt);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        if (*reinterpret_cast<s32*>(ent + 0x1560) == 0)
        {
            s32* field = reinterpret_cast<s32*>(ent + 0x155c);
            if (*field != val)
            {
                MarkEdictChanged(ent);
                *field = val;
            }
        }
    }
    return FinishVoid(vm);
}

// Validates val in [0, 255] and stores it at networked field +0x1218.
// @decomp va=0x140fe2580 symbol=SQ_Weapon_SetByteRange1218 status=cleaned name=SQ_Weapon_SetByteRange1218 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetByteRange1218(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 255)
    {
        ScriptLogWarning(g_ErrByteRange, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1218);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Validates val in [0, 4] and stores it at networked field +0x1214.
// @decomp va=0x140fe29e0 symbol=SQ_Weapon_SetBoundedInt4_1214 status=cleaned name=SQ_Weapon_SetBoundedInt4_1214 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetBoundedInt4_1214(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        ScriptLogWarning("Index must be in the range of [0,%d]", 4);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1214);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

extern "C" const char g_ErrNonNeg1580[];
extern "C" const char g_ErrNonNeg122C[];

// Validates val >= 0 and updates networked int field +0x1580, marking edict dirty if changed.
// @decomp va=0x141026520 symbol=SQ_Weapon_SetNonNegInt1580 status=cleaned name=SQ_Weapon_SetNonNegInt1580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetNonNegInt1580(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        ScriptLogWarning(g_ErrNonNeg1580, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1580);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Validates val >= 0 and updates networked int field +0x122C, marking edict dirty if changed.
// @decomp va=0x141027770 symbol=SQ_Weapon_SetNonNegInt122C status=cleaned name=SQ_Weapon_SetNonNegInt122C subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetNonNegInt122C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        ScriptLogWarning(g_ErrNonNeg122C);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x122c);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

extern "C" const char g_ErrMissingWeaponName[];
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

static FORCEINLINE s32 FinishOne(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Pushes the string at (+0x1228) + 6, logging a warning and pushing null if the pointer is null.
// @decomp va=0x140fe30d0 symbol=SQ_Weapon_GetSubName1228 status=cleaned name=SQ_Weapon_GetSubName1228 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetSubName1228(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const char* p = *reinterpret_cast<const char**>(static_cast<u8*>(raw) + 0x1228);
    if (!p)
        ScriptLogWarning(g_ErrMissingWeaponName);
    SQ_PushString_141061A50(vm, !p ? nullptr : (p + 6), -1);
    return FinishOne(vm);
}

extern "C" void*** g_pStringTable_14D4EC360;

// Validates val in [0, 4], updates field +0x12C8, and notifies listener at +0x1258 if changed.
// @decomp va=0x141022dd0 symbol=SQ_Weapon_SetBoundedListener12C8 status=cleaned name=SQ_Weapon_SetBoundedListener12C8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetBoundedListener12C8(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        ScriptLogWarning("Invalid index #%d. Must be within [0,%d).", val, 5);
    }
    else
    {
        struct Entity { u8 reserved[0x12c8]; s32 field; };
        auto* entity = static_cast<Entity*>(raw);
        if (entity->field != val)
        {
            auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + 0x1258);
            listener->NetworkStateChanged(&KeepPtr(entity)->field);
            entity->field = val;
        }
    }
    return FinishVoid(vm);
}

// Looks up the string associated with ID at +0x1328 via g_pStringTable_14D4EC360 vfunc +0x20 and pushes it.
// @decomp va=0x141021ab0 symbol=SQ_Weapon_GetLookupString1328 status=cleaned name=SQ_Weapon_GetLookupString1328 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetLookupString1328(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    s32 id = *reinterpret_cast<s32*>(static_cast<u8*>(raw) + 0x1328);
    const char* s = reinterpret_cast<const char*(*)(void*, s32)>((*g_pStringTable_14D4EC360)[0x20 / 8])(g_pStringTable_14D4EC360, id);
    SQ_PushString_141061A50(vm, s, -1);
    return FinishOne(vm);
}

struct Vec3 { f32 x, y, z; };

extern "C" f32 g_RefTimeThreshold;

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
            _InterlockedOr16(&g_pServerGlobals_14D4EC368->m_pEdicts->m_Flags[idx], 0x200);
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
        f32 now = g_pServerGlobals_14D4EC368->curtime;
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
