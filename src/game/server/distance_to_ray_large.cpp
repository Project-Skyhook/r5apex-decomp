// Server point-to-ray distance computation helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector operator-(const Vector& other) const
    {
        return {x - other.x, y - other.y, z - other.z};
    }

    FORCEINLINE float Dot(const Vector& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    FORCEINLINE float Length() const
    {
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Dot(*this))));
    }
};

extern "C" float g_epsilon_163FEA524;
}

// @decomp va=0x140d88ba0 symbol=DistanceToRay_140D88BA0 status=cleaned name=DistanceToRay subsys=server_and_world
extern "C" DECOMP_NOINLINE float DistanceToRay_140D88BA0(const Vector& point, const Vector& start, const Vector& end)
{
    Vector delta = point - start;
    Vector dir = end - start;
    float length = dir.Length();
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_epsilon_163FEA524)));
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;
    float along = dir.Dot(delta);
    if (along < 0.0f)
        return -delta.Length();
    if (along > length)
        return -(point - end).Length();

    Vector closest = {dir.x * along + start.x, dir.y * along + start.y, dir.z * along + start.z};
    return (point - closest).Length();
}
