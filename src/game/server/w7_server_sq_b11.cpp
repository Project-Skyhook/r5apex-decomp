// @decomp-flags /fp:precise
// Server-side Squirrel entity compare, flag, and vector getters.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct CEntInfo_SB11
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo_SB11 g_EntList_SB11[];
extern "C" u8 g_TypeDesc_e65bf0[];
extern "C" const char g_Err_d20c00[];
extern "C" const char g_Err_d20d40[];
extern "C" const char g_Err_d1dea0[];

extern "C" void* SQ_GetInstance_141056980(VM* vm, const Value* arg, void* typeDesc);
extern "C" void* GetSub_140fd89f0(void* ent);
extern "C" bool CheckSlotA_140b531b0(void* ent, s32 slot);
extern "C" bool CheckSlotB_140b55030(void* ent, s32 slot);
extern "C" bool CheckSlotC_140b58fa0(void* ent, s32 slot);
extern "C" void UpdateVecC_140d00f10(void* ent);
extern "C" void UpdateVecB_140d00790(void* ent);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" void SQ_PushVec3Ptr_141061D30(VM* vm, const void* vec);

static FORCEINLINE void* Resolve_SB11(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_SB11* info = &g_EntList_SB11[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

static FORCEINLINE s32 FinishOne_SB11(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140d20c00 symbol=SQ_CheckSlotA_d20c00 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CheckSlotA_d20c00(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (static_cast<u32>(slot) >= 3)
    {
        LogWarning_1408ddb70(g_Err_d20c00);
        res = false;
    }
    else
    {
        res = CheckSlotA_140b531b0(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne_SB11(vm);
}

// @decomp va=0x140d20d40 symbol=SQ_CheckSlotB_d20d40 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CheckSlotB_d20d40(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (static_cast<u32>(slot) >= 3)
    {
        LogWarning_1408ddb70(g_Err_d20d40);
        res = false;
    }
    else
    {
        res = CheckSlotB_140b55030(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne_SB11(vm);
}

// @decomp va=0x140d1dea0 symbol=SQ_CheckSlotC_d1dea0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CheckSlotC_d1dea0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (slot < 0)
    {
        LogWarning_1408ddb70(g_Err_d1dea0);
        res = false;
    }
    else
    {
        res = CheckSlotC_140b58fa0(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne_SB11(vm);
}
