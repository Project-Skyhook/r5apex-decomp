// Client entity script VM-context helpers and bindings.
#include "tier0/platform.h"

namespace AgW6kVmCtxSq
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
    u8 pad00[0x4428];
    void* errCtx;
    u8 pad4430[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad00[0x58];
    SQVal* stackBase;
    SQSharedState* shared;
};

struct RootVM
{
    u8 pad00[0x38];
    s32 idx38;
};

struct CtxEntry
{
    u8 pad00[0x08];
    void* callbacks[1];
};

extern "C"
{
    extern RootVM* g_pServerVM_14d4ea680;
    extern RootVM* g_pClientVM_14d4d9700;
    extern u32 g_MainThreadId_1641e443c;
    extern s32 g_VMThreadSlot_14d4ee8b8[];
    extern u8 g_Flags_14d4d969c[];
    extern u8* g_PtrTbl_14d4152a0[];
    extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

    void PushBool_141061CD0(SQVM*, u32);
    void HandleErr_141055B50(void*, SQVM*);
    s32 DispatchCB_1407842F0(void*, void*, void*);
    void Warning_1408DDB70(const char*, ...);
}

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM** base = reinterpret_cast<RootVM**>(g_VMThreadSlot_14d4ee8b8);
        RootVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return vm;
    }
    RootVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return fallback;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag)
        return ret;
    HandleErr_141055B50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kVmCtxSq

using namespace AgW6kVmCtxSq;

extern "C" {

// @decomp va=0x1408f7f50 symbol=sub_1408f7f50 status=cleaned name=sub_1408f7f50 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408f7f50(SQVM* vm)
{
    PushBool_141061CD0(vm, g_Flags_14d4d969c[GetCurrentRoot()->idx38]);
    return Finish(vm, 1);
}

// @decomp va=0x1407a60d0 symbol=sub_1407a60d0 status=cleaned name=sub_1407a60d0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407a60d0(SQVM* vm)
{
    u8* dst = g_PtrTbl_14d4152a0[static_cast<u32>(GetCurrentRoot()->idx38)];
    SQVal* arg = &vm->stackBase[1];
    s32 val;
    if (arg->type == 0x01000008u)
        val = arg->i;
    *dst = (val != 0);
    return Finish(vm, 0);
}

// @decomp va=0x1407843d0 symbol=sub_1407843d0 status=cleaned name=sub_1407843d0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407843d0(void* self, s32 buttonId, void* arg, s32 subIdx)
{
    RootVM* root = GetCurrentRoot();
    CtxEntry* entry = reinterpret_cast<CtxEntry*>(g_PtrTbl_14d4152a0[static_cast<u32>(root->idx38)]);
    void* cb = entry->callbacks[static_cast<s64>(buttonId) * 2 + subIdx];
    if (cb && DispatchCB_1407842F0(self, cb, arg) >= 0)
        return 0;
    Warning_1408DDB70("Specified callback was not registered for button ID %d\n", buttonId);
    return -1;
}

} // extern "C"
