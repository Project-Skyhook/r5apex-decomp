// @decomp-flags /GA
#include "tier0/platform.h"

namespace GammaRampLoad
{

extern "C"
{
extern s32 (__fastcall* g_GetDeviceGammaRamp_1412961f0)(void* hDC, void* pRamp);
extern float g_GammaRamp_1671fb970[3][256];
extern float g_Inv65535_1415bb250;
extern float g_Inv255_1415bb2d4;
}

} // namespace GammaRampLoad

using namespace GammaRampLoad;

// Reads the device gamma ramp normalized by 1/65535, or initializes a linear 0..1 ramp if unavailable.
// @decomp va=0x140403c30 symbol=LoadGammaRamp_140403C30 status=cleaned name=LoadGammaRamp subsys=rendering
extern "C" DECOMP_NOINLINE s32 LoadGammaRamp_140403C30(void* self, void* hDC)
{
    (void)self;
    u16 ramp[3][256];
    if (g_GetDeviceGammaRamp_1412961f0(hDC, ramp))
    {
        float inv = g_Inv65535_1415bb250;
        for (u32 i = 0; i < 256; ++i)
        {
            g_GammaRamp_1671fb970[0][i] = (float)ramp[0][i] * inv;
            g_GammaRamp_1671fb970[1][i] = (float)ramp[1][i] * inv;
            g_GammaRamp_1671fb970[2][i] = (float)ramp[2][i] * inv;
        }
    }
    else
    {
        float inv = g_Inv255_1415bb2d4;
        for (u32 i = 0; i < 256; ++i)
        {
            float v = (float)i * inv;
            g_GammaRamp_1671fb970[0][i] = v;
            g_GammaRamp_1671fb970[1][i] = v;
            g_GammaRamp_1671fb970[2][i] = v;
        }
    }
    return 0;
}
