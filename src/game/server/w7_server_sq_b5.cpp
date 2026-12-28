// @decomp-flags /fp:precise
// Server-side Squirrel entity mutators, flag queries, and string/vector getters.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_SB5
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_SB5
{
    u8 pad00[0x78];
    CEdictFlags_SB5* m_pEdicts; // +0x78
};

struct CEntInfo_SB5
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CGlobals_SB5* g_pGlobals_SB5;
extern "C" CEntInfo_SB5 g_EntList_SB5[];
extern "C" const char g_Err_d1dd30[];
extern "C" const char g_StrA_e7be10[];
extern "C" const char g_StrB_e7be10[];
extern "C" const char g_StrC_e7be10[];
extern "C" const char g_Empty_e755c0[];
extern "C" const char* g_NameTbl_e755c0[];
extern "C" const u32 g_Off_e755c0;
extern "C" const u32 g_OffA_e72d90;
extern "C" const u32 g_OffB_e72d90;
extern "C" const u32 g_OffA_e72e30;
extern "C" const u32 g_OffB_e72e30;

extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" void OnFloatChanged_140cccca0(void* ent);
extern "C" void AddEntityFlag_140b59db0(void* ent, u32 flag);
extern "C" void SetFlagNotify_140dd4800(void* ent, bool flag);
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);
extern "C" void SQ_PushVec3Ptr_141061D30(VM* vm, const void* vec);

template<typename T>
static FORCEINLINE T* KeepPtr_SB5(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE void MarkChanged_SB5(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_SB5->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE void* Resolve_SB5(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_SB5* info = &g_EntList_SB5[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

static FORCEINLINE s32 FinishVoid_SB5(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 FinishOne_SB5(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140d1dd30 symbol=SQ_SetNonNegInt_d1dd30 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetNonNegInt_d1dd30(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        LogWarning_1408ddb70(g_Err_d1dd30, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x15dc);
        if (*field != val)
        {
            MarkChanged_SB5(ent);
            *field = val;
        }
    }
    return FinishVoid_SB5(vm);
}

// @decomp va=0x140d16740 symbol=SQ_ToggleFlag800_d16740 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ToggleFlag800_d16740(VM* vm)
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
                MarkChanged_SB5(ent);
                *field = nv;
            }
        }
    }
    else
    {
        AddEntityFlag_140b59db0(ent, 0x800u);
    }
    return FinishVoid_SB5(vm);
}
