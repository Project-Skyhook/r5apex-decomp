#include "tier0/platform.h"

namespace ClientEntVfuncsC
{

extern "C" void* g_pVGui_14D40B3C0;
extern "C" s32 g_nVGuiPanel_14171F730;
extern "C" void Helper_140782370(void* pThis);
extern "C" void Warn_1408DDB70(const char* fmt, ...);

} // namespace ClientEntVfuncsC

using namespace ClientEntVfuncsC;

// @decomp va=0x1405cdeb0 symbol=ClientModeShared_ActivateInGameVGuiContext status=cleaned name=ClientModeShared::ActivateInGameVGuiContext subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_ActivateInGameVGuiContext(void* pThis, void* pPanel)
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

// @decomp va=0x140623180 symbol=ClientEnt_GetOriginOrVf40 status=cleaned name=ClientEnt::GetOriginOrVf40 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEnt_GetOriginOrVf40(u8* pThis)
{
    if (pThis[0x506])
        return pThis + 0x3bc;
    typedef void* (*Fn)(void*);
    return ((Fn)(*(void***)pThis)[0x40 / 8])(pThis);
}

// @decomp va=0x140623a10 symbol=ClientEnt_ClearDirtyAndUpdate status=cleaned name=ClientEnt::ClearDirtyAndUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_ClearDirtyAndUpdate(u8* pThis)
{
    pThis[0x98d] = 0;
    if (!pThis[0x98c])
        Helper_140782370(pThis);
}

// @decomp va=0x140619c70 symbol=ClientEnt_HasFlag31C status=cleaned name=ClientEnt::HasFlag31C subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_HasFlag31C(u8* pThis, u32 nFlag)
{
    if (nFlag > 0x20000u)
        Warn_1408DDB70("Invalid flag with value %i passed in", nFlag);
    return (*(u32*)(pThis + 0x31c) & nFlag) != 0;
}
