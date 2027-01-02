// @decomp-ltcg
// @decomp-flags /fp:precise
#include <math.h>
#include "tier0/platform.h"

struct Vec3 { float x, y, z; };
struct CameraTarget
{
    struct Methods
    {
        void* pad[8];
        const Vec3& (*GetOrigin)(CameraTarget*);
        const Vec3& (*GetAngles)(CameraTarget*);
    }* methods;
};
struct CameraState
{

    byte pad[0xA30];
    int easing, direction;
    float elapsed, duration;
    float start, delta;
    byte pad2[0x18];
    float fov;
    byte unused[0x1c];
    CameraTarget* m_pTarget;
};

extern "C" {
extern void ScriptError_1408DDB70(const char*, ...);
extern void SetOrigin_14068FBE0(CameraState*, const Vec3&, bool, s32, float);
// Keep the existing SetFOV implementation visible to the link-time optimizer.
static DECOMP_NOINLINE void SetFOV_14068FD80(CameraState *camera, float fov, bool interpolate, int easing, float duration)
{
    if (interpolate)
    {
        if ((float)fabs((double)(camera->fov - fov)) <= 0.001f && camera->elapsed < camera->duration)
        {
            camera->direction = -1;
            return;
        }
        camera->start = camera->fov;
        camera->duration = duration;
        camera->elapsed = 0.0f;
        camera->direction = 1;
        camera->easing = easing;
        camera->delta = fov - camera->start;
    }
    else
    {
        camera->fov = fov;
        camera->start = camera->fov;
        camera->duration = 0.0f;
        camera->elapsed = 0.0f;
        camera->direction = 1;
        camera->easing = easing;
        camera->delta = fov - camera->start;
    }
}
extern void SetAngles_14068FE40(CameraState*, const Vec3&, bool, s32, float);
}

// @decomp va=0x140690000 symbol=SetCameraTarget_140690000 status=cleaned name=SetCameraTarget subsys=client_entities
extern "C" DECOMP_NOINLINE void SetCameraTarget_140690000(CameraState* camera, CameraTarget* target, float fov,
                                                          bool interpolate, s32 easing, float seconds)
{
    if (easing < 0 || easing > 12)
    {
        ScriptError_1408DDB70("Invalid easing type selected. Expects values between 0 and %i\n", 12);
        return;
    }
    float duration = seconds;
    if (!interpolate)
        duration = 0.0f;
    camera->m_pTarget = target;
    if (target)
    {
        SetOrigin_14068FBE0(camera, target->methods->GetOrigin(target), interpolate, easing, duration);
        SetFOV_14068FD80(camera, fov, interpolate, easing, duration);

        SetAngles_14068FE40(camera, target->methods->GetAngles(target), interpolate, easing, duration);
    }
}
