// Depth/projection scale factor calculation from projection matrix entries.
// @decomp-flags /GA /fp:precise
// @decomp-remove-flag /fp:fast

#include "tier0/platform.h"

namespace ProjectionMath
{

// Computes a depth/projection scale factor from matrix elements [10], [11], and [15] (handling ortho vs perspective).
// @decomp va=0x140433190 symbol=MatrixProjScale_140433190 status=cleaned name=MatrixProjScale subsys=rendering
extern "C" float MatrixProjScale_140433190(const float* m)
{
    bool isOrtho = (m[15] == 1.0f);
    float b = m[11];
    float a = m[10];
    if (isOrtho)
        return b / a;
    if (b < 0.0f)
    {
        if (a == -1.0f)
            return -b;
        return b / a;
    }
    if (a == 0.0f)
        return b;
    return b / (a + 1.0f);
}

} // namespace ProjectionMath
