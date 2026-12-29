// @decomp-flags /fp:precise
// Shared weapon Squirrel validated non-negative integer setters.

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
extern "C" const char g_ErrNonNeg1580[];
extern "C" const char g_ErrNonNeg122C[];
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
