// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

// @decomp va=0x1402b38d0 symbol=Chroma_SplitSweep status=cleaned name=Chroma::SplitSweep subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_SplitSweep(const Vector2D* point, float time)
{
    float progress = time * 1.4f - 0.2f;
    if (point->y < 2.0f || point->y > 4.0f)
        return point->x > 25.0f - progress * 25.0f ? 1.0f : 0.0f;
    if (point->y > 2.0f && point->y < 4.0f)
        return point->x < progress * 25.0f ? 1.0f : 0.0f;
    return 0.0f;
}

// @decomp va=0x1402b3940 symbol=Chroma_VerticalSweep status=cleaned name=Chroma::VerticalSweep subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_VerticalSweep(const Vector2D* point, float time)
{
    return point->y < 8.0f - time * 10.0f ? 0.0f : 1.0f;
}

// @decomp va=0x1402b3970 symbol=Chroma_VerticalGap status=cleaned name=Chroma::VerticalGap subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_VerticalGap(const Vector2D* point, float time)
{
    float edge = 8.0f - time * 16.0f;
    if (point->y < edge)
        return 0.0f;
    edge += 3.0f;
    if (point->y < edge)
        return 1.0f;
    edge += 3.0f;
    if (point->y < edge)
        return 0.0f;
    return 1.0f;
}

// @decomp va=0x1402b39c0 symbol=Chroma_HorizontalFade status=cleaned name=Chroma::HorizontalFade subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_HorizontalFade(const Vector2D* point, float time)
{
    float edge = time * 27.0f - 1.0f - 3.0f;
    float alpha = 1.0f - (point->x - edge) / 3.0f;
    return _mm_cvtss_f32(_mm_min_ss(
        _mm_max_ss(_mm_set_ss(alpha), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// @decomp va=0x1402b3a80 symbol=Chroma_VerticalBand status=cleaned name=Chroma::VerticalBand subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_VerticalBand(const Vector2D* point, float time)
{
    float edge = 8.0f - time * 14.0f;
    if (point->y < edge || point->y > edge + 4.0f)
        return 0.0f;
    return 1.0f;
}

// @decomp va=0x1402b3ac0 symbol=Chroma_TwoBands status=cleaned name=Chroma::TwoBands subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_TwoBands(const Vector2D* point, float time)
{
    float edge = 8.0f - time * 21.0f;
    if (point->y < edge)
        return 0.0f;
    edge += 4.0f;
    if (point->y < edge)
        return 1.0f;
    edge += 4.0f;
    if (point->y < edge)
        return 0.0f;
    edge += 3.0f;
    if (point->y < edge)
        return 1.0f;
    return 0.0f;
}

// @decomp va=0x1402b3b20 symbol=Chroma_ThreeBands status=cleaned name=Chroma::ThreeBands subsys=engine_core
extern "C" DECOMP_NOINLINE float Chroma_ThreeBands(const Vector2D* point, float time)
{
    float edge = 8.0f - time * 27.0f;
    if (point->y < edge)
        return 0.0f;
    edge += 4.0f;
    if (point->y < edge)
        return 1.0f;
    edge += 4.0f;
    if (point->y < edge)
        return 0.0f;
    edge += 3.0f;
    if (point->y < edge)
        return 1.0f;
    edge += 4.0f;
    if (point->y < edge)
        return 0.0f;
    edge += 2.0f;
    if (point->y < edge)
        return 1.0f;
    return 0.0f;
}
