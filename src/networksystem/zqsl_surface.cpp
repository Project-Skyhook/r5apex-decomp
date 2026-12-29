#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Surface
{
    u16 width, height;
    unsigned flags, format;
    byte reserved[0x178 - 12];
};
struct TexelBounds
{
    float left, top, right, bottom;
};

extern "C" {
extern int g_Refresh_14D40629C;
extern int (*g_Width_14C119B10)(int);
extern int (*g_Height_14C119B18)(int);
extern int (*g_Format_14C119B20)(int);
extern int (*g_OutputWidth_14C119B30)();
extern int (*g_OutputHeight_14C119B38)();
extern int (*g_OutputFormat_14C119B40)();
extern int (*g_Create_14C119A88)(int, int, TexelBounds*, int, u16);
extern void (*g_Free_14C119A98)(int);
extern Surface g_Surfaces_1670F3D90[10];
extern Surface g_Output_1670F4D40;
extern TexelBounds g_Bounds_1670F59A0;
extern TexelBounds g_OutputBounds_1670F58D0;
extern int g_Handle_14171A4E0, g_OutputHandle_14171A4B4;
}

static FORCEINLINE void Update(TexelBounds& bounds, int& handle, u16 width, u16 height)
{
    const float x = width ? 1.0f / width : 0.0f;
    bounds.left = x;
    bounds.right = 1.0f - x;
    const float y = height ? 1.0f / height : 0.0f;
    bounds.top = y;
    bounds.bottom = 1.0f - y;
    if (handle != -1)
        g_Free_14C119A98(handle);
    handle = g_Create_14C119A88(16, 1, &bounds, 0, 16);
}
}

// @decomp va=0x1402fdf80 symbol=RefreshSurfaceSizes_1402FDF80 status=cleaned name=RefreshSurfaceSizes subsys=network
extern "C" DECOMP_NOINLINE void RefreshSurfaceSizes_1402FDF80()
{
    if (g_Refresh_14D40629C != 1)
        return;

    const u16 width = g_Width_14C119B10(0);
    const u16 height = g_Height_14C119B18(0);
    const u16 format = g_Format_14C119B20(0);
    if (g_Surfaces_1670F3D90[0].width != width || g_Surfaces_1670F3D90[0].height != height)
    {
        for (unsigned i = 0; i < _mm_cvtsi128_si32(_mm_cvtsi32_si128(10)); ++i)
        {
            auto* widthPtr = &g_Surfaces_1670F3D90[i].width;
            auto* heightPtr = &g_Surfaces_1670F3D90[i].height;
            auto* formatPtr = &g_Surfaces_1670F3D90[i].format;
            *widthPtr = width;
            *heightPtr = height;
            *formatPtr = format;
        }
        const u16 w = u16(*reinterpret_cast<const volatile __unaligned u64*>(&g_Surfaces_1670F3D90[0].width));
        const float x = w ? 1.0f / w : 0.0f;
        g_Bounds_1670F59A0.left = x;
        g_Bounds_1670F59A0.right = 1.0f - x;
        const u16 h = u16(*reinterpret_cast<const volatile __unaligned u64*>(&g_Surfaces_1670F3D90[0].height));
        const float y = h ? 1.0f / h : 0.0f;
        g_Bounds_1670F59A0.top = y;
        g_Bounds_1670F59A0.bottom = 1.0f - y;
        if (g_Handle_14171A4E0 != -1)
            g_Free_14C119A98(g_Handle_14171A4E0);
        g_Handle_14171A4E0 = g_Create_14C119A88(16, 1, &g_Bounds_1670F59A0, 0, 16);
    }

    const u16 outWidth = g_OutputWidth_14C119B30();
    const u16 outHeight = g_OutputHeight_14C119B38();
    const u16 outFormat = g_OutputFormat_14C119B40();
    if (g_Output_1670F4D40.width != outWidth || g_Output_1670F4D40.height != outHeight)
    {
        g_Output_1670F4D40.width = outWidth;
        g_Output_1670F4D40.height = outHeight;
        g_Output_1670F4D40.format = outFormat;
        Update(g_OutputBounds_1670F58D0, g_OutputHandle_14171A4B4, outWidth, outHeight);
    }
    g_Refresh_14D40629C = 0;
}

