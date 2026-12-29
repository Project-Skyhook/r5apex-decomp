// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: SetFOV.
// ---------------------------------------------------------------------------

struct CameraZoom
{
    byte pad[0xA30];
    int easing, direction;
    float elapsed, duration;
    float start, delta;
    byte pad2[0x18];
    float fov;
};

// @decomp va=0x14068fd80 symbol=SetFOV_14068FD80 status=cleaned name=SetFOV subsys=client_entities
extern "C" void SetFOV_14068FD80(CameraZoom *camera, float fov, bool interpolate, int easing, float duration)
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
