// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Globals
{
    byte pad[0x30];
    float interval;
};
extern "C" Globals *g_Globals_14171F448, *g_Globals_14D4EC368;
extern "C" float g_MinLength_163FEA524;
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
static FORCEINLINE float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    FORCEINLINE Vector operator-(const Vector& v) const
    {
        return {x - v.x, y - v.y, z - v.z};
    }
    FORCEINLINE Vector operator+(const Vector& v) const
    {
        return {x + v.x, y + v.y, z + v.z};
    }
    FORCEINLINE Vector operator*(float scale) const
    {
        return {x * scale, y * scale, z * scale};
    }
    FORCEINLINE Vector operator-() const
    {
        return {-x, -y, -z};
    }
    FORCEINLINE float Dot(const Vector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
    FORCEINLINE float Length() const
    {
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Dot(*this))));
    }
    FORCEINLINE Vector Unit() const
    {
        return *this * (1.f / Max(Length(), g_MinLength_163FEA524));
    }
};
static FORCEINLINE float Length(const Vector* points, const float* lengths, int i)
{
    // Negative entries mark segments whose length must be computed from their endpoints.
    float value = lengths[i - 1];
    return value >= 0.f ? value : (points[i] - points[i - 1]).Length();
}
static FORCEINLINE float Total(const Vector* points, const float* lengths, int count)
{
    float total = 0.f;
    for (int i = 1; i < count; ++i)
        total += Length(points, lengths, i);
    return total;
}
static FORCEINLINE Vector Interpolate(float factor, const Vector& b, const Vector& a)
{
    return a + (b - a) * factor;
}
static FORCEINLINE Vector Sample(const Vector* points, const float* lengths, int count, float distance,
                                 int* left, int* right)
{
    for (int i = 1; i < count; ++i)
    {
        const Vector* pair = points + i - 1;
        float length = Length(pair, lengths + (i - 1), 1);
        if (length >= distance)
        {
            if (left)
                *left = i - 1;
            if (right)
                *right = i;
            if (length > 0.f)
                return Interpolate(distance / length, pair[1], pair[0]);
            return pair[0];
        }
        distance -= length;
    }
    if (left)
        *left = count - 2;
    if (right)
        *right = count - 1;
    return points[count - 1];
}
} // namespace
static FORCEINLINE float DotSq(float vx, float vy, float vz)
{
    float x = vx * vx;
    float y = vy * vy;
    float z = vz * vz;
    return x + y + z;
}
static FORCEINLINE Vector Velocity(Vector direction, bool reverse, float speed)
{
    float scale =
        1.f / Max(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(DotSq(direction.x, direction.y, direction.z)))),
                  g_MinLength_163FEA524);
    direction.x *= scale;
    direction.y *= scale;
    direction.z *= scale;
    if (reverse)
        direction = -direction;
    direction = direction * speed;
    return direction;
}

// @decomp va=0x140a0d980 symbol=Travel_140A0D980 status=matched name=ZiplineTravelServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Travel_140A0D980(bool reverse, bool shortStop, float acceleration,
                                                 float maxSpeed, const Vector* points, const float* lengths,
                                                 int count, float fraction, const Vector* velocity,
                                                 Vector* __restrict positionOut, Vector* velocityOut,
                                                 float* fractionOut)
{
    constexpr bool client = false;
    float total = Total(points, lengths, count);
    int first, second;
    Sample(points, lengths, count, total * fraction, &first, &second);
    // Short forward rides stop 30 units before the final point.
    float target = reverse ? 0.f : shortStop ? Max(0.f, total - 30.f) / total : 1.f;
    Vector axis = (points[second] - points[first]).Unit();
    if (fraction > target)
        axis = -axis;
    float speed = Max(.01f, axis.Dot(*velocity));
    float interval = (client ? g_Globals_14D4EC368 : g_Globals_14171F448)->interval;
    speed = Min(maxSpeed, speed + interval * acceleration);
    float step = interval * speed / total;
    float next = fraction > target ? Max(target, fraction - step) : Min(target, step + fraction);
    *positionOut = Sample(points, lengths, count, Total(points, lengths, count) * next, &first, &second);
    *velocityOut = Velocity(points[second] - points[first], reverse, speed);
    *fractionOut = next;
}
// @decomp va=0x140fd0bc0 symbol=Travel_140FD0BC0 status=matched name=ZiplineTravelClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Travel_140FD0BC0(bool reverse, bool shortStop, float acceleration,
                                                 float maxSpeed, const Vector* points, const float* lengths,
                                                 int count, float fraction, const Vector* velocity,
                                                 Vector* __restrict positionOut, Vector* velocityOut,
                                                 float* fractionOut)
{
    constexpr bool client = true;
    float total = Total(points, lengths, count);
    int first, second;
    Sample(points, lengths, count, total * fraction, &first, &second);
    // Short forward rides stop 30 units before the final point.
    float target = reverse ? 0.f : shortStop ? Max(0.f, total - 30.f) / total : 1.f;
    Vector axis = (points[second] - points[first]).Unit();
    if (fraction > target)
        axis = -axis;
    float speed = Max(.01f, axis.Dot(*velocity));
    float interval = (client ? g_Globals_14D4EC368 : g_Globals_14171F448)->interval;
    speed = Min(maxSpeed, speed + interval * acceleration);
    float step = interval * speed / total;
    float next = fraction > target ? Max(target, fraction - step) : Min(target, step + fraction);
    *positionOut = Sample(points, lengths, count, Total(points, lengths, count) * next, &first, &second);
    *velocityOut = Velocity(points[second] - points[first], reverse, speed);
    *fractionOut = next;
}