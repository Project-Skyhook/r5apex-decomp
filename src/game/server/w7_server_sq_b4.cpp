// @decomp-flags /fp:precise
// Server-side Squirrel edict calls and bounded usable-priority setter.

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
    u8 pad00[0x78];
    CEdictFlags* m_pEdicts; // +0x78
};

extern "C" CGlobalVars* g_pGlobals;
extern "C" void*** g_pEdictServiceA;
extern "C" void*** g_pEdictServiceB;
extern "C" const char g_ErrBoundedInt4[];
extern "C" void ScriptLogWarning(const char* fmt, ...);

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

// Invokes g_pEdictServiceA vfunc +0x90 with the entity's edict index (or 0 if invalid).
// @decomp va=0x140e6e330 symbol=SQ_Server_CallEdictService90 status=cleaned name=SQ_Server_CallEdictService90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CallEdictService90(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(raw) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    reinterpret_cast<void(*)(void*, s32)>((*g_pEdictServiceA)[0x90 / 8])(g_pEdictServiceA, p);
    return FinishVoid(vm);
}

// Queries g_pEdictServiceB vfunc +0x118 with the entity's edict index and pushes the s16 result.
// @decomp va=0x140d18ce0 symbol=SQ_Server_GetEdictShort118 status=cleaned name=SQ_Server_GetEdictShort118 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictShort118(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u16 idx = *reinterpret_cast<u16*>(static_cast<u8*>(raw) + 0x58);
    s16 res = reinterpret_cast<s16(*)(void*, u32)>((*g_pEdictServiceB)[0x118 / 8])(g_pEdictServiceB, idx);
    return PushInt(vm, static_cast<s32>(res));
}

// Validates val in [0, 4] and updates networked int field +0x628 (usable priority).
// @decomp va=0x140d17c30 symbol=SQ_Server_SetBoundedInt4_628 status=cleaned name=SQ_Server_SetBoundedInt4_628 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetBoundedInt4_628(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        ScriptLogWarning(g_ErrBoundedInt4, 4);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x628);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}
