// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <math.h>
#include <xmmintrin.h>

namespace
{
struct AngleSettings
{
    const byte* bytes;

    FORCEINLINE float Read(unsigned offset) const
    {
        return *reinterpret_cast<const __unaligned float*>(bytes + offset);
    }
};
extern "C" unsigned g_Start_1423858B0, g_End_142385FE0, g_Slow_142386578, g_Fast_1423863A0;
FORCEINLINE float PositiveAngle(float angle)
{
    angle = fmodf(angle, 360.0f);
    if (angle < 0.0f)
        angle += 360.0f;
    return angle;
}
}

// @decomp va=0x1408723c0 symbol=DampViewAngle_1408723C0 status=cleaned name=DampViewAngle subsys=client_entities
extern "C" DECOMP_NOINLINE void DampViewAngle_1408723C0(float speed, float angle, float velocity, float goal, float dt, AngleSettings fields, float* __restrict outAngle, float* __restrict outVelocity)
{
    angle = PositiveAngle(angle);
    goal = PositiveAngle(goal);
    float low = fields.Read(g_Start_1423858B0);
    float high = fields.Read(g_End_142385FE0);
    float slow = fields.Read(g_Slow_142386578);
    float fast = fields.Read(g_Fast_1423863A0);
    float time;
    if (low == high)
    {
        time = speed - high >= 0.0f ? fast : slow;
    }
    else
    {
        float fraction = (speed - low) / (high - low);
        fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps()), _mm_set_ss(1.0f)));
        time = (fast - slow) * fraction + slow;
    }
    float other = goal < 180.0f ? goal + 360.0f : goal - 360.0f;
    if (float(fabs(double(goal - angle))) > float(fabs(double(other - angle))))
        goal = other;
    float omega = 2.0f / time;
    float x = omega * dt;
    float decay = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
    float delta = angle - goal;
    float step = (delta * omega + velocity) * dt;
    velocity = (velocity - step * omega) * decay;
    float result = fmodf((step + delta) * decay + goal, 360.0f);
    if (result > 180.0f)
        result -= 360.0f;
    else if (result < -180.0f)
        result += 360.0f;
    *outAngle = result;
    *outVelocity = velocity;
}
