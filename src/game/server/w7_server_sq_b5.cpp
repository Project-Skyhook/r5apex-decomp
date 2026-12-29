// @decomp-flags /fp:precise
// Server-side Squirrel entity integer setter and flag-bit toggle bindings.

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
extern "C" const char g_ErrNonNegInt15DC[];
extern "C" void ScriptLogWarning(const char* fmt, ...);
extern "C" void Entity_AddFlagBit(void* ent, u32 flag);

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

// Validates val >= 0 and updates networked int field +0x15DC, marking edict dirty if changed.
// @decomp va=0x140d1dd30 symbol=SQ_Server_SetNonNegInt15DC status=cleaned name=SQ_Server_SetNonNegInt15DC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNonNegInt15DC(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        ScriptLogWarning(g_ErrNonNegInt15DC, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x15dc);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Clears entity flag bit 0x800 (+0xC8) when arg is non-zero, or adds it via Entity_AddFlagBit otherwise.
// @decomp va=0x140d16740 symbol=SQ_Server_ToggleFlag800 status=cleaned name=SQ_Server_ToggleFlag800 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_ToggleFlag800(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    if (vm->args[1].integer != 0)
    {
        u32* field = reinterpret_cast<u32*>(ent + 0xc8);
        if (*field & 0x800u)
        {
            u32 nv = *field & ~0x800u;
            if (*field != nv)
            {
                MarkEdictChanged(ent);
                *field = nv;
            }
        }
    }
    else
    {
        Entity_AddFlagBit(ent, 0x800u);
    }
    return FinishVoid(vm);
}
