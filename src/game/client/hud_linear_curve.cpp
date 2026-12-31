// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

using CurveVec = CUtlVector<Vector2D>;

// @decomp va=0x1409a5fd0 size=194 status=cleaned symbol=Hud_EvalLinearCurve name=Hud_EvalLinearCurve subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float Hud_EvalLinearCurve(float t, CurveVec* vec)
{
    const s32 count = vec->Count();
    if (count > 1)
    {
        for (s32 i = 1; i < count; ++i)
        {
            const Vector2D& cur = (*vec)[i];
            const Vector2D& prev = (*vec)[i - 1];
            const float cx = cur.x;
            if (!(cx >= t))
                continue;
            const float px = prev.x;
            if (t >= px)
            {
                const float y1 = cur.y;
                const float y0 = prev.y;
                float result = y1;
                if (px == cx)
                {
                    if (!(t - cx >= 0.f))
                        result = y0;
                }
                else
                {
                    result = (y1 - y0) * (t - px);
                    result /= cx - px;
                    result += y0;
                }
                return result;
            }
        }
        return 0.0f;
    }
    if (count == 1)
    {
        const Vector2D& pt = (*vec)[0];
        if (pt.x == 0.0f)
            return pt.y;
        if (pt.x >= t)
            return (pt.y - 0.0f) * (t - 0.0f) / (pt.x - 0.0f) + 0.0f;
    }
    return 0.0f;
}
