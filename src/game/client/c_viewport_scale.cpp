#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

namespace
{
struct ViewportSource
{
    struct Methods
    {
        void* reserved[0x1f8 / 8];
        void (*GetViewport)(ViewportSource*, int*, int*, int*, int*);
    }* methods;
};

struct ViewportDimension
{
    int value;
    int reserved;
};

extern "C" float g_ViewportX_14D433B40;
extern "C" float g_ViewportWidth_14D433B44;
extern "C" float g_ViewportY_14D433B48;
extern "C" float g_ViewportHeight_14D433B4C;
extern "C" float g_ViewportScale_14D433B50;
extern "C" float g_ViewportState_14D433B54;
extern "C" float g_ViewportFlags_14D433B6C;
extern "C" bool g_ViewportDirty_14D433B70;
}

// @decomp va=0x140759e60 symbol=UpdateClientViewport_140759E60 status=cleaned name=UpdateClientViewport subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientViewport_140759E60(ViewportDimension height, ViewportSource* source, float scale)
{
    int x, y, width;
    source->methods->GetViewport(source, &x, &y, &width, &height.value);
    const float widthValue = _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_castps_si128(
        _mm_move_ss(_mm_setzero_ps(), _mm_castsi128_ps(_mm_cvtsi32_si128(width))))));
    g_ViewportX_14D433B40 = 0;
    g_ViewportY_14D433B48 = 0;
    g_ViewportDirty_14D433B70 = true;
    g_ViewportState_14D433B54 = 0;
    g_ViewportFlags_14D433B6C = 0;
    g_ViewportScale_14D433B50 = scale;

    const float heightValue = _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_castps_si128(
        _mm_move_ss(_mm_setzero_ps(), _mm_castsi128_ps(_mm_cvtsi32_si128(height.value))))));
    g_ViewportWidth_14D433B44 = widthValue;
    g_ViewportHeight_14D433B4C = heightValue;
}
