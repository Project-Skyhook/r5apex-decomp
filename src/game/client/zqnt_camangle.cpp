#include <intrin.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

struct Vec3
{
    float x, y, z;

    FORCEINLINE void Copy(const Vec3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct Quat
{
    float x, y, z, w;
    FORCEINLINE bool CloseTo(const Quat& v) const
    {
        if ((float)fabs((double)(x - v.x)) > 0.001f) return false;
        if ((float)fabs((double)(y - v.y)) > 0.001f) return false;
        if ((float)fabs((double)(z - v.z)) > 0.001f) return false;
        return (float)fabs((double)(w - v.w)) <= 0.001f;
    }
};

struct CameraOrientation
{
    void **vtable;
    byte pad[0xA40];
    int easing, direction;
    float elapsed, duration;
    float start, delta;
    float fov, fraction;
    Vec3 to, from;
};

extern "C" void AngleQuaternion_14042EB10(const Vec3&, Quat&);
extern "C" void SetAbsAngles_14061ECA0(CameraOrientation*, const Vec3&);

// @decomp va=0x14068fe40 symbol=SetAngles_14068FE40 status=cleaned name=SetAngles subsys=client_entities
extern "C" void SetAngles_14068FE40(CameraOrientation *camera, const Vec3& angles, bool interpolate,
                                   int easing, float duration)
{
    if (interpolate)
    {
        Quat a, b;
        AngleQuaternion_14042EB10(camera->from, a);
        AngleQuaternion_14042EB10(angles, b);
        if (a.CloseTo(b) && camera->elapsed < camera->duration)
        {
            camera->direction = -1;
            return;
        }
        camera->fraction = 0.0f;
        using AnglesFn = const Vec3&(*)(CameraOrientation*);
        camera->from.Copy(reinterpret_cast<AnglesFn>(camera->vtable[9])(camera));
        camera->to.Copy(angles);
        camera->start = *reinterpret_cast<volatile float*>(&camera->fraction);
        camera->delta = _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(1.0f), _mm_load_ss(&camera->fraction)));
        camera->elapsed = 0.0f;
        camera->duration = duration;
        camera->direction = 1;
        camera->easing = easing;
    }
    else
    {
        SetAbsAngles_14061ECA0(camera, angles);
        camera->start = 1.0f;
        camera->delta = 0.0f;
        camera->elapsed = 0.0f;
        camera->duration = 0.0f;
        camera->easing = easing;
        camera->direction = 1;
    }
}
