#include "tier0/platform.h"

extern "C" void sub_140C1BFC0(void* matrix);

// @decomp va=0x140c1c240 symbol=VectorRotate_140C1C240 status=cleaned name=sub_140c1c240 subsys=server_and_world
extern "C" DECOMP_NOINLINE float* VectorRotate_140C1C240(float* out, float* matrix, const float* input)
{
    sub_140C1BFC0(matrix);
    out[0] = (matrix[1309] * input[1] + matrix[1308] * input[0]) + matrix[1310] * input[2];
    out[1] = (matrix[1313] * input[1] + matrix[1312] * input[0]) + matrix[1314] * input[2];
    out[2] = (matrix[1317] * input[1] + matrix[1316] * input[0]) + matrix[1318] * input[2];
    return out;
}
