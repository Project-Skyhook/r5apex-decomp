#include "tier0/platform.h"

namespace W14CA1_Batch4
{

extern "C" void* g_pVGui_14D40B3C0;
extern "C" s32 g_nVGuiPanel_14171F730;
extern "C" void Helper_140782370(void* pThis);
extern "C" void Warn_1408DDB70(const char* fmt, ...);

} // namespace W14CA1_Batch4

using namespace W14CA1_Batch4;

// @decomp va=0x1405cdeb0 symbol=ClientModeShared_ActivateInGameVGuiContext_1405CDEB0 status=matched name=ClientModeShared::ActivateInGameVGuiContext subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_ActivateInGameVGuiContext_1405CDEB0(void* pThis, void* pPanel)
{
    typedef void* (*Fn0)(void*);
    typedef void (*FnE0)(void*, s32, void*);
    typedef void (*FnE8)(void*, s32);
    void* pVGui = g_pVGui_14D40B3C0;
    void** vtbl = *(void***)pVGui;
    void* pVal = ((Fn0)(*(void***)pPanel)[0])(pPanel);
    ((FnE0)vtbl[0xe0 / 8])(pVGui, g_nVGuiPanel_14171F730, pVal);
    ((FnE8)(*(void***)g_pVGui_14D40B3C0)[0xe8 / 8])(g_pVGui_14D40B3C0, g_nVGuiPanel_14171F730);
}

// @decomp va=0x140623180 symbol=shared_vfunc_623180_140623180 status=matched name=shared_vfunc_623180 subsys=client_entities
extern "C" DECOMP_NOINLINE void* shared_vfunc_623180_140623180(u8* pThis)
{
    if (pThis[0x506])
        return pThis + 0x3bc;
    typedef void* (*Fn)(void*);
    return ((Fn)(*(void***)pThis)[0x40 / 8])(pThis);
}

// @decomp va=0x140623a10 symbol=sub_140623a10 status=matched name=sub_140623a10 subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_140623a10(u8* pThis)
{
    pThis[0x98d] = 0;
    if (!pThis[0x98c])
        Helper_140782370(pThis);
}

// @decomp va=0x140619c70 symbol=sub_140619c70 status=matched name=sub_140619c70 subsys=client_entities
extern "C" DECOMP_NOINLINE bool sub_140619c70(u8* pThis, u32 nFlag)
{
    if (nFlag > 0x20000u)
        Warn_1408DDB70("Invalid flag with value %i passed in", nFlag);
    return (*(u32*)(pThis + 0x31c) & nFlag) != 0;
}
