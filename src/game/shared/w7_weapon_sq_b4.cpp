// @decomp-flags /fp:precise
// Shared weapon Squirrel integer setters and state reset helpers.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_WSB4
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_WSB4
{
    u8 pad00[0x78];
    CEdictFlags_WSB4* m_pEdicts; // +0x78
};

extern "C" CGlobals_WSB4* g_pGlobals_WSB4;
extern "C" const char g_Err_1026520[];
extern "C" const char g_Err_1027770[];
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" void ResetSub_140c2f740(void* sub);

template<typename T>
static FORCEINLINE T* KeepPtr_WSB4(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE void MarkChanged_WSB4(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_WSB4->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid_WSB4(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x141026520 symbol=SQ_SetNonNegInt_1026520 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetNonNegInt_1026520(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        LogWarning_1408ddb70(g_Err_1026520, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1580);
        if (*field != val)
        {
            MarkChanged_WSB4(ent);
            *field = val;
        }
    }
    return FinishVoid_WSB4(vm);
}

// @decomp va=0x141027770 symbol=SQ_SetNonNegInt_1027770 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetNonNegInt_1027770(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        LogWarning_1408ddb70(g_Err_1027770);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x122c);
        if (*field != val)
        {
            MarkChanged_WSB4(ent);
            *field = val;
        }
    }
    return FinishVoid_WSB4(vm);
}
