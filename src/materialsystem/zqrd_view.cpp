// Rendering: CMatRenderContext setter for view origin, basis, and projection.
// @decomp-ltcg
#include "tier0/platform.h"

struct RenderVector
{
    float x;
    float y;
    float z;
};
extern "C" RenderVector g_ViewOrigin;
extern "C" RenderVector g_ViewForward;
extern "C" RenderVector g_ViewUp;
extern "C" float g_ViewProjection;
extern "C" u32 g_ViewDirtyFlags;
// @decomp va=0x1403d2100 symbol=SetRenderView_1403D2100 status=cleaned name=CMatRenderContext::SetRenderView subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderView_1403D2100(void*, const RenderVector* origin, const RenderVector* forward, const RenderVector* up, float projection)
{
    g_ViewDirtyFlags |= 4;
    g_ViewOrigin = *origin;
    g_ViewForward = *forward;
    g_ViewUp = *up;
    g_ViewProjection = projection;
}
