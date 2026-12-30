// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

static FORCEINLINE float Root(float x)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

extern "C" float CopySign_1411B2860(float, float);

// @decomp va=0x140f78fa0 symbol=Normalize3_140F78FA0 status=cleaned name=sub_140f78fa0 subsys=particles
extern "C" DECOMP_NOINLINE void Normalize3_140F78FA0(float* v)
{
    float xValue = v[0];
    float yValue = v[1];
    float zValue = v[2];
    float x = float(fabs(double(xValue)));
    float y = float(fabs(double(yValue)));
    float z = float(fabs(double(zValue)));
    if (y > x)
    {
        if (z > y)
            goto dominantZ;
        float a = xValue / y;
        float b = zValue / y;
        float scale = 1.0f / Root(a * a + b * b + 1.0f);
        v[0] = a * scale;
        v[1] = CopySign_1411B2860(scale, yValue);
        v[2] = b * scale;
    }
    else if (z > x)
    {
dominantZ:
        float a = xValue / z;
        float b = yValue / z;
        float scale = 1.0f / Root(a * a + b * b + 1.0f);
        v[0] = a * scale;
        v[1] = b * scale;
        v[2] = CopySign_1411B2860(scale, zValue);
    }
    else if (x <= 0.0f)
    {
        v[0] = 1.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
    }
    else
    {
        float a = yValue / x;
        float b = zValue / x;
        float scale = 1.0f / Root(a * a + b * b + 1.0f);
        v[0] = CopySign_1411B2860(scale, xValue);
        v[1] = a * scale;
        v[2] = b * scale;
    }
}
