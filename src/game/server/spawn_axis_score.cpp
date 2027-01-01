// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>
namespace SpawnAxis
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector operator-(const Vector& rhs) const
    {
        Vector result;
        result.x = x - rhs.x;
        result.y = y - rhs.y;
        result.z = z - rhs.z;
        return result;
    }
    FORCEINLINE float Dot(const Vector& rhs) const
    {
        return y * rhs.y + x * rhs.x + z * rhs.z;
    }
};
struct SpawnPoint
{
    byte pad[0x554];
    Vector origin;
    float pitch;
    float yaw;
};
struct SpawnInfo
{
    Vector origin, forward, right, facing;
    float radius;
};
extern "C" SpawnInfo info_165C56A70;
extern "C" float Remap_140C5BD80(float, float, float, float, float);
extern "C" void SinCos_1403184D0(float, float*, float*);
static FORCEINLINE float RemapClamped(float input, float a, float b, float low, float high)
{
    if (a == b)
        return input - b >= 0 ? high : low;
    float ratio = (input - a) / (b - a);
    float value = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(ratio), _mm_set_ss(0.0f)));
    float t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(value), _mm_set_ss(1.0f)));
    return low + (high - low) * t;
}
}
using namespace SpawnAxis;
// @decomp va=0x140e18960 symbol=RateSpawnOnAxis_140E18960 status=cleaned name=RateSpawnOnAxis subsys=server_and_world
extern "C" DECOMP_NOINLINE float RateSpawnOnAxis_140E18960(SpawnPoint* spawn)
{
    const Vector& origin = spawn->origin;
    const auto& info = info_165C56A70;
    Vector delta;
    delta.x = origin.x - info.origin.x;
    delta.y = origin.y - info.origin.y;
    delta.z = origin.z - info.origin.z;
    float height = fabsf(delta.z);
    float forward = delta.Dot(info.forward);
    float side = fabsf(delta.Dot(info.right));
    float score = Remap_140C5BD80(forward, 0, 1536, 0, 1);
    if (forward > 0.0f)
    {
        if (score > 1)
            score = Remap_140C5BD80(score, 1, 3, 1, 0);
        score += score;
    }
    else if (score < 0)
        score = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(score), _mm_set_ss(-4.0f)));
    score -= RemapClamped(side, info.radius, info.radius + 1536, 0, 3);
    score -= RemapClamped(height, 320, 640, 0, 1);
    Vector facing;
    facing.z = 0;
    SinCos_1403184D0(spawn->yaw * 0.017453292f, &facing.y, &facing.x);
    float penalty = (origin - info.facing).Dot(facing) > 0 ? -2.0f : 0.0f;
    return score + penalty;
}
