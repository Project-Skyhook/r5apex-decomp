// Source Engine engine: CVRenderView::GetRenderSettings implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" float g_RenderDistance_14B37D97C;
extern "C" int g_RenderSetting_14B383380;
extern "C" volatile float g_RenderScale_141718568[3];

}

// @decomp va=0x140285f70 symbol=GetRenderSettings_140285F70 status=cleaned name=CVRenderView::GetRenderSettings subsys=engine_core
extern "C" DECOMP_NOINLINE void GetRenderSettings_140285F70(void*, float* scale, float* distance, int* setting)
{
    const float renderDistance = g_RenderDistance_14B37D97C;
    const int renderSetting = g_RenderSetting_14B383380;
    *distance = renderDistance;
    *setting = renderSetting;
    _ReadWriteBarrier();
    scale[0] = g_RenderScale_141718568[0];
    scale[1] = g_RenderScale_141718568[1];
    scale[2] = g_RenderScale_141718568[2];
}
