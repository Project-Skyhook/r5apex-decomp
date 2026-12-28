// @decomp-flags /fp:precise
// Server-side Squirrel entity field mutators, flag toggles, and edict queries.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_SB4
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_SB4
{
    u8 pad00[0x78];
    CEdictFlags_SB4* m_pEdicts; // +0x78
};

struct NetworkChangeListener_SB4
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" CGlobals_SB4* g_pGlobals_SB4;
extern "C" void*** g_pObj_e6e330;
extern "C" void*** g_pObj_d18ce0;
extern "C" s32 g_Offset_e71810;
extern "C" const char g_ErrFmt_d17c30[];
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);

template<typename T>
static FORCEINLINE T* KeepPtr_SB4(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE void MarkChanged_SB4(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_SB4->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid_SB4(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt_SB4(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

// @decomp va=0x140e6e330 symbol=SQ_CallEdictVoid90_e6e330 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CallEdictVoid90_e6e330(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(raw) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    reinterpret_cast<void(*)(void*, s32)>((*g_pObj_e6e330)[0x90 / 8])(g_pObj_e6e330, p);
    return FinishVoid_SB4(vm);
}

// @decomp va=0x140d18ce0 symbol=SQ_GetEdictShort118_d18ce0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetEdictShort118_d18ce0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u16 idx = *reinterpret_cast<u16*>(static_cast<u8*>(raw) + 0x58);
    s16 res = reinterpret_cast<s16(*)(void*, u32)>((*g_pObj_d18ce0)[0x118 / 8])(g_pObj_d18ce0, idx);
    return PushInt_SB4(vm, static_cast<s32>(res));
}

// @decomp va=0x140d17c30 symbol=SQ_SetBoundedInt4_d17c30 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetBoundedInt4_d17c30(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        LogWarning_1408ddb70(g_ErrFmt_d17c30, 4);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x628);
        if (*field != val)
        {
            MarkChanged_SB4(ent);
            *field = val;
        }
    }
    return FinishVoid_SB4(vm);
}
