#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
using Pair = float[2];

extern "C" const char* ParseTransformColumn_1403DBFF0(const char*, const char*, int, float*, unsigned);
extern "C" float Sin_141203360(float);
extern "C" float Cos_141200FF0(float);
}

// @decomp va=0x1403dc270 symbol=ParseTextureTransform_1403DC270 status=cleaned name=ParseTextureTransform subsys=rendering
extern "C" DECOMP_NOINLINE bool ParseTextureTransform_1403DC270(const char* input, float* matrix)
{
    Pair endpoints[2];
    Pair& center = endpoints[0];
    Pair scale;
    float degrees;
    Pair& translation = endpoints[1];
    input = ParseTransformColumn_1403DBFF0(input, "center", 6, center, 2);
    if (!PointerOps::ThroughCarry(input))
        return false;
    input = ParseTransformColumn_1403DBFF0(input, "scale", 5, scale, 2);
    if (!input)
        return false;
    input = ParseTransformColumn_1403DBFF0(input, "rotate", 6, &degrees, 1);
    if (!input)
        return false;
    input = ParseTransformColumn_1403DBFF0(input, "translate", 9, translation, 2);
    if (!input || *input)
        return false;

    const float radians = degrees * 0.0174532924f;
    const float sinAngle = Sin_141203360(radians);
    const float cosAngle = Cos_141200FF0(radians);

    matrix[0] = scale[0] * cosAngle;
    matrix[1] = -(scale[1] * sinAngle);
    matrix[2] = 0;
    matrix[3] = (center[0] + translation[0]) - (center[0] * scale[0]) * cosAngle + (center[1] * scale[1]) * sinAngle;
    matrix[4] = scale[0] * sinAngle;
    matrix[5] = scale[1] * cosAngle;
    matrix[6] = 0;
    matrix[7] = (translation[1] + center[1]) - (center[0] * scale[0]) * sinAngle - (center[1] * scale[1]) * cosAngle;
    matrix[8] = 0;
    matrix[9] = 0;
    matrix[10] = 1;
    matrix[11] = 0;
    matrix[12] = 0;
    matrix[13] = 0;
    matrix[14] = 0;
    matrix[15] = 1;
    return true;
}
