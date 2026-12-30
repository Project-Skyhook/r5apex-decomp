#include "tier0/platform.h"

namespace
{
struct DisplayObject
{
    void** methods;
};
extern "C" DisplayObject* g_DisplayAdapter_163F0EA30;
extern "C" DisplayObject* g_pSwapChain_1671FC598;
extern "C" bool g_IsFullscreen_1671FC5B0;
extern "C" float g_DefaultGamma_14C1DB084;
extern "C" void Gamma_140403F20(float);
}

// @decomp va=0x140406130 symbol=SetFullscreenDisplay_140406130 status=cleaned name=SetFullscreenDisplay subsys=rendering
extern "C" DECOMP_NOINLINE void SetFullscreenDisplay_140406130(bool enabled)
{
    DisplayObject* requestedOutput;
    if (enabled)
    {
        DisplayObject* output = nullptr;
        auto* adapter = g_DisplayAdapter_163F0EA30;
        const long status = reinterpret_cast<long (*)(DisplayObject*, u32, DisplayObject**)>(adapter->methods[0x38 / 8])(adapter, 0, &output);
        requestedOutput = status == static_cast<long>(0x887a0002) ? nullptr : output;
    }
    else
        requestedOutput = nullptr;

    auto* swapChain = g_pSwapChain_1671FC598;
    reinterpret_cast<void (*)(DisplayObject*, int, DisplayObject*)>(swapChain->methods[0x50 / 8])(swapChain, enabled, requestedOutput);
    if (!enabled)
        return;

    int isFullscreen = 0;
    swapChain = g_pSwapChain_1671FC598;
    reinterpret_cast<void (*)(DisplayObject*, int*, DisplayObject**)>(swapChain->methods[0x58 / 8])(swapChain, &isFullscreen, nullptr);
    if (isFullscreen != 1)
    {
        g_IsFullscreen_1671FC5B0 = false;
        return;
    }

    u64 desc[9]{};
    swapChain = g_pSwapChain_1671FC598;
    reinterpret_cast<void (*)(DisplayObject*, u64*)>(swapChain->methods[0x60 / 8])(swapChain, desc);
    Gamma_140403F20(g_DefaultGamma_14C1DB084);
}
