// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace W13Rend2MatrixQuat
{

struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };

// @decomp va=0x14042e560 symbol=QuaternionVectors_14042E560 status=matched name=sub_14042e560 subsys=rendering
extern "C" void QuaternionVectors_14042E560(const Quaternion& q, Vector* pForward, Vector* pRight, Vector* pUp)
{
    pForward->x = (float)(1.0 - 2.0 * q.y * q.y - 2.0 * q.z * q.z);
    pForward->y = (float)(2.0 * q.x * q.y + 2.0 * q.w * q.z);
    pForward->z = (float)(2.0 * q.x * q.z - 2.0 * q.w * q.y);

    pRight->x = -(2.0f * q.x * q.y - 2.0f * q.w * q.z);
    pRight->y = -(1.0f - 2.0f * q.x * q.x - 2.0f * q.z * q.z);
    pRight->z = -(2.0f * q.y * q.z + 2.0f * q.w * q.x);

    pUp->x = 2.0f * q.x * q.z + 2.0f * q.w * q.y;
    pUp->y = 2.0f * q.y * q.z - 2.0f * q.w * q.x;
    pUp->z = 1.0f - 2.0f * q.x * q.x - 2.0f * q.y * q.y;
}

// @decomp va=0x14042d7f0 symbol=QuaternionAlign_14042D7F0 status=matched name=sub_14042d7f0 subsys=rendering
extern "C" void QuaternionAlign_14042D7F0(const float* p, const float* q, float* qt)
{
    float a = 0.0f;
    float b = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        a += (p[i] - q[i]) * (p[i] - q[i]);
        b += (p[i] + q[i]) * (p[i] + q[i]);
    }

    if (a > b)
    {
        for (int i = 0; i < 4; ++i)
            qt[i] = -q[i];
    }
    else if (qt != q)
    {
        for (int i = 0; i < 4; ++i)
            qt[i] = q[i];
    }
}

} // namespace W13Rend2MatrixQuat
