// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: SetOrigin.
// ---------------------------------------------------------------------------

struct Vec3
{
    float x, y, z;

    FORCEINLINE bool CloseTo(const Vec3& v) const
    {
        if ((float)fabs((double)(x - v.x)) > 0.001f) return false;
        if ((float)fabs((double)(y - v.y)) > 0.001f) return false;
        return (float)fabs((double)(z - v.z)) <= 0.001f;
    }

    FORCEINLINE void Copy(const Vec3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct CameraPosition
{
    void *vtable[1];
    byte pad[0xA00];
    int easing, direction;
    float elapsed, duration;
    Vec3 start, delta;

    FORCEINLINE void Begin(const Vec3& from, const Vec3& to, float seconds)
    {
        start.Copy(from);
        delta.Copy(Vec3{to.x - from.x, to.y - from.y, to.z - from.z});
        elapsed = 0.0f;
        duration = seconds;
        direction = 1;
    }
};

extern "C" void SetAbsOrigin_14061E9A0(CameraPosition*, const Vec3&);

// @decomp va=0x14068fbe0 symbol=SetOrigin_14068FBE0 status=cleaned name=SetOrigin subsys=client_entities
extern "C" void SetOrigin_14068FBE0(CameraPosition *camera, const Vec3& pos, bool interpolate, int easing, float duration)
{
    if (interpolate)
    {
        if (pos.CloseTo(camera->start) && camera->elapsed < camera->duration)
        {
            camera->direction = -1;
            return;
        }
        using OriginFn = const Vec3&(*)(CameraPosition*);
        const Vec3& current = reinterpret_cast<OriginFn*>(camera->vtable[0])[8](camera);
        camera->Begin(current, pos, duration);
        camera->easing = easing;
        return;
    }
    else
    {
        SetAbsOrigin_14061E9A0(camera, pos);
        camera->Begin(pos, pos, 0.0f);
    }
    camera->easing = easing;
}
