// Evaluate the door angle as it decelerates and settles.
// @decomp-flags /fp:strict
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Door
{
    byte pad[0x1368];
    float startAngle;
    float startSpeed;
    float startTime;
};

FORCEINLINE float Sqrt(__m128 input)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(input));
}

FORCEINLINE float Distance(float speed, float deceleration, float elapsed)
{
    return (speed - deceleration * 0.5f * elapsed) * elapsed;
}
}

// @decomp va=0x140b7a630 symbol=EvaluateDoorMotion_140B7A630 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE float EvaluateDoorMotion_140B7A630(
    const Door* door, float time, float* speedOut, float* impactOut)
{
    if (impactOut)
    {
        *impactOut = 0.0f;
        *speedOut = 0.0f;
    }

    float speed = door->startSpeed;
    if (speed == 0.0f)
        return door->startAngle;

    float elapsed = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(time - door->startTime), _mm_setzero_ps()));
    float angle = door->startAngle;
    float target;
    float deceleration;
    if (speed > 0.0f)
    {
        if (angle > 0.0f)
            target = 1.658062816f;
        else
            target = 0.0f;
        deceleration = 0.4f;
    }
    else
    {
        if (angle > 0.0f)
            target = 0.0f;
        else
            target = -1.658062816f;
        deceleration = -0.4f;
    }

    float difference = target - angle;
    float twiceDeceleration = deceleration + deceleration;
    difference *= twiceDeceleration;
    float discriminant = speed * speed - difference;
    if (0.0f > discriminant)
        goto calculateStop;
    do
    {
        __m128 rootInput = _mm_set_ss(discriminant);
        if (speed > 0.0f)
            discriminant = speed - Sqrt(rootInput);
        else
            discriminant = Sqrt(rootInput) + speed;
        discriminant /= deceleration;
        float duration = discriminant;
        if (duration > elapsed)
        {
            if (speedOut)
                *speedOut = speed - deceleration * elapsed;
            return Distance(speed, deceleration, elapsed) + angle;
        }
        if (target == 0.0f)
            return 0.0f;
        if (impactOut)
            *impactOut = duration + door->startTime;

        elapsed -= duration;
        angle = target;
        float speedChange = duration * deceleration;
        difference = -target;
        deceleration = -deceleration;
        target = 0.0f;
        speed = (speed - speedChange) * -0.07f;
        discriminant = speed * speed - (deceleration + deceleration) * difference;
    } while (!(0.0f > discriminant));

calculateStop:
    float stopTime = speed / deceleration;
    if (stopTime > elapsed)
    {
        if (speedOut)
            *speedOut = speed - deceleration * elapsed;
        return Distance(speed, deceleration, elapsed) + angle;
    }
    return Distance(speed, deceleration, stopTime) + angle;
}
