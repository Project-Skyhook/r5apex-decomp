// Client script VM-context identity checks (GetCurrentRoot vs global VM pointers).
#include "tier0/platform.h"

namespace AgW6mTlsVm
{

struct SqSharedState
{
    u8 pad00[0x4428];
    void* m_pErrorCb;
    u8 pad4430[0x08];
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x60];
    SqSharedState* m_pShared;
};

struct RootVM
{
    u8 pad00[0x38];
    s32 idx38;
};

extern "C"
{
    extern RootVM* g_pServerVM_14d4ea680;
    extern RootVM* g_pClientVM_14d4d9700;
    extern RootVM* g_pMainVM_14d4151f0;
    extern u32 g_MainThreadId_1641e443c;
    extern s32 g_VMThreadSlot_14d4ee8b8[];
    extern RootVM* g_VMThreadPtrs_14d4ee8b8[];
    extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

    void PushBool_141061CD0(SQVM*, u32);
    void HandleErr_141055B50(void*, SQVM*);
}

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM* vm = g_VMThreadPtrs_14d4ee8b8[(static_cast<u64>(isClient) << 9) + slot];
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
    SqSharedState* ss = vm->m_pShared;
    if (!ss->m_nError)
        return ret;
    HandleErr_141055B50(ss->m_pErrorCb, vm);
    return -1;
}

} // namespace AgW6mTlsVm

using namespace AgW6mTlsVm;

extern "C"
{

// @decomp va=0x1408f7c70 symbol=SQ_IsMainVM_1408F7C70 status=cleaned name=sub_1408f7c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_IsMainVM_1408F7C70(SQVM* vm)
{
    PushBool_141061CD0(vm, GetCurrentRoot() == g_pMainVM_14d4151f0);
    return Finish(vm, 1);
}

// @decomp va=0x1408f7d10 symbol=SQ_IsClientVM_1408F7D10 status=cleaned name=sub_1408f7d10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_IsClientVM_1408F7D10(SQVM* vm)
{
    PushBool_141061CD0(vm, GetCurrentRoot() == g_pClientVM_14d4d9700);
    return Finish(vm, 1);
}

} // extern "C"
