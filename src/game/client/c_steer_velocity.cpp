// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <xmmintrin.h>

namespace
{
struct GlobalVars
{
    byte pad00[0x30];
    float m_flFrameTime;
};

extern "C" GlobalVars* g_pGlobals_14171F448;
extern "C" const float g_FlEps_163FEA524;
}

// @decomp va=0x14085fb70 symbol=Clamp2DSteerVelocity_14085FB70 status=cleaned name=Clamp2DSteerVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE void Clamp2DSteerVelocity_14085FB70(
    Vector* outVel,
    float maxSpeed,
    const Vector2D* stick,
    float deadzone,
    float outerRadius,
    float accelRate,
    float decelRate)
{
    float dirX = -stick->y;
    float dirY = stick->x;
    float dirZ = 0.0f;
    float lenSq = dirY * dirY + dirX * dirX + dirZ * dirZ;
    Vector wish;
    if (lenSq >= outerRadius * outerRadius)
    {
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lenSq)));
        float invLen = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_load_ss(&g_FlEps_163FEA524)));
        wish.x = dirX * invLen;
        wish.y = dirY * invLen;
        wish.z = dirZ * invLen;
    }
    else if (lenSq <= deadzone * deadzone)
    {
        wish.x = 0.0f;
        wish.y = 0.0f;
        wish.z = 0.0f;
    }
    else
    {
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lenSq)));
        float scale = ((len - deadzone) / (outerRadius - deadzone)) / len;
        wish.x = dirX * scale;
        wish.y = dirY * scale;
        wish.z = dirZ * scale;
    }

    float dt = g_pGlobals_14171F448->m_flFrameTime;
    float wishX = wish.x * maxSpeed;
    float wishY = wish.y * maxSpeed;
    float wishZ = wish.z * maxSpeed;

    float dx = wishX - outVel->x;
    float dy = wishY - outVel->y;
    float dz = wishZ - outVel->z;
    float wishSq = wishX * wishX + wishY * wishY + wishZ * wishZ;
    float curSq = outVel->y * outVel->y + outVel->x * outVel->x + outVel->z * outVel->z;
    float rate = (wishSq > curSq) ? accelRate : decelRate;
    float maxDelta = rate * dt;
    float deltaSq = dx * dx;
    deltaSq += dy * dy;
    deltaSq += dz * dz;
    if (deltaSq > maxDelta * maxDelta)
    {
        float deltaLen = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(deltaSq)));
        float s = maxDelta / deltaLen;
        outVel->x = outVel->x + dx * s;
        outVel->y = outVel->y + dy * s;
        outVel->z = outVel->z + dz * s;
    }
    else
    {
        outVel->x = wishX;
        outVel->y = wishY;
        outVel->z = wishZ;
    }
}
