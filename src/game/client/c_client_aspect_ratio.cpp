// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>

namespace
{
struct Bounds
{
    byte reserved[0x78];
    float left, right;
    float bottom, top;
};

static FORCEINLINE float Abs(float value)
{
    return static_cast<float>(fabs(static_cast<double>(value)));
}
}

// @decomp va=0x1406cb630 symbol=GetAspectRatio_1406CB630 status=cleaned name=GetAspectRatio subsys=client_entities
extern "C" DECOMP_NOINLINE float GetAspectRatio_1406CB630(const Bounds* bounds)
{
    if (bounds)
    {
        float height = Abs(bounds->top - bounds->bottom);
        float width = Abs(bounds->right - bounds->left);
        if (width != 0.0f && height != 0.0f)
            return height / width;
    }
    return 1.0f;
}
