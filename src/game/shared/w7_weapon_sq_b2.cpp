// @decomp-flags /fp:precise
// Shared weapon Squirrel networked setters and property getters.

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
    u8 pad00[0x40];
    s32 tickcount;         // +0x40
    f32 interval_per_tick; // +0x44
    u8 pad48[0x30];
    CEdictFlags* m_pEdicts; // +0x78
};

extern "C" CGlobalVars* g_pGlobals;

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals->m_pEdicts->m_Flags[idx], 0x200);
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
    CGlobalVars* g = g_pGlobals;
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
