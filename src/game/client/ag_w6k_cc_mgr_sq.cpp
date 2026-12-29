// Client color correction manager Squirrel script bindings.
#include "tier0/platform.h"

namespace AgW6kCcMgrSq
{
struct SQVal
{
    u32 type;
    u32 pad04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad[0x4428];
    void* errCtx;
    u8 pad4430[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad[0x58];
    SQVal* stackBase;
    SQSharedState* shared;
};

struct CcSlot
{
    u8 pad00[0x0d];
    u8 inUse;
    u8 pad0e[2];
};
static_assert(sizeof(CcSlot) == 0x10, "CcSlot size");

struct CcMgr
{
    u8 hdr[0x08];
    CcSlot slots[0x20];
    u8 pad208[0x08];
    s32 monitors[3];
};

extern "C"
{
    extern CcMgr g_CcMgr_141F11FD0;
    void Warning_1408DDB70(const char*, ...);
    void PushBool_141061CD0(SQVM*, s32);
    void HandleErr_141055B50(void*, SQVM*);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x05000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag)
        return ret;
    HandleErr_141055B50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE bool UnassignMonitor(s32 monitor)
{
    if (static_cast<u32>(monitor) <= 2u)
    {
        if (g_CcMgr_141F11FD0.monitors[monitor] == -1)
        {
            Warning_1408DDB70("CColorCorrectionMgr::ScriptUnassignMonitor: Monitor %i isn't assigned to a color correction.\n", monitor);
            return false;
        }
        g_CcMgr_141F11FD0.monitors[monitor] = -1;
        return true;
    }
    Warning_1408DDB70("CColorCorrectionMgr::ScriptUnassignMonitor: Invalid monitor index %i. Valid range is 0 - %u.\n", monitor, 2);
    return false;
}

static FORCEINLINE bool AssignMonitor(s32 monitor, s32 idx)
{
    if (static_cast<u32>(monitor) <= 2u)
    {
        if (static_cast<u32>(idx) <= 0x1fu)
        {
            if (!g_CcMgr_141F11FD0.slots[idx].inUse)
            {
                Warning_1408DDB70("CColorCorrectionMgr::ScriptAssignMonitor: Index %i has no colorcorrection registered.\n", idx);
                return false;
            }
            g_CcMgr_141F11FD0.monitors[monitor] = idx;
            return true;
        }
        Warning_1408DDB70("CColorCorrectionMgr::ScriptAssignMonitor: Invalid colorcorrection index %i. Valid range is 0 - %i.\n", idx, 0x20);
        return false;
    }
    Warning_1408DDB70("CColorCorrectionMgr::ScriptAssignMonitor: Invalid monitor index %i. Valid range is 0 - %u.\n", monitor, 2);
    return false;
}

} // namespace AgW6kCcMgrSq

using namespace AgW6kCcMgrSq;

extern "C" {

// @decomp va=0x1406b26d0 symbol=sub_1406b26d0 status=cleaned name=sub_1406b26d0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406b26d0(SQVM* vm)
{
    s32 monitor = SQGetInt(&vm->stackBase[1]);
    PushBool_141061CD0(vm, UnassignMonitor(monitor));
    return Finish(vm, 1);
}

// @decomp va=0x1406b2770 symbol=sub_1406b2770 status=cleaned name=sub_1406b2770 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406b2770(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    s32 monitor = SQGetInt(&base[1]);
    PushBool_141061CD0(vm, AssignMonitor(monitor, idx));
    return Finish(vm, 1);
}

} // extern "C"
