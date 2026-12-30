// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ClientRect
{
    long left, top, right, bottom;
};

struct KeyValuesSystem
{
    struct Methods
    {
        void* unused[8];
        void (*SetCondition)(KeyValuesSystem*, const char*, bool);
    }* methods;
};

extern "C" __declspec(dllimport) int __stdcall GetClientRect(void*, ClientRect*);
extern "C" __declspec(dllimport) int __stdcall IsIconic(void*);
extern "C" KeyValuesSystem g_KeySystem_141F105C0;
extern "C" void* g_MainWindow_1671FC580;
extern "C" void* g_ClientWindow_1671FC588;
extern "C" bool g_Minimized_1671FC590;
extern "C" u32 g_OverrideWidth_1671FC5B4;
extern "C" u32 g_OverrideHeight_1671FC5B8;
extern "C" u32 g_ViewWidth_14D3F7F50;
extern "C" u32 g_ViewHeight_14D3F7F54;
}

// @decomp va=0x140405710 symbol=UpdateAspectFlag_140405710 status=cleaned name=UpdateAspectFlag subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateAspectFlag_140405710()
{
    const bool iconic = IsIconic(g_MainWindow_1671FC580) != 0;
    u32 width, height;
    if (!g_Minimized_1671FC590 && !iconic)
    {
        if (g_OverrideWidth_1671FC5B4 && g_OverrideHeight_1671FC5B8)
        {
            width = g_OverrideWidth_1671FC5B4;
            height = g_OverrideHeight_1671FC5B8;
            g_ViewWidth_14D3F7F50 = width;
            g_ViewHeight_14D3F7F54 = height;
        }
        else
        {
            ClientRect rect;
            GetClientRect(g_ClientWindow_1671FC588, &rect);
            width = rect.right - rect.left;
            height = rect.bottom - rect.top;
            g_ViewHeight_14D3F7F54 = height;
            g_ViewWidth_14D3F7F50 = width;
        }
    }
    else
    {
        height = g_ViewHeight_14D3F7F54;
        width = g_ViewWidth_14D3F7F50;
    }
    const float aspect = float(width) / float(height);
    auto& keys = g_KeySystem_141F105C0;
    keys.methods->SetCondition(&keys, "WIDESCREEN_16_9", aspect > 1.77f);
}
