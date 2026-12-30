// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>

namespace
{
struct Bounds
{
    byte reserved[0x78];
    float left, right;
    float bottom, top;
};

static FORCEINLINE float Abs(float value)
{
    return static_cast<float>(fabs(static_cast<double>(value)));
}
}

// @decomp va=0x1406cb630 linkage=internal symbol=GetAspectRatio_1406CB630 status=cleaned name=GetAspectRatio subsys=client_entities
static DECOMP_NOINLINE float GetAspectRatio_1406CB630(const Bounds* bounds)
{
    if (bounds)
    {
        float height = Abs(bounds->top - bounds->bottom);
        float width = Abs(bounds->right - bounds->left);
        if (width != 0.0f && height != 0.0f)
            return height / width;
    }
    return 1.0f;
}

namespace
{
struct Projection
{
    Vector origin;
    float scale;
    float aspect;
    float nearPlane;
    int enabled;
};

struct Camera
{
    byte reserved[8];
    byte settings[0x3c];
    float scale;
};
extern "C" float Project_1406CB540(void*, Projection*, void*, int, int, int, float*);
}

// @decomp va=0x1406cb690 symbol=ProjectCamera_1406CB690 status=cleaned name=ProjectCameraFixedScale subsys=client_entities
extern "C" DECOMP_NOINLINE float ProjectCamera_1406CB690(Camera* camera, void* context, Bounds* bounds, const Vector* position, int mode, int kind, int amount, float* out)
{
    Projection info;
    info.origin.x = position->x;
    info.origin.y = position->y;
    info.origin.z = position->z;
    info.scale = 2.0f;
    info.aspect = GetAspectRatio_1406CB630(bounds);
    info.nearPlane = 0.0625f;
    info.enabled = 1;
    return Project_1406CB540(context, &info, camera->settings, mode, kind, amount, out);
}

// @decomp va=0x1406cb730 symbol=ProjectCamera_1406CB730 status=cleaned name=ProjectCameraConfiguredScale subsys=client_entities
extern "C" DECOMP_NOINLINE float ProjectCamera_1406CB730(Camera* camera, void* context, Bounds* bounds, const Vector* position, int mode, int kind, int amount, float* out)
{
    Projection info;
    info.origin.x = position->x;
    info.origin.y = position->y;
    info.origin.z = position->z;
    info.scale = camera->scale;
    info.aspect = GetAspectRatio_1406CB630(bounds);
    info.nearPlane = 0.0625f;
    info.enabled = 1;
    return Project_1406CB540(context, &info, camera->settings, mode, kind, amount, out);
}
